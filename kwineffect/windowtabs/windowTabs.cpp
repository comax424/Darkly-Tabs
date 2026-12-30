// SPDX-License-Identifier: GPL-2.0-or-later
//
// Holds windows together that are combined as tabs in Darkly's title bar. The decoration
// paints the tabs and says when one is clicked, all else is done here. They go by these
// and by nothing else, so neither has to be there for the other to work:
//
//  - darklyTabsAllowed: said by the decoration, whether this window can have tabs. That is
//    the setting, so as long as it is off there are no groups and nothing is done here.
//  - darklyTabs, darklyTabIcons, darklyTabCurrent: the tabs that the decoration is to paint,
//    and which one is its own. Not there if the window is by itself.
//  - tabClicked(int), tabDetachClicked(), tabsAllowedChanged(): signals of the decoration

#include <KDecoration3/Decoration>

#include <effect/effect.h>
#include <effect/effecthandler.h>
#include <window.h>

#include <QHash>
#include <QPointer>
#include <QScopedValueRollback>
#include <QTimer>

#include <algorithm>
#include <chrono>
#include <memory>
#include <utility>
#include <vector>

namespace KWin
{

class WindowTabsEffect : public Effect
{
    Q_OBJECT

public:
    WindowTabsEffect()
    {
        m_later.setSingleShot(true);
        m_later.setInterval(0);
        connect(&m_later, &QTimer::timeout, this, &WindowTabsEffect::align);
        connect(effects, &EffectsHandler::windowAdded, this, &WindowTabsEffect::follow);
        connect(effects, &EffectsHandler::windowClosed, this, &WindowTabsEffect::closed);
        connect(effects, &EffectsHandler::windowActivated, this, &WindowTabsEffect::toFront);
        const auto windows = effects->stackingOrder();
        for (EffectWindow *window : windows) {
            follow(window);
        }
    }

    ~WindowTabsEffect() override
    {
        for (const auto &group : m_groups) {
            for (EffectWindow *window : std::as_const(group->members)) {
                forget(window);
            }
        }
    }

    bool isActive() const override
    {
        return !m_groups.empty();
    }

    // The windows behind the front one are not painted. Otherwise their shadows would add up,
    // and they would show through a front window that is translucent.
#if KDECORATION_VERSION_MAJOR == 6 && KDECORATION_VERSION_MINOR < 7
    void prePaintWindow(RenderView *view, EffectWindow *window, WindowPrePaintData &data, std::chrono::milliseconds presentTime) override
    {
        if (isBehind(window)) {
            data.setTranslucent();
        }
        effects->prePaintWindow(view, window, data, presentTime);
    }
#else
    void prePaintWindow(RenderView *view, EffectWindow *window, WindowPrePaintData &data) override
    {
        if (isBehind(window)) {
            data.setTranslucent();
        }
        effects->prePaintWindow(view, window, data);
    }
#endif

    // Before KWin 6.8 nothing is returned here, and since then whether it could be painted
    using PaintResult = decltype(std::declval<Effect &>().paintWindow(std::declval<const RenderTarget &>(),
                                                                      std::declval<const RenderViewport &>(),
                                                                      nullptr,
                                                                      0,
                                                                      std::declval<const Region &>(),
                                                                      std::declval<WindowPaintData &>()));
    PaintResult paintWindow(const RenderTarget &target,
                            const RenderViewport &viewport,
                            EffectWindow *window,
                            int mask,
                            const Region &region,
                            WindowPaintData &data) override
    {
        return isBehind(window) ? PaintResult(true) : effects->paintWindow(target, viewport, window, mask, region, data);
    }

private Q_SLOTS:
    void tabClicked(int index)
    {
        const Group *group = groupOf(windowOf(sender()));
        if (group && index >= 0 && index < group->members.size()) {
            soon(group->members[index], [](EffectWindow *window) {
                effects->activateWindow(window);
            });
        }
    }

    void tabDetachClicked()
    {
        soon(windowOf(sender()), [this](EffectWindow *window) {
            if (!groupOf(window)) {
                return;
            }
            leave(window);
            Window *w = window->window();
            if (w->requestedMaximizeMode() == MaximizeRestore && !w->requestedTile()) {
                w->moveResize(w->moveResizeGeometry().translated(40, 40)); // so that both can be seen
            }
            effects->activateWindow(window);
        });
    }

    void tabsAllowedChanged()
    {
        soon(windowOf(sender()), [this](EffectWindow *window) {
            if (!canHaveTabs(window)) {
                leave(window);
            }
        });
    }

private:
    struct Group {
        QList<EffectWindow *> members;
        EffectWindow *front = nullptr; // the others follow this one, and never the other way round
    };

