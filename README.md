# Darkly Tabs

**Window tabs in the titlebar: an unofficial fork of [Darkly](https://github.com/Bali10050/Darkly) by Bali10050.** Not the original project. Please report problems with the tabs here and not there.

Drop a window on the titlebar of another one to combine them. Click on a tab to switch, and on the arrow in it to take the window out again. The combined windows are moved, resized, maximized and minimized as one.

Decoration and KWin effects have names of their own, so they can be installed next to Darkly. The settings are shared in `darklyrc`. The tabs are off by default: *Combine windows as tabs in the titlebar* in the settings of the decoration **Darkly Tabs**.

> [!WARNING]
> Do not use `install.sh` from this repository. It is the script of the original and removes an installed Darkly. The packages of the original do not have the tabs.

## Installing Darkly Tabs

There are no ready-made packages, it is built from source. It needs Plasma 6 on Wayland with **KWin 6.6 or newer**. See what you have with `kwin_wayland --version`.

| Distribution (December 2026) | KWin | |
|---|---|---|
| Arch Linux, CachyOS, EndeavourOS, Manjaro | 6.8.4 | built and used on CachyOS |
| Fedora 44, 45 | 6.8.4 | not tested |
| Fedora 43 | 6.7.6 | not tested |
| openSUSE Tumbleweed | 6.8.4 | not tested |
| Debian 14 (forky), sid | 6.7.4 | not tested |
| Kubuntu 26.10 | 6.7.5 | not tested |
| Kubuntu 26.04 LTS | 6.6.7 | not tested there, but with this version of KWin |
| KDE neon (User Edition) | 6.8.4 | not tested |
| Gentoo | 6.7.6, 6.8.4 (`~amd64`) | not tested |
| Void Linux | 6.8.4 | not tested |
| Alpine Linux 3.25, edge | 6.8.4 | not tested |
| Debian 13, Kubuntu 25.10 and older, Linux Mint 22 | older than 6.6 | **does not work** |
| Fedora Kinoite, Bazzite, SteamOS and others with a read-only `/usr`, NixOS | | no instructions, these steps do not work there |

*Not tested* means that nobody has built Darkly Tabs there yet. With KWin 6.7 the code of the tabs was only compiled, not run. With KWin 6.6 the effect for the floating titlebar is left out, as it needs 6.7. The packages below for Fedora, openSUSE, Debian, Kubuntu and Gentoo are the ones with which the original Darkly 0.6.4 is built there, for which reason there are some for Qt 5 among them. Those for KDE neon, Void Linux and Alpine Linux are put together from its README and build files. Reports are welcome.

### 1. Install what is needed to build it

<details><summary><b>Arch Linux, CachyOS, EndeavourOS, Manjaro</b></summary>

```
sudo pacman -Syu --needed base-devel git cmake extra-cmake-modules vulkan-headers kwin kdecoration \
      qt6-declarative kcoreaddons kcmutils kcolorscheme kconfig kguiaddons ki18n kiconthemes \
      kwindowsystem libplasma frameworkintegration
```
</details>

<details><summary><b>Fedora</b></summary>

```
sudo dnf install git cmake extra-cmake-modules "cmake(KDecoration3)" kwin-devel libepoxy-devel \
      "cmake(Qt5Core)" "cmake(Qt5Gui)" "cmake(Qt5DBus)" "cmake(KF5GuiAddons)" "cmake(KF5WindowSystem)" \
      "cmake(KF5I18n)" "cmake(KF5CoreAddons)" "cmake(KF5ConfigWidgets)" "cmake(Qt5UiTools)" "cmake(KF5GlobalAccel)" \
      "cmake(KF5IconThemes)" "cmake(KF5Init)" "cmake(KF5KIO)" "cmake(KF5Notifications)" kf5-kpackage-devel kf5-kcmutils-devel \
      qt5-qtquickcontrols2-devel kf5-kirigami2-devel "cmake(KF5Crash)" "cmake(KF5FrameworkIntegration)" \
      kf6-kcolorscheme-devel kf6-kguiaddons-devel kf6-ki18n-devel kf6-kiconthemes-devel \
      kf6-kirigami-devel kf6-kcmutils-devel kf6-frameworkintegration-devel \
      "cmake(KF6Crash)" "cmake(KF6GlobalAccel)" "cmake(KF6KIO)" "cmake(KF6Notifications)" \
      "cmake(KF6Package)" "cmake(KWayland)" "cmake(Plasma)" "cmake(Plasma5Support)" \
      kf6-kpackage-devel libdrm-devel vulkan-headers vulkan-loader-devel wayland-devel
```
</details>

<details><summary><b>openSUSE Tumbleweed</b></summary>

```
sudo zypper in git cmake gcc-c++ kf6-extra-cmake-modules ki18n-devel frameworkintegration-devel kguiaddons-devel \
      kcmutils-devel kwindowsystem-devel libqt5-qtquick3d-devel kirigami2-devel libKF5I18n5 \
      kdecoration6-devel kf6-kconfig-devel kf6-kconfigwidgets-devel \
      kf6-kcoreaddons-devel kf6-frameworkintegration-devel kf6-kcmutils-devel \
      kf6-kwindowsystem-devel kwayland6-devel libplasma6-devel kf6-kirigami-devel qt6-quickwidgets-devel qt6-test-devel \
      kwin6-devel libdrm-devel libepoxy-devel vulkan-devel wayland-devel
```
</details>

<details><summary><b>Debian 14 (forky) and sid, Kubuntu 26.04 LTS and 26.10, KDE neon</b></summary>

```
sudo apt update
sudo apt install git cmake build-essential libkf5config-dev libkdecorations3-dev \
      libqt5x11extras5-dev qtdeclarative5-dev extra-cmake-modules \
      libkf5guiaddons-dev libkf5configwidgets-dev libkf5windowsystem-dev kirigami2-dev \
      libkf5coreaddons-dev libkf5iconthemes-dev gettext qt3d5-dev libkf5kcmutils-dev \
      qt6-base-dev libkf6coreaddons-dev libkf6colorscheme-dev \
      libkf6config-dev libkf6guiaddons-dev libkf6i18n-dev libkf6iconthemes-dev \
      libkf6windowsystem-dev libkf6kcmutils-dev libkirigami-dev libkf6style-dev \
      kwin-dev libdrm-dev libvulkan-dev libwayland-dev
```
</details>

<details><summary><b>Gentoo</b></summary>

```
sudo emerge --ask --noreplace dev-vcs/git dev-build/cmake kde-frameworks/extra-cmake-modules \
      dev-qt/qtbase:6 dev-qt/qtdeclarative:6 kde-plasma/kdecoration:6 kde-plasma/kwin:6 dev-util/vulkan-headers \
      kde-frameworks/kcmutils:6 kde-frameworks/kcolorscheme:6 kde-frameworks/kconfig:6 \
      kde-frameworks/kconfigwidgets:6 kde-frameworks/kcoreaddons:6 kde-frameworks/kguiaddons:6 \
      kde-frameworks/ki18n:6 kde-frameworks/kiconthemes:6 kde-frameworks/kirigami:6 \
      kde-frameworks/kwindowsystem:6 kde-frameworks/frameworkintegration:6
```
</details>

<details><summary><b>Void Linux</b></summary>

```
sudo xbps-install -Su git cmake extra-cmake-modules base-devel gettext qt6-base-devel qt6-declarative-devel \
      kf6-kcoreaddons-devel kf6-kcmutils-devel kf6-kcolorscheme-devel kf6-kconfig-devel \
      kf6-kguiaddons-devel kf6-ki18n-devel kf6-kiconthemes-devel kf6-kwindowsystem-devel \
      kf6-kirigami-devel kf6-kdecoration-devel kf6-frameworkintegration-devel \
      kwin-devel Vulkan-Headers libdrm-devel wayland-devel
```
</details>

<details><summary><b>Alpine Linux</b></summary>

```
doas apk add build-base git cmake extra-cmake-modules kdecoration-dev kwin-dev kcmutils-dev \
      kcolorscheme-dev kwindowsystem-dev kirigami-dev frameworkintegration-dev \
      vulkan-headers libdrm-dev wayland-dev
```

Use `doas` instead of `sudo` in the following steps, too.
</details>

### 2. Build and install (the same everywhere)

This installs only the decoration and its effects.

```
git clone --single-branch --depth=1 https://github.com/comax424/darkly-tabs.git
cd darkly-tabs
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr -DKDE_INSTALL_USE_QT_SYS_PATHS=ON -DBUILD_QT5=OFF -DBUILD_TESTING=OFF
cmake --build build --parallel
sudo cmake --install build/kdecoration
sudo cmake --install build/kwineffect
```

### 3. Turn it on

Log out and in again. Choose **Darkly Tabs** in System Settings under *Window Decorations*, and turn on *Combine windows as tabs in the titlebar* in its settings.

### After an update of KWin

KWin only loads effects that were built with the very same version. After each of its updates the tabs are gone until you run `git pull` in the folder, delete `build` there, and do steps 2 (from `cmake -B build` on) and 3 again. The windows work as usual until then.

### Removing it

Choose another decoration first.

```
sudo find $(realpath /usr/lib /usr/lib64 | sort -u) /usr/share/applications \( -name windowTabs.so -o -name darklyTabsFloatingTitlebar.so -o -name org.kde.darklytabs.so -o -name 'kcm_darklytabs.*' \) -delete
```

***

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="https://github.com/user-attachments/assets/c768e2b8-692f-4179-ab01-5a7197e3cc8a">
  <source media="(prefers-color-scheme: light)" srcset="https://github.com/user-attachments/assets/5c17d5b2-910c-486b-890b-3cf63801d490">
  <img height="72pt" alt="Darkly" src="https://github.com/user-attachments/assets/5c17d5b2-910c-486b-890b-3cf63801d490" />
</picture>
<br>
<br>

![Darkly](https://github.com/user-attachments/assets/624352f7-ac29-46e4-b2e8-bb7df3ecb7ed)

Forked from the ***lightly*** theme, this style brings a fresh and unique look to your applications

***

QT Application Style

Window Decoration

Plasma Theme

Color Scheme







***

### GTK style

<https://github.com/wrymt/darkly-gtk>

***

### Firefox theme

<https://github.com/Bali10050/darkly-firefox>

***
***

### QQC2 style

Under development, looking for contributors

<https://github.com/Bali10050/qqc2-darkly-style>

***

***
### Reddit community

https://www.reddit.com/r/darklyStyle/

***

### Installing the original Darkly

Darkly Tabs is only the window decoration with its effects. The application style, the color schemes and the Flatpak extension come from the original, which can be installed next to it: [instructions of the original](https://github.com/Bali10050/Darkly#installation).

***

### Transparency
Plasma by default uses the qqc2-desktop-style, that means Qt Quick applications will mostly look like Qt applications.
However we don't really have control over how those applications look.
This also means that if you want to use transparency, you'll need something that can blur things that don't support it by default.
I recommend checking out [kwin-effects-better-blur-dx](https://github.com/xarblu/kwin-effects-better-blur-dx) or [kwin-effects-glass](https://github.com/4v3ngR/kwin-effects-glass) to get around this issue

> [!NOTE]
> These effects conflict with the stock blur effect and other effects replacing it.


