# Guitar Rock Tour — Progreso del port (iOS → PS Vita)

## 2026-11-24 — Inicialización y runtime (todo offline; falta solo probar en consola)

### Hecho
- `psvita-toolkit init --ipa "IPA/Guitar Rock Tour_v.1.3.7.ipa" --name "Guitar Rock Tour" --titleid PSVGRT001 --slug guitarrocktour --vita-ip 192.168.3.15` (commit del scaffold).
- Binario `GuitarRockTour`: armv6, **ARM** (no Thumb), non-PIC, 3805 symbols, cryptid 0. MinimumOSVersion 2.2.1.
- Motor: Gameloft in-house C++ ("GuitarLegend_iPhone" project: `CGameState_*`, `CGameplayDrumsManager`, `CSfxPlayer`, LZMA packs `*.bar`, PowerVR SDK PVRTC decompressor). ObjC: `Framework` (app delegate), `ScreenView` (GL view), IGP catalog + Buy* (DLC) classes.
- Arranque: No MainWindow nib: `UIApplicationMain` with delegate class `Framework`, which builds its own window and `ScreenView`.
- Runtime iOS común sincronizado desde la maestra `Asphalt-Audi-RS3-iOS-vita` (`tools/sync_runtime.sh`); el boilerplate que copia el toolkit no se usa.
- `tools/ios_prep.py` → `rebase.bin` **12069** palabras, `binds.bin` **690** slots / 278 símbolos. Modo: clásico sin relocs (heurístico + estructural). Cobertura de `__text`: 95.0%; 709 candidatos rechazados (`DUDA` en `report.txt`).
- Cobertura de imports: todos resuelven (implementación, clase vacía autogenerada, NSString sintetizada o stub `unimpl` que lo registra).
- Maestra: se agregó `wcsstr` a `darwin.c` (lo importa este juego).
- Audio: Ships 113 `.ogg` (music/tracks decoded by the game) and plays through OpenAL (`alGenSources`).
- Video: `Splash.mp4` via `MPMoviePlayerController` → `movie.c` (sceAvPlayer, skippable).
- Controles: Touch only (fret buttons and strum): map Vita buttons to the fret positions in `controls.txt`.
- Rotación del drawable: 1 (Info.plist has no orientation; landscape game that calls `setStatusBarOrientation:` — verify on console)
- Build OK: `psvita-toolkit build --preset debug` → `build/guitarrocktour.vpk`.
- Datos: `tools/stage_data.sh` → `ux0_data/guitarrocktour/`.

### Para probar en consola (Vita 192.168.3.15, VitaShell FTP 1337)
1. Instalar `build/guitarrocktour.vpk`.
2. `python3 -I tools/deploy_data.py` (sube `ux0_data/guitarrocktour/` → `ux0:data/guitarrocktour/`).
3. Requisitos: `kubridge.skprx` en `ur0:tai/config.txt` y `libshacccg.suprx`.
4. Si se cierra o queda en negro: `python3 -I tools/deploy_data.py --logs` y leer `logs/guitarrocktour_NNN.log` (+ `.psp2dmp`).
5. Rotación/filtro/pantalla: menú SELECT+START. Botones: `ux0:data/guitarrocktour/controls.txt` por FTP.

### Riesgos conocidos
- Rhythm game: audio/video sync and touch latency matter; measure FPS on console.
- Fret button coordinates in `controls.txt` must be calibrated from a screenshot.
