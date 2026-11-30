<h1 align="center">
  <img src="extras/livearea/pic0.png" alt="Guitar Rock Tour PS Vita Banner" width="700"><br>
  Guitar Rock Tour · PS Vita Port
</h1>

<p align="center">
  <b>Native port of Guitar Rock Tour (Gameloft) for PlayStation Vita and PlayStation TV.</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Platform-PS%20Vita%20%7C%20PS%20TV-003791.svg?style=flat-square&logo=playstation" alt="Platform" />
  <img src="https://img.shields.io/badge/Origin-iOS-000000.svg?style=flat-square&logo=apple" alt="Origin" />
  <img src="https://img.shields.io/badge/Title%20ID-PSVGRT001-ff69b4.svg?style=flat-square" alt="Title ID" />
  <img src="https://img.shields.io/badge/Engine-Gameloft%20C%2B%2B%20%28in--house%29-brightgreen.svg?style=flat-square" alt="Engine" />
  <img src="https://img.shields.io/badge/Renderer-vitaGL%20%28GLES%201.1%29-orange.svg?style=flat-square" alt="Renderer" />
  <img src="https://img.shields.io/badge/Status-Playable%20%28beta%20v0.1%29-brightgreen.svg?style=flat-square" alt="Status" />
</p>

<p align="center">
  <a href="#-description">Description</a> •
  <a href="#-status--playability">Status & Playability</a> •
  <a href="#-controls">Controls</a> •
  <a href="#-installation">Installation</a> •
  <a href="#-known-issues">Known Issues</a> •
  <a href="#-building-from-source">Build</a> •
  <a href="#-credits">Credits</a>
</p>

---

## 📖 Description

An unofficial, native **iOS-to-PS Vita wrapper port** of *Guitar Rock Tour* (iOS v1.3.7, originally developed by **Gameloft**). There is no Android `.so` and no JNI here: this port ships its own **Mach-O loader** and **Objective-C runtime** that map the official 32-bit ARMv6 iOS executable (`GuitarRockTour`, from the decrypted 1.3.7 IPA) into PS Vita RAM at `MACHO_SLIDE = 0x98000000` and replace the Apple frameworks it uses (Foundation, UIKit, OpenGL ES, OpenAL, MediaPlayer) with native implementations on top of **vitaGL**, **OpenAL**, **sceAvPlayer**, and the Vita system libraries.

The game runs on Gameloft's in-house C++ engine (`Framework` app delegate and `ScreenView` GL view, reading `.bar` LZMA archives and PowerVR PVRTC textures directly from the bundle).

---

## 🎨 LiveArea

<table>
  <tr>
    <th align="center">Icon (<code>icon0.png</code>)</th>
    <th align="center">Startup (<code>startup.png</code>)</th>
  </tr>
  <tr>
    <td align="center"><img src="extras/livearea/icon0.png" alt="Guitar Rock Tour LiveArea Icon" width="128"></td>
    <td align="center"><img src="extras/livearea/startup.png" alt="Guitar Rock Tour LiveArea Startup" width="280"></td>
  </tr>
  <tr>
    <th align="center">Background (<code>bg0.png</code>)</th>
    <th align="center">Banner (<code>pic0.png</code>)</th>
  </tr>
  <tr>
    <td align="center"><img src="extras/livearea/bg0.png" alt="Guitar Rock Tour LiveArea Background" width="420"></td>
    <td align="center"><img src="extras/livearea/pic0.png" alt="Guitar Rock Tour LiveArea Banner" width="420"></td>
  </tr>
</table>

---

## 🎮 Status & Playability

**Status: Playable (beta v0.1)** — On physical PS Vita hardware, the intro movie (`Splash.mp4`), menus, and song gameplay all run with OpenAL `.ogg` audio, 4-finger front multitouch, and mapped fret/Star Power buttons (`logs/guitarrocktour_019.log`, 12,963 frames presented without crashing).

