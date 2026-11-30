# Guitar Rock Tour (PS Vita) — Beta Release v0.1

First public build of the native iOS-to-PS Vita wrapper port of *Guitar Rock Tour* (iOS v1.3.7). On physical hardware, the intro movie (`Splash.mp4`), menus, and song gameplay all work with OpenAL `.ogg` audio, 4-finger front multitouch, and mapped fret/Star Power buttons (`logs/guitarrocktour_019.log`).

## 📦 Release Package Contents

- **`guitarrocktour.vpk`** — the loader and runtime (Title ID `PSVGRT001`, version `01.00`), including LiveArea assets. No game code or assets.
- **`rebase.bin`** — relocation table for the v1.3.7 `GuitarRockTour` executable (12,062 words, with 7 false-positive literal-pool entries removed).
- **`binds.bin`** — import slot table for the Apple framework symbols used by the executable (690 slots / 278 symbols).
- **`controls.txt`** — default 7-button → touch mapping for the Guitar Rock Tour fret lane, Star Power, and Pause (editable without recompiling).

## 🛠️ What are rebase.bin and binds.bin?

The Mach-O loader maps the 32-bit ARMv6 iOS executable at a fixed slide (`0x98000000`). `rebase.bin` lists every word holding an absolute address that must be offset by that slide, and `binds.bin` lists the import slots resolved to native Vita shims. Both files are generated from your own decrypted executable by `tools/ios_prep.py` (invoked by `tools/stage_data.sh`, using the command `python3 -I tools/ios_prep.py ux0_data/guitarrocktour/game_app/GuitarRockTour ux0_data/guitarrocktour`); the attached files match the v1.3.7 IPA.

## 🚀 Player Installation Guide

1. **Requirements**: Custom Firmware (**Enso 3.60 / 3.65** recommended), **`kubridge.skprx`** under `*KERNEL` in `ur0:tai/config.txt`, and **`libshacccg.suprx`** in `ur0:data/`.
2. **Game files**: a legally obtained, decrypted (`cryptid 0`) *Guitar Rock Tour* **v1.3.7** IPA. Extract `Payload/GuitarRockTour.app/` and place its contents into `ux0:data/guitarrocktour/game_app/` (or run `tools/stage_data.sh path/to/GuitarRockTour.app` on a PC with Python 3 to generate `ux0_data/guitarrocktour/` automatically).
3. **Copy** the prepared data (`game_app/`, `rebase.bin`, `binds.bin`, `controls.txt`, plus `nib.txt`/`nibs/` if generated) to `ux0:data/guitarrocktour/` on the PS Vita.
4. **Install** `guitarrocktour.vpk` using **VitaShell**.
5. **Options**: hold **Select + Start** in game to configure screen size, filter, MSAA, rotation, V-Sync, CPU/GPU clock, button guide overlay, iPhone profile, and live button remapping (saved to `options.txt` and `controls.txt`).

## 🎮 Controls

| Input | Action | Status |
| :---: | :--- | :---: |
| **Front Touchscreen** | 4-finger multitouch for frets, strum, and menus | ✅ Working |
| **D-Pad Left** | Fret 1 — Green `(40, 445)` | ✅ Working |
| **D-Pad Down** | Fret 2 — Red `(120, 445)` | ✅ Working |
| **Circle (●)** | Fret 3 — Yellow `(200, 445)` | ✅ Working |
| **Cross (✖)** | Fret 4 — Blue `(280, 445)` | ✅ Working |
| **L Trigger / R Trigger** | Star Power `(240, 70)` | ✅ Working |
| **Start** | In-game Pause `(295, 25)` (triggers on release) | ✅ Working |
| **Select + Start** | Port Options & Controls menu | ✅ Working |

## 📋 Changelog (v0.1)

- **Invisible falling notes (`PaintNote`)**: heuristic rebasing in `ios_prep.py` offset fixed-point literal constant `0x001dffff` (`479.999` threshold in `CGameplayElement::Paint`) to `0x981dffff`, making signed `cmp posY, r6; bgt` skip every `PaintNote` draw call → restored `0x128dc` and 6 other literal-pool constants in `source/patch.c` (`patch_init`) and removed the 7 false entries from `rebase.bin` (`12,069 → 12,062` words).
- **3D stage & GLES stability**: `GL_UNPACK_ALIGNMENT` / `GL_PACK_ALIGNMENT` returned `GL_INVALID_ENUM` in vitaGL and broke 3D model/texture uploads → ignored in `source/gles.c` alongside VBO validation and client-state enable/disable filtering.
- **Loading & menu watchdog hangs**: excessive synchronous writes to `ux0:` during texture uploads triggered 8-second stalls → throttled texture logging and added loading ticks in `source/gles.c`.
- **Mid-song stutter & diagnostic overlay**: synchronous touch/GL logging and an active button-guide box overlay impacted frame pacing → gated GL diagnostics behind `PORT_GL_DIAG 0`, removed per-touch `l_info` spam in `source/uikit.c`, disabled the default button guide (`opt_btn_guide = 0`), and capped `ui_runloop_tick()` delay to `2 ms` during active presentation.
- **Multitouch & physical controls**: added 4-finger simultaneous front touch (`MAX_REAL_FINGERS 4`), calibrated 7-button `controls.txt` mapping (4 frets, Star Power, Pause), rear touch quadrant support, and live remapping in the **Select + Start** menu.
- **Audio & video**: wired 113 bundled `.ogg` music/SFX tracks through OpenAL (`openal.c` mixer thread pinned to CPU core 2) and `Splash.mp4` playback via `sceAvPlayer` (`movie.c`).

## ⚠️ Known Issues

- **Loading dips**: brief drops to ~16–22 FPS occur when opening `.bar` character/animation archives and `.ogg` tracks; gameplay otherwise runs around ~40–50 FPS (menus ~56 FPS).
- **Career save (`data.sav`) & PS TV**: `setting_data.sav` is verified on console, while full career progression (`data.sav`) across restarts and standalone PS TV runs remain unverified.
- **Online / DLC features disabled**: `IGPInfoSender` and Store/DLC calls are stubbed/bypassed.

## 🐛 Reporting Bugs & Crashes

If you run into a crash, freeze, or graphical/audio glitch, please open an issue on [GitHub Issues](https://github.com/MetalSyntax/Guitar-Rock-Tour-iOS-vita/issues) with:

1. Your PS Vita / PS TV model, firmware/CFW version (e.g. Enso 3.60 / 3.65), and `kubridge` version.
2. Steps to reproduce the issue (which song, menu, or option triggered it).
3. The latest log file from `ux0:data/guitarrocktour/logs/` (`guitarrocktour_NNN.log`).
4. Any crash dump (`ux0:data/psp2core-*.psp2dmp`, including `GPUCRASH` dumps) if the system generated one.

---

Installation and build instructions: see [README.md](README.md).
