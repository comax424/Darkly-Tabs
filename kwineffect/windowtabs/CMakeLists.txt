kcoreaddons_add_plugin(windowTabs
    SOURCES windowTabs.cpp
    INSTALL_NAMESPACE "kwin/effects/plugins"
)
target_link_libraries(windowTabs
    PRIVATE
        KWin::kwin
        KDecoration3::KDecoration
)