- [x] **Mach-O loader & ObjC runtime**: maps `GuitarRockTour` (`0x00001000–0x00220000` → `0x98001000`, `TEXT` `0xB7000` bytes, 2 segments, entry `0x00003C58`) with `12,062` rebase words, `690` import slots (`0` unimplemented imports), `68` CFStrings, `18` game classes (`105` total), and `9` module initializers; `source/patch.c` restores 7 literal-pool constants that heuristic rebasing misidentified. *Verified on console.*
- [x] **Graphics**: OpenGL ES 1.1 → **vitaGL** (`SOFTFP_ABI=1`). Draws a `320×480` framebuffer rotated to landscape (`PORT_ROTATION 1`, landscape right) and presented at `960×544` (original aspect `816×544` with side bars by default; full screen `960×544` via the options menu). 3D stages, PVRTC textures, note trails, and falling notes render properly. *Verified on console.*
- [x] **Video**: `Splash.mp4` plays at boot via `MPMoviePlayerController` (`movie.c` / `sceAvPlayer`) and transitions cleanly to the menu. *Verified on console.*
- [x] **Audio**: plays the 113 bundled `.ogg` music and SFX files (`music_00.ogg`–`music_15.ogg`, `sfx_00.ogg`–`sfx_26.ogg`, etc.) through **OpenAL** (mixer thread pinned to CPU core 2). *Verified on console.*
- [x] **Touch & Controls**: supports up to **4 simultaneous front-touch fingers** plus **7 mapped physical buttons** (`controls.txt`: 4 frets, Star Power on L/R triggers, Pause on Start) and rear touch quadrants (`REAR_TL`/`REAR_TR`/`REAR_BL`/`REAR_BR`), all remappable via **Select + Start**. *Verified on console.*
- [x] **Options menu** (**Select + Start**): screen size, filter, MSAA, rotation, V-Sync, CPU/GPU clock, button guide overlay, iPhone profile, and live button remapping saved to `options.txt` and `controls.txt`. *Verified on console.*
- [x] **Language & Settings saves**: reads the Vita system language (`lang_SP.bar` loaded for Spanish) and reads/writes `ux0:data/guitarrocktour/Documents/setting_data.sav`. *Verified on console.*
- [x] **Performance**: runs at ~56.6 FPS in menus and ~40–50 FPS during song gameplay (`444/222 MHz`, V-Sync on, triple buffering), with brief drops to ~16–22 FPS while loading `.bar` archives and `.ogg` tracks. *Verified on console.*
- [ ] **Long-session & career save (`data.sav`)**: `setting_data.sav` is confirmed working on console; full career progression (`data.sav`) persistence across restarts and 30-minute endurance runs still need dedicated testing.

---

## ✨ Features

| Feature | Status | Notes |
| :--- | :---: | :--- |
| Boots to gameplay | ✅ | Intro movie, menus, song selection, and gameplay verified on hardware |
| Graphics / renderer | ✅ | vitaGL (GLES 1.1), PVRTC textures, 3D venues, trails and falling notes |
| Audio & music | ✅ | 113 `.ogg` music and SFX tracks via OpenAL (mixer on core 2) |
| Video / cutscenes | ✅ | `Splash.mp4` via `sceAvPlayer` (`movie.c`) |
| Physical buttons | ✅ | 4 frets (`LEFT`, `DOWN`, `CIRCLE`, `CROSS`), Star Power (`L`/`R`), `START` pause |
| Touch screen | ✅ | 4-finger simultaneous front multitouch + optional rear touch quadrants |
| Port menu & remapping | ✅ | `SELECT + START` video/performance options & live `controls.txt` remapper |
| Save data | 🟡 | `Documents/setting_data.sav` verified on console; `data.sav` career persistence pending full test |
| Native trophies | ➖ | Not implemented |
| Languages | ✅ | System language auto-detected (e.g. `lang_SP.bar` verified on console) |
| Performance | ✅ | ~56 FPS menus, ~40–50 FPS in-song (`444/222 MHz`); brief `.bar`/`.ogg` load dips |
| Online / IAP / ads | ➖ | `IGPInfoSender` and DLC/Store calls are stubbed/bypassed |
| PS TV | 🧪 | Supported in build (`controls.txt` button mapping); not tested separately on PS TV hardware |

Legend: `✅ Working (verified on console) · 🧪 Implemented, not yet verified on console · 🟡 Partial · ❌ Not working · ➖ Not applicable`

---

## 🎯 Controls

The game supports both **4-finger front multitouch** and **physical Vita buttons**. Each button taps a coordinate in `ux0:data/guitarrocktour/controls.txt` (written in the `320×480` native view space so mappings stay aligned across rotations) and can be edited over FTP or remapped live inside the **Select + Start** menu.

