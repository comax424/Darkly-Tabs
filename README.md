# Darkly Tabs

**Window tabs in the titlebar: an unofficial fork of [Darkly](https://github.com/Bali10050/Darkly) by Bali10050.** Not the original project. Please report problems with the tabs here and not there.

Drop a window on the titlebar of another one to combine them. Click on a tab to switch, and on the arrow in it to take the window out again. The combined windows are moved, resized, maximized and minimized as one.

Decoration and KWin effects have names of their own, so they can be installed next to Darkly. The settings are shared in `darklyrc`. The tabs are off by default: *Combine windows as tabs in the titlebar* in the settings of the decoration **Darkly Tabs**.

> [!WARNING]
> Everything below the line is the README of the original. Its packages do not have the tabs, and `install.sh` removes an installed Darkly.

## Installing Darkly Tabs

There are no ready-made packages, it is built from source. It needs Plasma 6 on Wayland with **KWin 6.7 or newer**. See what you have with `kwin_wayland --version`.

| Distribution (December 2026) | KWin | |
|---|---|---|
| Arch Linux, CachyOS, EndeavourOS, Manjaro | 6.8.4 | built and used on CachyOS |
| Fedora 44, 45 | 6.8.4 | not tested |
| Fedora 43 | 6.7.6 | not tested |
| openSUSE Tumbleweed | 6.8.4 | not tested |
| Debian 14 (forky), sid | 6.7.4 | not tested |
| Kubuntu 26.10 | 6.7.5 | not tested |
| KDE neon (User Edition) | 6.8.4 | not tested |
| Gentoo | 6.7.6, 6.8.4 (`~amd64`) | not tested |
| Void Linux | 6.8.4 | not tested |
| Debian 13, Kubuntu 26.04 LTS and older, Linux Mint 22 | older than 6.7 | **does not work** |
| Fedora Kinoite, Bazzite, SteamOS and others with a read-only `/usr`, NixOS | | no instructions, these steps do not work there |

*Not tested* means that nobody has built Darkly Tabs there yet. With KWin 6.7 the code of the tabs was only compiled, not run. The packages below for Fedora, openSUSE, Debian, Kubuntu and Gentoo are the ones with which the original Darkly 0.6.4 is built there, for which reason there are some for Qt 5 among them. Those for KDE neon and Void Linux are put together from its README and build files. Reports are welcome.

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

<details><summary><b>Debian 14 (forky) and sid, Kubuntu 26.10, KDE neon</b></summary>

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

> [!WARNING]
> If your distro runs a plasma version older than 6.7, the floating titlebar effect will make it crash. An option to disable building the effect will soon be added to the install script, until then please use one of the binaries from the release section if possible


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

## Installation

## Automatic

### Thanks to @DeltaCopy, you can use one of these install methods:

#### Fedora and Derivatives

Install from the Copr:

<https://copr.fedorainfracloud.org/coprs/deltacopy/darkly/>

Or install from the [Terra Repository](https://terrapkg.com/):

<https://github.com/terrapkg/packages/blob/frawhide/anda/themes/darkly/darkly.spec>

#### AUR

<https://aur.archlinux.org/packages/darkly>

<https://aur.archlinux.org/packages/darkly-bin>

#### Pre-built packages

<https://github.com/Bali10050/Darkly/releases>

***
#### Solus
Thanks to @Hurican-Solas

```
sudo eopkg install darkly
```


## Manual

### To ensure this application style works on applications still using QT5 both QT5 and QT6 dependencies are required to be installed before building from source.

### Installation script

> [!NOTE]
> A script called `install.sh` is now available which both builds and installs this application style.

`./install.sh` will remove if existing, build and install Darkly using both QT5/QT6 dependencies.

`./install.sh QT5` will build & install using only QT5/KF5 dependencies.

`./install.sh QT6` will build & install using only QT6/KF6 dependencies.

`./install.sh remove` will remove Darkly.

***

### Flatpak

Due to flatpak's [restriction on file system access](https://docs.flatpak.org/en/latest/sandbox-permissions.html) (in short no access to system libraries, /dev, etc), Darkly flatpak bundle is only an extension of KDE runtime.

**Important (primarily) for users of immutable distros!**\
Darkly won't show as an option in `System settings > Theme > Application styles` without system installation. 

Also, both Darkly runtime version and the KDE runtime version must match (if they don't match, the app won't use Darkly)

This brings some untentended behaviour (for any application style, not Darkly in particular), for example:
- Changing color scheme partly applies for QWidget apps (not at all for QML-based)
- Changing application style doesn't apply until the app is restarted

[Manifests](https://github.com/Bali10050/Darkly/tree/main/flatpak) should have the latest versions of KDE Runtime and SDK. 

Change the version accordingly. (you can find the version of runtime for each app by running `flatpak list --app --columns=app,runtime`)

Change the variable `$RELEASE_VERSION` to the version which you require building this follows the release tag name .e.g. 0.5

Flatpak manifests can be found inside the flatpak directory.

#### QT5 Build with:
```
org.flatpak.Builder flatpak-build --repo=local --force-clean --ccache flatpak/org.kde.KStyle.Darkly5.json
```

#### QT6.9 Build with:
```
org.flatpak.Builder flatpak-build --repo=local --force-clean --ccache flatpak/org.kde.KStyle.Darkly6.9.json
```

#### QT6.10 Build with:
```
org.flatpak.Builder flatpak-build --repo=local --force-clean --ccache flatpak/org.kde.KStyle.Darkly6.10.json
```

#### Bundle with:
```
flatpak build-bundle local/ darkly.flatpak runtime/org.kde.KStyle.Darkly/x86_64/<runtime_version>
```
Where `<runtime_version>` can be either 5.15-24.08, 6.9 or 6.10

#### Install with:

`flatpak install darkly.flatpak`


### Post installation steps:

If you want to apply Darkly as the application style.

Adjust flatpak settings (via Flatseal or command)

- Set environment variables: `QT_STYLE_OVERRIDE=Darkly` and `QT_QPA_PLATFORMTHEME=kde`
- `sudo flatpak override --env=QT_QPA_PLATFORMTHEME=kde` (`sudo` only applies for flatpaks in /var/lib/flatpak, otherwise use `--user` without sudo)

- Allow filesystem access to `xdg-config/darklyrc:ro`

***

#### Gentoo

Gentoo only ships Qt6/KF6, so build with `QT6`:

```
sudo emerge --ask --noreplace dev-build/cmake kde-frameworks/extra-cmake-modules \
      dev-qt/qtbase:6 dev-qt/qtdeclarative:6 kde-plasma/kdecoration:6 \
      kde-frameworks/kcmutils:6 kde-frameworks/kcolorscheme:6 kde-frameworks/kconfig:6 \
      kde-frameworks/kconfigwidgets:6 kde-frameworks/kcoreaddons:6 kde-frameworks/kguiaddons:6 \
      kde-frameworks/ki18n:6 kde-frameworks/kiconthemes:6 kde-frameworks/kirigami:6 \
      kde-frameworks/kwindowsystem:6 kde-frameworks/frameworkintegration:6
```

```
git clone --single-branch --depth=1 https://github.com/Bali10050/Darkly.git
cd Darkly
./install.sh QT6
```

Alternatively, use the ebuilds from the [Releases](https://github.com/Bali10050/Darkly/releases) page.
Each release ships `darkly-<version>-gentoo-overlay.tar.gz` with two packages, Manifests included:

- `x11-themes/darkly`: builds from source.
- `x11-themes/darkly-bin`: installs the prebuilt `darkly-<version>-gentoo-x86_64.gpkg.tar` (amd64 only).
  It needs at least the Qt/KF6/Plasma versions it was built against, which are set at the top of the ebuild.

```
sudo eselect repository create darkly
sudo tar -xzf darkly-<version>-gentoo-overlay.tar.gz -C /var/db/repos/darkly
echo 'x11-themes/darkly-bin ~amd64' | sudo tee /etc/portage/package.accept_keywords/darkly
sudo emerge --ask x11-themes/darkly-bin    # or x11-themes/darkly to build from source
```

The ebuild sources live in [`.github/assets/gentoo`](.github/assets/gentoo).

***

#### Void Linux

```
sudo xbps-install -Sy git extra-cmake-modules base-devel qt5-devel qt6-base-devel \
      kcoreaddons-devel kf6-kcoreaddons-devel kcmutils-devel kf6-kcmutils-devel \
      kconfig-devel kf6-kconfig-devel kguiaddons-devel kf6-kguiaddons-devel \
      ki18n-devel kf6-ki18n-devel kiconthemes-devel kf6-kiconthemes-devel \
      kwindowsystem-devel kf6-kwindowsystem-devel kirigami2-devel kf6-kirigami-devel \
      kf6-kdecoration-devel frameworkintegration-devel kf6-frameworkintegration-devel
```

```
git clone --single-branch --depth=1 https://github.com/Bali10050/Darkly.git
cd Darkly
./install.sh
```

---

#### <u>Arch Linux</u>

```
sudo pacman -S --needed cmake extra-cmake-modules kdecoration qt6-declarative kcoreaddons \
      kcmutils kcolorscheme kconfig kguiaddons kiconthemes kwindowsystem git \
      qt5-declarative qt5-x11extras gcc make kcmutils5 \
      frameworkintegration5 kconfigwidgets5 kiconthemes5 \
      kirigami2 kwindowsystem5
```

```
git clone --single-branch --depth=1 https://github.com/Bali10050/Darkly.git
cd Darkly
./install.sh
```

---

#### <u>Fedora</u>

##### Fedora

```
sudo dnf install git cmake extra-cmake-modules "cmake(KDecoration3)" kwin-devel \
      kf6-kcolorscheme-devel kf6-kguiaddons-devel kf6-ki18n-devel kf6-kiconthemes-devel \
      kf6-kirigami-devel kf6-kcmutils-devel kf6-frameworkintegration-devel \
      libepoxy-devel "cmake(Qt5Core)" "cmake(Qt5Gui)" "cmake(Qt5DBus)" "cmake(KF5GuiAddons)" \
      "cmake(KF5WindowSystem)" "cmake(KF5I18n)" "cmake(KF5CoreAddons)" "cmake(KF5ConfigWidgets)" \
      "cmake(Qt5UiTools)" "cmake(KF5GlobalAccel)" "cmake(KF5IconThemes)" "cmake(KF5Init)" \
      "cmake(KF5KIO)" kf5-kpackage-devel kf5-kcmutils-devel qt5-qtquickcontrols2-devel \
      kf5-kirigami2-devel "cmake(KF5FrameworkIntegration)"
```

```
git clone --single-branch --depth=1 https://github.com/Bali10050/Darkly.git
cd Darkly
./install.sh
```

---

#### <u>openSUSE Tumbleweed</u>

```
sudo zypper in --no-recommends git ninja cmake kf6-extra-cmake-modules kf6-kconfig-devel \
      kf6-frameworkintegration-devel gmp-ecm-devel kf6-kconfigwidgets-devel \
      kf6-kguiaddons-devel kf6-ki18n-devel kf6-kiconthemes-devel kf6-kwindowsystem-devel \
      kf6-kcolorscheme-devel kf6-kcoreaddons-devel kf6-kcmutils-devel \
      qt6-quick-devel kf6-kirigami-devel qt6-base-devel kdecoration6-devel \
      qt6-tools qt6-widgets-devel gcc-c++ extra-cmake-modules libQt5Gui-devel \
      libQt5DBus-devel libqt5-qttools-devel libqt5-qtx11extras-devel \
      libQt5OpenGL-devel libQt5Network-devel libepoxy-devel kconfig-devel \
      kconfigwidgets-devel kcrash-devel kglobalaccel-devel ki18n-devel kio-devel \
      kservice-devel kinit-devel knotifications-devel kwindowsystem-devel kguiaddons-devel \
      kiconthemes-devel kpackage-devel kwin5-devel xcb-util-devel xcb-util-cursor-devel \
      xcb-util-wm-devel xcb-util-keysyms-devel kcmutils-devel \
      libqt5-qtquick3d-devel kirigami2-devel libKF5I18n5 qt6-quickwidgets-devel
```

```
git clone --single-branch --depth=1 https://github.com/Bali10050/Darkly.git
cd Darkly
./install.sh
```

---

#### <u>KDE neon</u>

```
sudo apt install git build-essential cmake kf6-extra-cmake-modules \
      kf6-extra-cmake-modules kf6-frameworkintegration-dev \
      kf6-kcmutils-dev kf6-kcolorscheme-dev kf6-kconfig-dev kf6-kconfigwidgets-dev \
      kf6-kcoreaddons-dev kf6-kguiaddons-dev kf6-ki18n-dev kf6-kiconthemes-dev \
      kf6-kirigami2-dev kf6-kpackage-dev kf6-kservice-dev kf6-kwindowsystem-dev \
      kirigami2-dev kwayland-dev libx11-dev libkdecorations2-dev libkf5config-dev \
      libkf5configwidgets-dev libkf5coreaddons-dev libkf5guiaddons-dev libkf5i18n-dev \
      libkf5iconthemes-dev libkf5kcmutils-dev libkf5package-dev libkf5service-dev \
      libkf5style-dev libkf5wayland-dev libkf5windowsystem-dev libplasma-dev \
      libqt5x11extras5-dev qt6-base-dev qt6-declarative-dev qtbase5-dev \
      qtdeclarative5-dev gettext qt6-svg-dev extra-cmake-modules qt3d5-dev
```

```
git clone --single-branch --depth=1 https://github.com/Bali10050/Darkly.git
cd Darkly
./install.sh
```

---

#### <u>Distrobox (Fedora 41)</u>

```
distrobox create --name lightly --image registry.fedoraproject.org/fedora-toolbox:41
distrobox enter lightly
```

```
sudo dnf install git cmake extra-cmake-modules "cmake(KDecoration3)" kwin-devel \
    kf6-kcolorscheme-devel kf6-kguiaddons-devel kf6-ki18n-devel kf6-kiconthemes-devel \
    kf6-kirigami-devel kf6-kcmutils-devel \
    libepoxy-devel "cmake(Qt5Core)" "cmake(Qt5Gui)" "cmake(Qt5DBus)" "cmake(KF5GuiAddons)" \
    "cmake(KF5WindowSystem)" "cmake(KF5I18n)" "cmake(KF5CoreAddons)" "cmake(KF5ConfigWidgets)" \
    "cmake(Qt5UiTools)" "cmake(KF5GlobalAccel)" "cmake(KF5IconThemes)" "cmake(KF5Init)" \
    "cmake(KF5KIO)" kf5-kpackage-devel kf5-kcmutils-devel qt5-qtquickcontrols2-devel \
    kf5-kirigami2-devel "cmake(KF5FrameworkIntegration)"

git clone --single-branch --depth=1 https://github.com/Bali10050/Darkly.git
cd Darkly
mkdir build
cd build
cmake -DCMAKE_INSTALL_PREFIX=$HOME/.local \
      -DCMAKE_BUILD_TYPE=Release \
      -DCMAKE_INSTALL_LIBDIR=lib64 \
      -DBUILD_TESTING=OFF ..

cd ./kdecoration/config/
make -j $(nproc)
cd ../../
make -j $(nproc)
make install
```

```
Set environment variable on plasma startup:

echo "export QT_PLUGIN_PATH=$HOME/.local/lib64/plugins:\$QT_PLUGIN_PATH" > $HOME/.config/plasma-workspace/env/localthemes.sh && chmod +x $HOME/.config/plasma-workspace/env/localthemes.sh
```

---

#### <u>Kubuntu (25.04)</u>

```
sudo apt-get install cmake build-essential libkf5config-dev libkdecorations3-dev \
      libqt5x11extras5-dev qtdeclarative5-dev extra-cmake-modules \
      libkf5guiaddons-dev libkf5configwidgets-dev libkf5windowsystem-dev kirigami2-dev \
      libkf5coreaddons-dev libkf5iconthemes-dev gettext qt3d5-dev libkf5kcmutils-dev \
      qt6-base-dev libkf6coreaddons-dev libkf6colorscheme-dev \
      libkf6config-dev libkf6guiaddons-dev libkf6i18n-dev libkf6iconthemes-dev \
      libkf6windowsystem-dev libkf6kcmutils-dev libkirigami-dev libkf6style-dev
```

```
git clone --single-branch --depth=1 https://github.com/Bali10050/Darkly.git
cd Darkly
./install.sh
```

***

#### <u>NixOS</u>

To install Darkly on NixOS, add the following line to your nixos flake
```nix
environment.systemPackages = with pkgs; [ darkly-qt5 darkly ];
qt.platformTheme = "qt5ct";
```
For home-manager, add the following line
```nix
qt.style.package = with pkgs; [ darkly-qt5 darkly ];
qt.platformTheme.name = "qtct";
```
To apply the theme, use qt5ct or qt6ct and select Darkly

If you want to compile Darkly from its source, do the following
1. add `inputs.darkly.url = "github:Bali10050/Darkly";` to `flake.nix`

2. use the following package names for home-manager or NixOS
```nix
inputs.darkly.packages.${pkgs.system}.darkly-qt5
inputs.darkly.packages.${pkgs.system}.darkly-qt6
```

---

### Alpine Linux / postmarketOS
 
```
doas apk add --virtual build-deps bash build-base clang21-extra-tools git cmake extra-cmake-modules kdecoration-dev \
      kcmutils-dev kcolorscheme-dev kwindowsystem-dev kirigami-dev frameworkintegration-dev \
      kcmutils5-dev kirigami2-dev frameworkintegration5-dev qt5-qtx11extras-dev
```
 
```
git clone --single-branch --depth=1 https://github.com/Bali10050/Darkly.git
cd Darkly
./install.sh
```

```
doas apk del build-deps
```

---

### Transparency
Plasma by default uses the qqc2-desktop-style, that means Qt Quick applications will mostly look like Qt applications.
However we don't really have control over how those applications look.
This also means that if you want to use transparency, you'll need something that can blur things that don't support it by default.
I recommend checking out [kwin-effects-better-blur-dx](https://github.com/xarblu/kwin-effects-better-blur-dx) or [kwin-effects-glass](https://github.com/4v3ngR/kwin-effects-glass) to get around this issue

> [!NOTE]
> These effects conflict with the stock blur effect and other effects replacing it.