    // When KWin and the decoration are done with what they do now
    template<typename Function>
    void soon(EffectWindow *window, Function function)
    {
        QMetaObject::invokeMethod(
            this,
            [window = QPointer(window), function] {
                if (window && !window->isDeleted()) {
                    function(window);
                }
            },
            Qt::QueuedConnection);
    }

    static bool canHaveTabs(EffectWindow *window)
    {
        const KDecoration3::Decoration *decoration = window->decoration();
        return decoration && decoration->property("darklyTabsAllowed").toBool();
    }

    // Others would have to take the size of one that cannot be resized
    static bool canJoin(EffectWindow *window)
    {
        return canHaveTabs(window) && window->isNormalWindow() && window->window()->isResizable();
    }

    Group *groupOf(EffectWindow *window) const
    {
        const auto it = std::find_if(m_groups.begin(), m_groups.end(), [window](const auto &group) {
            return group->members.contains(window);
        });
        return it == m_groups.end() ? nullptr : it->get();
    }

    bool isBehind(EffectWindow *window) const
    {
        const Group *group = groupOf(window);
        return group && group->front != window;
    }

    EffectWindow *windowOf(const QObject *decoration) const
    {
        for (const auto &group : m_groups) {
            for (EffectWindow *window : std::as_const(group->members)) {
                if (window->decoration() == decoration) {
                    return window;
                }
            }
        }
        return nullptr;
    }

    void follow(EffectWindow *window)
    {
        // KWin tells of a new size before it tells that the window is maximized, so not at once
        const auto alignLater = [this, window] {
            const Group *group = groupOf(window);
            if (group && (group->front == window || m_asked.contains(window))) {
                m_later.start();
            }
        };
        const auto tellAnew = [this, window] {
            if (const Group *group = groupOf(window)) {
                tell(*group);
            }
        };
        Window *w = window->window();
        connect(w, &Window::frameGeometryChanged, this, alignLater);
        connect(w, &Window::maximizedChanged, this, alignLater);
        connect(w, &Window::requestedTileChanged, this, alignLater);
        connect(w, &Window::desktopsChanged, this, alignLater);
        connect(w, &Window::fullScreenChanged, this, alignLater);
        connect(w, &Window::captionChanged, this, tellAnew);
        connect(w, &Window::iconChanged, this, tellAnew);
        connect(w, &Window::minimizedChanged, this, [this, window] {
            minimize(window);
        });
        connect(w, &Window::decorationChanged, this, [this, window] {
            // there is none for a while when a window is shown in full screen
            if (window->decoration() && !canHaveTabs(window)) {
                leave(window);
            } else if (const Group *group = groupOf(window)) {
                tell(*group);
            }
        });
        connect(window, &EffectWindow::windowStartUserMovedResized, this, [this](EffectWindow *window) {
            m_moves = window->isUserMove();
        });
        connect(window, &EffectWindow::windowFinishUserMovedResized, this, [this, alignLater](EffectWindow *window) {
            alignLater();
            if (m_moves) {
                soon(window, [this, position = effects->cursorPos()](EffectWindow *window) {
                    dropped(window, position);
                });
            }
        });
    }

    void align()
    {
        letGoOfRefusing();
        for (const auto &group : m_groups) {
            Window *front = group->front->window();
            // the others are not seen, so they need not take part in each step
            if (front->isInteractiveMove() || front->isInteractiveResize() || front->isRequestedFullScreen()) {
                continue;
            }
            for (EffectWindow *member : std::as_const(group->members)) {
                if (member != group->front) {
                    alignTo(front, member->window());
                    if (member->window()->frameGeometry().size() != front->moveResizeGeometry().size()) {
                        m_asked[member] = front->moveResizeGeometry().size();
                    }
                }
            }
        }
    }

    // Some have a size of their own but do not say so, as KCalc does. That shows only when
    // they have answered. The others would shrink to that size, so such a window goes. One
    // that is a bit smaller may stay, as terminals take whole lines and columns only.
    void letGoOfRefusing()
    {
        const auto asked = m_asked;
        for (const auto &[member, size] : asked.asKeyValueRange()) {
            Window *window = member->window();
            const QSizeF missing = size - window->moveResizeGeometry().size();
            if (missing.width() > 40 || missing.height() > 40) {
                leave(member);
                window->maximize(MaximizeRestore);
            } else if (window->frameGeometry().size() == window->moveResizeGeometry().size()) {
                m_asked.remove(member);
            }
        }
    }

    static void alignTo(Window *front, Window *window)
    {
        if (window->isRequestedFullScreen()) {
            window->setFullScreen(false);
        }
        if (window->desktops() != front->desktops()) {
            window->setDesktops(front->desktops());
        }
        const MaximizeMode mode = front->requestedMaximizeMode();
        if (window->requestedMaximizeMode() != mode) {
            window->maximize(mode);
        }
        if (window->requestedTile() != front->requestedTile()) {
            window->setTileCompatibility(front->requestedTile());
        }
        const RectF geometry = front->moveResizeGeometry();
        if (window->moveResizeGeometry() != geometry) {
            window->moveResize(geometry);
        }
    }