| Input | Action | Status |
| :---: | :--- | :---: |
| **Front Touchscreen** | 4-finger multitouch for frets, strum, and menus | ✅ Working |
| **D-Pad Left** | Fret 1 — Green `(40, 445)` | ✅ Working |
| **D-Pad Down** | Fret 2 — Red `(120, 445)` | ✅ Working |
| **Circle (●)** | Fret 3 — Yellow `(200, 445)` | ✅ Working |
| **Cross (✖)** | Fret 4 — Blue `(280, 445)` | ✅ Working |
| **L Trigger / R Trigger** | Star Power `(240, 70)` | ✅ Working |
| **Start** | In-game Pause `(295, 25)` (triggers on release) | ✅ Working |
| **Select + Start** | Open Port Options & Controls menu | ✅ Working |

> [!TIP]
> Available button tokens for `controls.txt` and the in-game remapper: `CROSS`, `CIRCLE`, `SQUARE`, `TRIANGLE`, `LTRIGGER`, `RTRIGGER`, `START`, `SELECT`, `UP`, `DOWN`, `LEFT`, `RIGHT`, and rear touchpad quadrants `REAR_TL`, `REAR_TR`, `REAR_BL`, `REAR_BR`.

### Options menu (Select + Start)

Hold **Select + Start** at any time to open the overlay panel. **Up/Down** selects a row, **Left/Right** or **Cross** changes the value, and **Circle** or **Start** saves to `ux0:data/guitarrocktour/options.txt` and `controls.txt`.

| Row | Values | Notes |
| :--- | :--- | :--- |
| **Screen size** | `ORIGINAL ASPECT` · `FULL SCREEN` | Default: `ORIGINAL ASPECT` (`816×544` with side bars). `FULL SCREEN` stretches to `960×544`. |
| **Screen filter** | `BILINEAR (SMOOTH)` · `SHARP BILINEAR` | Default: `SHARP BILINEAR`. |
| **Anti-aliasing (MSAA)** | `OFF` · `2X` · `4X` | Default: `OFF`. Applies after restarting the game. |
| **Rotation** | `NONE` · `LANDSCAPE RIGHT` · `LANDSCAPE LEFT` | Default: `LANDSCAPE RIGHT` (`1`). |
| **FPS / V-Sync** | `VSYNC (LOCKED)` · `UNCAPPED (FAST)` | Default: `VSYNC (LOCKED)`. |
| **CPU / GPU clock** | `444/222 MHz (MAX)` · `333/166 MHz (BALANCED)` | Default: `444/222 MHz (MAX)`. |
| **Button guide** | `HIDDEN` · `SHOWN (VITA OVERLAY)` | Default: `HIDDEN`. Draws button markers at mapped coordinates. |
| **iPhone profile** | `IPHONE 2G` · `IPHONE 3G` · `IPOD TOUCH 2G` · `IPHONE 3GS` · `IPOD TOUCH 3G` | Default: `IPHONE 3GS` (`iPhone2,1`). Applies after restarting the game. |
| **Controls** | Any token listed above | One row per mapped action in `controls.txt`. |

Hand-editable keys in `ux0:data/guitarrocktour/options.txt`: `filter=bilinear|sharp`, `msaa=0|2|4`, `rotation=0|1|2`, `stretch=0|1`, `vsync=0|1`, `clock=0|1`, `guide=0|1`, `device=iPhone1,1|iPhone1,2|iPod2,1|iPhone2,1|iPod3,1`.

---

## 📋 Prerequisites

1. **CFW & Plugins**: PS Vita / PS TV on Custom Firmware (**Enso 3.60 / 3.65** recommended) with `kubridge.skprx` under `*KERNEL` in `ur0:tai/config.txt`:
   ```ini
   *KERNEL
   ur0:tai/kubridge.skprx
   ```
