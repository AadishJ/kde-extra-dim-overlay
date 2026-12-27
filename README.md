<div align="center">

# 🌙 KDE Extra Dim Overlay

**Go darker than your screen’s minimum brightness.**

For KDE Plasma 6 on Wayland

![License: MIT](https://img.shields.io/badge/license-MIT-blue)
![Platform: KDE Plasma](https://img.shields.io/badge/platform-KDE%20Plasma%206-1d99f3)
![Qt 6](https://img.shields.io/badge/Qt-6-41cd52)

![Demo](screenshots/demo.gif)

</div>

Is your screen still too bright at night, even at the lowest setting? Just keep pressing **Brightness Down**. Extra Dim takes over where your backlight stops.

## ✨ Features

- **Uses your brightness keys.** There is nothing new to learn.
- **Feels native.** Popups are drawn by Plasma and follow your theme.
- **Stays out of the way.** Clicks and scrolling pass straight through.
- **Covers every monitor**, including fullscreen apps and videos.
- **Never fully black.** Dimming is capped so you can still see your screen.
- **Configurable**, with optional custom shortcuts.

## ⌨️ How it works

| You press           | Above minimum brightness | At minimum brightness                           |
| ------------------- | ------------------------ | ----------------------------------------------- |
| **Brightness Down** | Lowers brightness        | Adds extra dim                                  |
| **Brightness Up**   | Raises brightness        | Removes extra dim first, then raises brightness |

If brightness rises above minimum another way, such as with the slider, extra dim switches off.

## 📦 Installation

### Arch Linux and derivatives

```bash
git clone https://github.com/AadishJ/kde-extra-dim-overlay.git
cd kde-extra-dim-overlay
yay -Bi .          # or: makepkg -si
```

Then start it, now and at every login:

```bash
systemctl --user daemon-reload
systemctl --user enable --now kde-extra-dim-overlay
```

To update later, run this inside the same folder:

```bash
git pull
yay -Bi .
systemctl --user daemon-reload
systemctl --user restart kde-extra-dim-overlay
```

### Other distributions

> **Note:** only Arch has had a build so far. These steps are untested, and package names may differ between releases. Reports are welcome.

You need **KDE Plasma 6 on Wayland**. First install the build tools and libraries.

**Fedora**

```bash
sudo dnf install git cmake gcc-c++ qt6-qtbase-devel kf6-kglobalaccel-devel layer-shell-qt-devel
```

**Debian 13+ and Kubuntu 25.04+**

```bash
sudo apt install git cmake g++ qt6-base-dev libkf6globalaccel-dev liblayershellqtinterface-dev
```

**openSUSE Tumbleweed**

```bash
sudo zypper install git cmake gcc-c++ qt6-base-devel kf6-kglobalaccel-devel layer-shell-qt6-devel
```

Then build, install and start it:

```bash
git clone https://github.com/AadishJ/kde-extra-dim-overlay.git
cd kde-extra-dim-overlay
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr
cmake --build build
sudo cmake --install build
systemctl --user daemon-reload
systemctl --user enable --now kde-extra-dim-overlay
```

Keep this folder, as you need it to uninstall. To update, run:

```bash
git pull
cmake --build build
sudo cmake --install build
systemctl --user daemon-reload
systemctl --user restart kde-extra-dim-overlay
```

## ⚙️ Configuration

The config file is created on first run at `~/.config/kde-extra-dim-overlay.conf`. Changes apply when you save it.

```ini
[Overlay]
auto_enable_at_minimum_brightness=true
enabled_on_start=false
minimum_alpha=0
maximum_alpha=220
step_alpha=11
dim_alpha=120

[Shortcuts]
toggle=none
increase=none
decrease=none
```

| Setting                             | Meaning                                          |
| ----------------------------------- | ------------------------------------------------ |
| `auto_enable_at_minimum_brightness` | Let Brightness Down add extra dim                |
| `enabled_on_start`                  | Start already dimmed                             |
| `minimum_alpha`                     | Lightest dim level once active (0–230)           |
| `maximum_alpha`                     | Darkest dim level (up to 230)                    |
| `step_alpha`                        | How much each key press changes                  |
| `dim_alpha`                         | Level used by the toggle shortcut and at startup |

Shortcuts take key names such as `Meta+Shift+D`. Use `none` to leave one unset.

## 🩺 Troubleshooting

**Nothing happens when I press the brightness keys**

```bash
systemctl --user status kde-extra-dim-overlay
journalctl --user -u kde-extra-dim-overlay -b
```

**Brightness keys stopped working**

Give them back to KDE:

```bash
kde-extra-dim-overlay --restore-keys
```

**The popup is hard to read when very dim**

Lower `maximum_alpha`, for example to `180`.

## 🗑️ Uninstall

Stop the service first:

```bash
systemctl --user disable --now kde-extra-dim-overlay
```

Then remove the app. On **Arch**:

```bash
sudo pacman -R kde-extra-dim-overlay
# only if a debug package was installed
sudo pacman -R kde-extra-dim-overlay-debug
```

On **other distributions**, from the project folder:

```bash
sudo xargs -d '\n' rm -f < build/install_manifest.txt
```

Check that your brightness keys work. If they don't, open **System Settings → Keyboard → Shortcuts → Power Management** and reassign **Increase Screen Brightness** and **Decrease Screen Brightness**.

To delete your settings:

```bash
rm ~/.config/kde-extra-dim-overlay.conf
```

## 🤝 Contributing

Bug reports and pull requests are welcome. When reporting a bug, please include your Plasma version and the log output shown above.

```text
code/     application source
data/     default config and systemd service
PKGBUILD  Arch package
```

## 📄 License

Released under the [MIT License](LICENSE).
