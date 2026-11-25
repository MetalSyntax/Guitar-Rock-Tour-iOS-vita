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
  <img src="https://img.shields.io/badge/Renderer-vitaGL%20%28GLES%201.1%2F2.0%29-orange.svg?style=flat-square" alt="Renderer" />
  <img src="https://img.shields.io/badge/Status-Untested%20on%20console-lightgrey.svg?style=flat-square" alt="Status" />
</p>

<p align="center">
  <a href="#-description">Description</a> •
  <a href="#-features">Features</a> •
  <a href="#-controls">Controls</a> •
  <a href="#-installation">Installation</a> •
  <a href="#-known-issues">Known Issues</a> •
  <a href="#-building-from-source">Build</a> •
  <a href="#-credits">Credits</a>
</p>

---

## 📖 Description

An unofficial, native **iOS-to-PS Vita wrapper port** of *Guitar Rock Tour* (iOS v1.3.7, originally developed by **Gameloft**), a rhythm game. There is no `.so` here: the game's 32-bit ARMv6 Mach-O executable (`GuitarRockTour`, from the 1.3.7 IPA, `cryptid 0`) is loaded by the port's own **Mach-O loader** at a fixed base (`MACHO_SLIDE = 0x98000000`), with its own Objective-C runtime. The Apple frameworks it uses are replaced by native implementations on top of **vitaGL**, OpenAL and the Vita system libraries.

The game uses Gameloft's own C++ engine. The app starts without a MainWindow nib: `UIApplicationMain` is given the delegate class `Framework`, which builds its own window and the `ScreenView` (GL view). The game's `.bar` packs (LZMA) and PowerVR PVRTC textures are read directly from the bundle.

### 🔧 Technical notes

- **Loader and runtime**: the same iOS runtime as the other iOS-to-Vita ports (synced from a master copy with `tools/sync_runtime.sh`), with the game-specific files in `source/port_config.h` and `source/patch.c`.
- **Rebase data**: `tools/ios_prep.py` generates `rebase.bin` (12069 words) and `binds.bin` (690 import slots, 278 symbols) from the decrypted executable.
- **Audio**: the 113 `.ogg` files shipped in the bundle are played through OpenAL.
- **Video**: `Splash.mp4` plays through `MPMoviePlayerController` → `movie.c` (sceAvPlayer), and can be skipped.
- **Controls**: the game is touch-driven (fret buttons and strum). The port maps Vita buttons to screen positions with `controls.txt`; the accelerometer is the left stick.
- **Rotation**: the port defaults to landscape (drawable rotation `1`) because `Info.plist` declares no orientation. Verify this on console.

---

## 🎮 Status & Playability

**Status: Untested on console** (VPK `01.00`, for the iOS 1.3.7 build)

The port is built and its data is staged, but it has not been run on a PS Vita yet. The first console run is the next step.

- [x] **Build and data staging**: `build/guitarrocktour.vpk` builds, and `ux0_data/guitarrocktour/` is staged (`rebase.bin`, `binds.bin`, `controls.txt`).
- [x] **Imports**: every import resolves to an implementation, an auto-generated empty class, a synthesized `NSString` constant, or a logged `unimpl` stub.
- [ ] **Console boot**: not run yet.
- [ ] **Graphics, audio, video, touch and controls**: implemented, not yet verified on console.

---

## ✨ Features

| Feature | Status | Notes |
| :--- | :---: | :--- |
| Boots to gameplay | 🧪 | Not run on console yet |
| Graphics / renderer | 🧪 | vitaGL (GLES 1.1 and 2.0 paths in the runtime); PVRTC textures decoded by the game |
| Audio & music | 🧪 | 113 `.ogg` tracks through OpenAL; not verified on console |
| Video / cutscenes | 🧪 | `Splash.mp4` via sceAvPlayer, skippable; not verified on console |
| Physical buttons | 🧪 | Buttons map to screen positions in `controls.txt`; not verified on console |
| Analog sticks / camera | 🧪 | Accelerometer used as the left stick; not verified on console |
| Touch screen | 🧪 | The game is touch-driven (fret buttons and strum); not verified on console |
| Button remapping / port menu | 🧪 | SELECT + START menu (screen filter, size, rotation); not verified on console |
| Save data | 🧪 | Saved to the iOS Documents folder (`Documents/`); not verified on console |
| Native trophies | ➖ | No trophies in this port |
| Languages | 🧪 | Not documented or verified |
| Performance | 🧪 | Rhythm timing and FPS need measuring on console |
| Online / IAP / ads | ➖ | Store and DLC purchase classes exist in the binary; no online support is documented <!-- TODO: confirm stub behavior --> |
| PS TV | 🧪 | Not tested on PS TV |

Legend: `✅ Working (verified on console) · 🧪 Implemented, not yet verified on console · 🟡 Partial · ❌ Not working · ➖ Not applicable · ❔ Not documented yet`

---

## 🎯 Controls

The game is driven by touch. Each Vita button taps one point on the screen, set in `ux0:data/guitarrocktour/controls.txt` (coordinates of what is drawn, 480x320 landscape, origin top-left). The file can be edited by FTP without recompiling. Pressing **SELECT + START** opens the port menu, which can also change the rotation.