    void minimize(EffectWindow *window)
    {
        const Group *group = groupOf(window);
        if (!group || m_minimizes) {
            return;
        }
        const QScopedValueRollback guard(m_minimizes, true);
        for (EffectWindow *member : std::as_const(group->members)) {
            member->window()->setMinimized(window->isMinimized());
        }
    }

    void dropped(EffectWindow *window, const QPointF &position)
    {
        if (!canJoin(window)) {
            return;
        }
        const Group *own = groupOf(window);
        const auto order = effects->stackingOrder();
        for (auto it = order.rbegin(); it != order.rend(); ++it) {
            EffectWindow *other = *it;
            if (other == window || (own && own->members.contains(other)) || isBehind(other) || other->isDeleted() || other->isMinimized() || other->isHidden()
                || !other->isOnCurrentDesktop() || !other->isOnCurrentActivity() || !other->frameGeometry().contains(position)) {
                continue;
            }
            if (canJoin(other) && other->decoration()->titleBar().contains(position - other->frameGeometry().topLeft())) {
                join(window, other);
            }
            return;
        }
    }

    void join(EffectWindow *window, EffectWindow *target)
    {
        QList<EffectWindow *> joining{window};
        if (const Group *before = groupOf(window)) {
            joining = before->members;
            drop(before);
        }
        Group *group = groupOf(target);
        if (!group) {
            group = m_groups.emplace_back(new Group{{target}, target}).get();
        }
        group->members += joining;
        align(); // to where the target is
        group->front = window;
        tell(*group);
        effects->activateWindow(window);
        effects->addRepaintFull();
    }

    void toFront(EffectWindow *window)
    {
        Group *group = groupOf(window);
        if (group && group->front != window) {
            group->front = window;
            effects->addRepaint(window->expandedGeometry());
            m_later.start(); // it may have a size of its own, if it cannot be as small as the others
        }
    }

    void closed(EffectWindow *window)
    {
        const Group *group = groupOf(window);
        const bool wasFront = group && group->front == window;
        EffectWindow *next = leave(window);
        if (wasFront && !next->isMinimized()) {
            effects->activateWindow(next);
        }
    }

    // Returns the one that is in front then, if there was a group
    EffectWindow *leave(EffectWindow *window)
    {
        Group *group = groupOf(window);
        if (!group) {
            return nullptr;
        }
        const qsizetype index = group->members.indexOf(window);
        group->members.removeAt(index);
        m_asked.remove(window);
        forget(window);
        if (group->front == window) {
            group->front = group->members[std::min(index, group->members.size() - 1)];
        }
        EffectWindow *front = group->front;
        if (group->members.size() < 2) {
            m_asked.remove(front);
            forget(front);
            drop(group);
        } else {
            tell(*group);
        }
        effects->addRepaintFull();
        return front;
    }

    void drop(const Group *group)
    {
        std::erase_if(m_groups, [group](const auto &other) {
            return other.get() == group;
        });
    }

    void tell(const Group &group)
    {
        QStringList captions;
        QVariantList icons;
        for (EffectWindow *member : group.members) {
            captions += member->caption();
            icons += QVariant::fromValue(member->icon());
        }
        for (EffectWindow *member : group.members) {
            if (KDecoration3::Decoration *decoration = member->decoration()) {
                decoration->setProperty("darklyTabIcons", icons);
                decoration->setProperty("darklyTabCurrent", group.members.indexOf(member));
                decoration->setProperty("darklyTabs", captions);
                connect(decoration, SIGNAL(tabClicked(int)), this, SLOT(tabClicked(int)), Qt::UniqueConnection);
                connect(decoration, SIGNAL(tabDetachClicked()), this, SLOT(tabDetachClicked()), Qt::UniqueConnection);
                connect(decoration, SIGNAL(tabsAllowedChanged()), this, SLOT(tabsAllowedChanged()), Qt::UniqueConnection);
            }
        }
    }

    void forget(EffectWindow *window)
    {
        if (KDecoration3::Decoration *decoration = window->decoration()) {
            disconnect(decoration, nullptr, this, nullptr);
            for (const char *name : {"darklyTabs", "darklyTabIcons", "darklyTabCurrent"}) {
                decoration->setProperty(name, QVariant());
            }
        }
    }

    std::vector<std::unique_ptr<Group>> m_groups;
    QHash<EffectWindow *, QSizeF> m_asked; // the size that a window has yet to take
    QTimer m_later;
    bool m_moves = false;
    bool m_minimizes = false;
};

KWIN_EFFECT_FACTORY(WindowTabsEffect, "metadata.json")

}

#include "windowTabs.moc"