2. **Shader Compiler**: `libshacccg.suprx` in `ur0:data/` (extract it with [ShaRKBR33D](https://github.com/OsirizX/ShaRKBR33D)).
3. **Game Files**: a legally obtained, **decrypted** (`cryptid 0`) copy of **Guitar Rock Tour v1.3.7** for iOS (`.ipa`). Open it as a ZIP and extract `Payload/GuitarRockTour.app/`. Run `tools/stage_data.sh` on a PC (see [Building from Source](#-building-from-source)) to stage the bundle and generate `rebase.bin` and `binds.bin`. Other versions will not match the generated tables or literal patches.

---

## 📦 Installation

1. **Stage and copy the data** to `ux0:data/guitarrocktour/` (over USB or VitaShell FTP via `python3 -I tools/deploy_data.py`):
   ```text
   ux0:data/guitarrocktour/
   ├── game_app/         <- contents of Payload/GuitarRockTour.app/ (executable, .bar packs, .ogg tracks)
   ├── rebase.bin        <- relocation table generated by tools/ios_prep.py
   ├── binds.bin         <- import table generated by tools/ios_prep.py
   ├── nib.txt           <- precompiled MainWindow nib (if present)
   ├── nibs/             <- precompiled view-controller nibs (if present)
   ├── controls.txt      <- 7-button -> touch mapping (editable without recompiling)
   ├── options.txt       <- created automatically by the Select + Start options menu
   ├── Documents/        <- created automatically — save data (setting_data.sav, data.sav)
   └── logs/             <- created automatically — guitarrocktour_NNN.log, one per run
   ```
2. **Install VPK**: install `guitarrocktour.vpk` (Title ID `PSVGRT001`, version `01.00`) with **VitaShell**.
3. **Launch** *Guitar Rock Tour* from the LiveArea.

---

## 🐛 Known Issues

- **Loading frame drops**: brief FPS drops to ~16–22 FPS occur while decompressing `.bar` character/animation archives and opening `.ogg` tracks before a song starts.
- **Original aspect vs. full screen**: by default (`PORT_STRETCH 0`), the `320×480` image rotated to landscape renders at `816×544` with 72 px side bars on each side; switch **Screen size** to `FULL SCREEN` (`960×544`) in **Select + Start** if you prefer stretched widescreen.
- **Career save (`data.sav`) & PS TV**: `setting_data.sav` is verified on console, while full career progression (`data.sav`) across restarts and standalone PS TV testing are not yet verified.
- **Online / DLC features disabled**: `IGPInfoSender` and Store/DLC network calls are stubbed/bypassed (`+[NSData dataWithContentsOfURL:]` is unimplemented).
- **Logs and crash dumps**: runtime logs are written to `ux0:data/guitarrocktour/logs/guitarrocktour_NNN.log`; system crash dumps (`.psp2dmp`) are written to `ux0:data/` (not inside the game folder).

---

## 🔨 Building from Source

### Prerequisites

- [VitaSDK](https://vitasdk.org/) (`$VITASDK`, softfp) with `vitashark`, `openal`, `vorbis`/`ogg`, `mathneon`, `freetype`, `libpng`, `zlib`, `bzip2`, and `kubridge`. `vitaGL` is vendored in `vendor/vitaGL/` and built automatically with `SOFTFP_ABI=1`.
- CMake 3.14+, Python 3 (for the tools), `ffmpeg` (if staging an app that requires audio conversion).
- The decrypted `Payload/GuitarRockTour.app` folder linked as `game_app` in the repo root (never committed).

### Compilation Commands

```bash
git clone https://github.com/MetalSyntax/Guitar-Rock-Tour-iOS-vita.git
cd Guitar-Rock-Tour-iOS-vita
ln -s /path/to/Payload/GuitarRockTour.app game_app

# Stage console data into ux0_data/guitarrocktour/
# (copies the bundle and generates rebase.bin / binds.bin / nib.txt)
tools/stage_data.sh

# Build eboot.bin and guitarrocktour.vpk
export VITASDK=$HOME/vitasdk
cmake -S . -B build
cmake --build build
```

This produces `build/guitarrocktour.vpk` and `build/eboot.bin`.

### Deploy & Debug (over VitaShell FTP)

```bash
python3 -I tools/deploy_data.py          # incremental upload of ux0_data/guitarrocktour/
python3 -I tools/deploy_data.py --logs   # fetch logs and .psp2dmp crash dumps into ./logs/
```

A crash PC in `0x98xxxxxx` minus `0x98000000` is the Mach-O virtual address: annotate it with `python3 -I tools/annotate.py`. Architecture and progress notes: [`PORTING_PLAN.md`](PORTING_PLAN.md) and [`port_progress.md`](port_progress.md).

---

## 📁 Project Structure

- `source/`: Mach-O loader (`macho.c`, `asm.S`), Objective-C / Foundation / UIKit shims (`objc.c`, `foundation.c`, `uikit.c`, `ios5.c`), vitaGL renderer (`gles.c`), OpenAL / audio / video (`openal.c`, `audio.c`, `coreaudio.c`, `movie.c`), input & options (`input.c`, `options.c`), and game-specific configuration/patches (`port_config.h`, `patch.c`).
- `tools/`: `stage_data.sh`, `ios_prep.py` (`rebase.bin` and `binds.bin`), `nib_prep.py`, `deploy_data.py`, `annotate.py`, `sync_runtime.sh`.
- `vendor/vitaGL/`: vendored vitaGL built from source.
- `extras/livearea/`: LiveArea assets (`icon0.png`, `pic0.png`, `bg0.png`, `startup.png`, `template.xml`).
- `PORTING_PLAN.md` & `port_progress.md`: porting plan and console testing log.

---

## 📜 Disclaimer

**Guitar Rock Tour** is a registered trademark of **Gameloft**. The work presented in this repository is unofficial and is not produced, endorsed, or sanctioned by Gameloft or any affiliated entities.

This software does NOT contain original game code, binaries, copyrighted graphics, or game assets. The authors do not promote or condone piracy in any way. To play, you must provide your own legally obtained, **decrypted** copy of the iOS `.ipa`.

---

## ☕ Support My Work

This project is **free** and will stay free. If you enjoy it, a tip from **$1** helps me keep porting games to the PS Vita:

<p align="center">
  <a href="https://ko-fi.com/metalsyntax"><img src="https://ko-fi.com/img/githubbutton_sm.svg" alt="Support me on Ko-fi"></a>
</p>

- **Ko-fi:** [ko-fi.com/metalsyntax](https://ko-fi.com/metalsyntax)
- **PayPal:** [paypal.me/MetalSyntax](https://paypal.me/MetalSyntax)
- **Bitcoin (BTC):** `133HdCsaWxdjTfmwpgGVykByhNBV338uRc`

**Ko-fi supporters get:**
- **Early access** to new ports before their public release (test builds of upcoming projects).
- **Data preparation scripts and step-by-step guides** to set up your own game files for each new port.
- A say in which games I port next.

> Game files are never distributed. You always need your own legally obtained copy of the game.

---

## 👥 Credits

- **Guitar Rock Tour** is intellectual property of **Gameloft**.
- **vitaGL** graphics library by [Rinnegatamante](https://github.com/Rinnegatamante/vitaGL).
- **kubridge** plugin by [Bythos](https://github.com/bythos14/kubridge).
- **OpenAL Soft**, **libvorbis**, **libogg**, **FreeType**, **libpng**, **zlib**, and **bzip2** projects.
- **ShaRKBR33D** by [OsirizX](https://github.com/OsirizX/ShaRKBR33D).
- The **iOS Mach-O loader** and shared runtime are based on [`ios-loader-boilerplate`](https://github.com/MetalSyntax/ios-loader-boilerplate), [`Inotia2-vita`](https://github.com/MetalSyntax/Inotia2-vita), [`HAWX-vita`](https://github.com/MetalSyntax/HAWX-vita), and [`PES-2011-iOS-vita`](https://github.com/MetalSyntax/PES-2011-iOS-vita).
- Special thanks to the PS Vita homebrew and porting community.

---

## 📄 License

The loader and runtime wrapper code follow the MIT-licensed PS Vita loader framework (see the upstream loader repositories in [Credits](#-credits)). The original game, its assets, and its executable are not distributed with this project.

---

## 🐛 Reporting Bugs & Crashes

If you run into a crash, freeze, or graphical/audio glitch, please open an issue on [GitHub Issues](https://github.com/MetalSyntax/Guitar-Rock-Tour-iOS-vita/issues) with:

1. Your PS Vita / PS TV model, firmware/CFW version (e.g. Enso 3.60 / 3.65), and `kubridge` version.
2. Steps to reproduce the issue (which song, menu, or option triggered it).
3. The latest log file from `ux0:data/guitarrocktour/logs/` (`guitarrocktour_NNN.log`).
4. Any crash dump (`ux0:data/psp2core-*.psp2dmp`, including `GPUCRASH` dumps) if the system generated one.