| Vita input | Action |
| :--- | :--- |
| **Front touchscreen** | Fret buttons and strum (the game's own touch controls) |
| **Left stick / D-Pad left-right** | Tilt (accelerometer) |
| **Buttons in `controls.txt`** | Each taps the screen point set for it |
| **SELECT + START** | Port menu (see below) |

### ⚙️ Options

The port menu is opened with **SELECT + START**. Settings are saved to `ux0:data/guitarrocktour/options.txt`. The port menu changes the screen filter, screen size and rotation (see `source/options.c`). <!-- TODO: list every option and its values from `source/options.c`. -->

---

## 📋 Prerequisites

To run this port on your PS Vita or PS TV, you will need:

1. A PS Vita / PS TV console running Custom Firmware (**Enso 3.60 / 3.65** recommended).
2. **`kubridge.skprx`** in `ur0:tai/config.txt` under `*KERNEL`.
3. **`libshacccg.suprx`** in `ur0:data/` (extract it with [ShaRKBR33D](https://github.com/OsirizX/ShaRKBR33D)).
4. A legally obtained, **decrypted** (`cryptid 0`) copy of **Guitar Rock Tour 1.3.7** for iOS (`.ipa`).

---

## 📦 Installation

1. Install `build/guitarrocktour.vpk` (Title ID `PSVGRT001`) on your console with **VitaShell**.
2. Prepare the data on your computer with `tools/stage_data.sh path/to/X.app`. It builds `ux0_data/guitarrocktour/`.
3. Copy the staged data to `ux0:data/guitarrocktour/`, for example with `python3 -I tools/deploy_data.py` (FTP to VitaShell).
4. Launch **Guitar Rock Tour** from the LiveArea.

### Final File Structure in `ux0:data/guitarrocktour/`

```text
ux0:data/guitarrocktour/
├── game_app/         <- contents of the .app bundle (executable `GuitarRockTour`, .bar packs, .ogg tracks)
├── rebase.bin        <- rebase table generated by tools/ios_prep.py
├── binds.bin         <- import slots generated by tools/ios_prep.py
├── controls.txt      <- button screen positions (see Controls)
├── Documents/        <- iOS Documents folder (save data)
├── options.txt       <- created by the port menu
└── logs/             <- runtime logs (guitarrocktour_NNN.log)
```

---

## 🐛 Known Issues

- **Not run on console yet**: the first console run is still pending, so boot, graphics and audio are unverified.
- **Rhythm timing**: audio/video sync and touch latency matter for a rhythm game and must be measured on console.
- **Fret button positions**: the coordinates in `controls.txt` must be calibrated from a screenshot of the real screen.
- **Rotation**: `Info.plist` declares no orientation; the default landscape rotation must be verified on console.
- **Logs and crash dumps**: run `python3 -I tools/deploy_data.py --logs` to fetch `logs/guitarrocktour_NNN.log` and crash dumps (`.psp2dmp`, written by the system to `ux0:data/`).

---

## 🔨 Building from Source

### Prerequisites

- [VitaSDK](https://vitasdk.org/) (`$VITASDK`) with `vitaGL` (vendored in `vendor/vitaGL`, built with `SOFTFP_ABI=1`).
- CMake 3.14+, Python 3 (for the tools), `ffmpeg` if the audio conversion step is used.
- The decrypted `.app` bundle (never committed).

### Compilation Commands

```bash
git clone <!-- TODO: repository URL; this repository has no git origin remote -->
cd guitarrocktour-iOS-vita

# Stage the console data (bundle, rebase.bin, binds.bin)
tools/stage_data.sh path/to/X.app

# Configure and build the VPK
cmake -B build
cmake --build build
```

This produces `build/guitarrocktour.vpk` (and `build/eboot.bin`).

### Deploy & Debug

```bash
python3 -I tools/deploy_data.py          # incremental upload of ux0_data/guitarrocktour/
python3 -I tools/deploy_data.py --logs   # fetch logs and crash dumps into ./logs/
```

Architecture and progress notes: [`PORTING_PLAN.md`](PORTING_PLAN.md) and [`port_progress.md`](port_progress.md).

---

## 📁 Project Structure

- `source/`: Loader and runtime: `macho.c` (Mach-O loader), `asm.S` (guest call glue), `objc.c` / `foundation.c` / `uikit.c` (Objective-C and UIKit shims), `gles.c` (GLES on vitaGL), `audio.c` / `openal.c` / `coreaudio.c` (audio), `movie.c` (video), `options.c` (port menu), `input.c` (touch and buttons), `port_config.h` and `patch.c` (game-specific settings and patches).
- `tools/`: `stage_data.sh`, `deploy_data.py`, `ios_prep.py`, `macho_prep.py`, `annotate.py`, `cgbi_check.py`, `gen_cxx.py`, `nib_prep.py`, `printf_check.py`, `sync_runtime.sh`, `controls.example.txt`.
- `extras/livearea/`: LiveArea assets (`icon0.png`, `pic0.png`, `startup.png`, `bg0.png`, `template.xml`).
- `vendor/vitaGL/`: vitaGL built from source.
- `docs/`: generated reports (`macho_report.txt`).
- `PORTING_PLAN.md`: Living plan and engine findings.
- `port_progress.md`: Progress log and the console test checklist.

---

## 📜 Disclaimer

**Guitar Rock Tour** is a trademark of **Gameloft**. The work presented in this repository is unofficial and is not produced, endorsed, or sanctioned by Gameloft or any affiliated entities.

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

- **Gameloft:** Original developer and publisher of *Guitar Rock Tour*.
- **Wonder Diaz:** This port.
- **Rinnegatamante:** For [`vitaGL`](https://github.com/Rinnegatamante/vitaGL) and continued support to the PS Vita porting scene.
- **TheFloW:** For `kubridge` and foundational techniques for loading executables on PS Vita.
- **OsirizX:** For [ShaRKBR33D](https://github.com/OsirizX/ShaRKBR33D).
- Special thanks to the PS Vita homebrew and porting community.

---

## 📄 License

<!-- TODO: no LICENSE file in this repository. Confirm the license of the loader code before publishing a release. -->
