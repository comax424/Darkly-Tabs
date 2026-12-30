# This one needs KWin 6.7, the tabs do not
if(KWin_VERSION VERSION_GREATER_EQUAL 6.7)
    kcoreaddons_add_plugin(darklyTabsFloatingTitlebar
        SOURCES floatingTitlebar.cpp
        INSTALL_NAMESPACE "kwin/effects/plugins"
    )
    target_link_libraries(darklyTabsFloatingTitlebar
        PRIVATE
            KWin::kwin
            KDecoration3::KDecoration
    )
endif()

add_subdirectory(windowtabs)
