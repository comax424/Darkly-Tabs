kcoreaddons_add_plugin(darklyTabsFloatingTitlebar
    SOURCES floatingTitlebar.cpp
    INSTALL_NAMESPACE "kwin/effects/plugins"
)
target_link_libraries(darklyTabsFloatingTitlebar
    PRIVATE
        KWin::kwin
        KDecoration3::KDecoration
)

add_subdirectory(windowtabs)
