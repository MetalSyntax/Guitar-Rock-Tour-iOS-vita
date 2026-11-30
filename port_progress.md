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

## 2026-11-29 — Modelos 3D, menú de extras, controles y diagnóstico de notas

### Hecho
- **Modelos 3D y estabilidad GL (`source/gles.c`)**: ignorados `GL_UNPACK_ALIGNMENT` / `GL_PACK_ALIGNMENT` (`0x0CF5`/`0x0D05`) que devolvían `GL_INVALID_ENUM` en vitaGL y rompían la carga de texturas/modelos 3D; agregadas validaciones de VBO en `g_glBufferData`/`g_glBufferSubData`/`g_glMapBuffer`/`g_glGetBufferParameteriv` y filtro para `glEnable`/`glDisable` con enums de client state.
- **Menú de extras `SELECT + START` (`source/options.h`, `source/options.c`, `source/input.h`, `source/input.c`, `source/uikit.c`, `source/gles.c`)**: añadidos **FPS / V-Sync**, **CPU / GPU clock** (`444/222 MHz` vs `333/166 MHz`), **Button guide** en pantalla (`draw_button_guide()`), `vglUseTripleBuffering(GL_TRUE)` y soporte para **4 dedos simultáneos** (`MAX_REAL_FINGERS 4`, `MAX_TOUCH 14`).
- **Controles (`ux0_data/guitarrocktour/controls.txt`)**: configurados y subidos por FTP los 7 botones (4 frets, pausa y star power).
- **Watchdog en carga y menú (`guitarrocktour_010.log`, `guitarrocktour_012.log`)**: corregidos los bloqueos de 8 s causados por exceso de escrituras síncronas a `ux0:` (`tex_logs = 400`, `ui_loading_tick()` en `g_glTexImage2D`/`g_glCompressedTexImage2D`/`trace_draw`, eliminado el disparo en frame 450).
- **Diagnóstico de notas invisibles (`guitarrocktour_011.log`..`015.log`)**: en el log `015` el disparo automático de `TRACE` no saltó porque estaba condicionado a `lit_state > 0` (que solo se activa con `GL_LIGHTING`, pero este juego dibuja con `L0`). Se cambió la condición a `presents > 1000 && frame_draws >= 38` y se enrutaron `glTexParameterf`/`glTexParameterx` por `e_glTexParameteri` para capturar los filtros reales en `tex_info[]`.

### Pendiente
- Compilar (`cmake --build build -j4`), probar en consola y confirmar que las notas normales ya aparecen.

## 2026-11-30 — Corrección definitiva de las notas invisibles (`PaintNote`)

### Diagnóstico (`guitarrocktour_016.log` y `guitarrocktour_017.log`)
- En `016.log` (frames `1252` y `1359`) `CGameplayElement::PaintTrail` sí dibujó las estelas (`tex 1218` y `tex 1199` hasta `y=431`), y en `017.log` (frames `1181`, `1279`, `1399`) se dibujaron escenario 3D, mástil, líneas, receptores, medidores y llamas de acierto, pero **cero** llamadas `glDrawArrays` de `CGameplayElement::PaintNote`.
- Al cruzar `CGameplayElement::Paint` (`0x1281c`) contra `ux0_data/guitarrocktour/rebase.bin`, se detectó que `tools/ios_prep.py` (modo heurístico sin relocs) incluyó por error la constante de punto fijo `0x128dc: 0x001dffff` (`479.999` en formato 20.12, límite vertical `posY <= 0x1dffff` para llamar a `PaintNote`) dentro de `rebase.bin`.
- En tiempo de ejecución, `macho_load` sumaba `MACHO_SLIDE` (`0x98000000`) a `0x001dffff`, convirtiéndolo en `0x981dffff` (negativo con signo). Como `CGameplayElement::Paint` compara `cmp r3, r6; bgt 0x128c4` (comparación con signo), `posY > 0x981dffff` siempre era verdadero y saltaba `PaintNote` el 100 % de las veces.
- Se identificaron además otras 6 constantes numéricas/máscaras del literal pool en `__text` incluidas por error en `rebase.bin` (`0x0dfb4`, `0x1053c`, `0x246f0`, `0x442f8`, `0x5db60`, `0x8a988`).

### Corrección aplicada
- **`source/patch.c` (`patch_init`)**: restaura en `__TEXT` mediante `macho_patch_text` las 7 constantes literales a su valor original antes de `macho_finalize()` (incluyendo `0x128dc -> 0x001dffff`), de modo que funciona inmediatamente al instalar el nuevo VPK sin depender de resubir datos.
- **`ux0_data/guitarrocktour/rebase.bin`**: eliminadas las 7 entradas falsas (`12069 -> 12062` palabras).

## 2026-11-30 — Retiro de cuadros de diagnóstico y optimización de rendimiento

### Hecho
- **Cuadros de diagnóstico eliminados (`source/options.c`, `source/gles.c`)**: desactivada la llamada a `draw_button_guide()` en `gles_present()` y cambiado el valor por defecto `opt_btn_guide = 0` para que no se dibujen los recuadros de colores sobre la pantalla ni con configuraciones previas en `options.txt`.
- **Eliminación de I/O síncrono en gameplay (`source/gles.c`, `source/uikit.c`)**:
  - En `gles.c`, bloqueados bajo `#if PORT_GL_DIAG` (`0` en `port_config.h`) los registros y `glGetError()` dentro de `g_glTexImage2D`, `g_glTexSubImage2D`, `g_glCompressedTexImage2D` y el disparo automático de trazas (`notes_traced` / `ingame_trace_left` / `trace_frame`) dentro de `gles_present()`, evitando cientos de escrituras síncronas a `ux0:` y consultas GL mid-song.
  - En `uikit.c`, eliminado el log síncrono `l_info("toque dedo ...")` dentro de `ui_touch_event()`.
- **Estabilidad de V-Sync y eliminación de micro-pausas (`source/uikit.c`)**: en `ui_runloop_tick()`, limitada la espera de `sceKernelDelayThread` a un máximo de `2 ms` (`0.002` s) cuando hubo un `present` reciente (`< 1 s`), evitando que `ns_run_timers` duerma un intervalo extra (~16 ms) cuando un frame roza el límite de V-Blank y estabilizando la cadencia de frames.

### Pendiente
- Compilar (`cmake --build build -j4`), reinstalar VPK y validar fluidez en consola.

## 2026-11-30 — Corrección de `GPUCRASH` (SGX543)

### Diagnóstico (`guitarrocktour_020.log` y `guitarrocktour-psp2core-1796058083-GPUCRASH.psp2dmp`)
- Tras desactivar `PORT_GL_DIAG` y limitar `wait` en `ui_runloop_tick()`, el hilo principal pasó a enviar frames más rápido que VSync (`swap` subió de `0.1 ms` en `019.log` a `5.6–7.2 ms` en `020.log`), saturando la cola de `sceGxmDisplayQueueAddEntry` con **3 frames simultáneos en vuelo** por `vglUseTripleBuffering(GL_TRUE)` (`displayQueueMaxPendingCount = 2`, pool circular dividido en 3 bloques de `10.67 MB` en lugar de 2 de `16 MB`, y 6 MB de CDRAM en superficies de display).
- La saturación de la cola + el giro cada `2 ms` del bucle principal provocaron el fallo de GPU (`appmgr_aborthandler.c(793) render gpu crash`, registros `0x412c=0x20000000`, `0x4130=0x00004000`, `0x4150=0x50505050`).

### Corrección aplicada
- **`CMakeLists.txt`**: añadido `SINGLE_THREADED_GC=1` a `VITAGL_MAKE_FLAGS_STR` para sincronizar el recolector de basura de `vitaGL` con el hilo principal y eliminar la data race de `gc_thread` sobre `frame_purge_list`/`frame_purge_idx`/`frame_elem_purge_idx` en transiciones de canción/escena (`021.log` + `guitarrocktour-psp2core-1796060185-GPUCRASH.psp2dmp`).
- **`vendor/vitaGL/source/utils/gpu_utils.h`**: en `gpu_free_texture()`, restablecido `tex->gxm_tex = texture_slots[0].gxm_tex` tras liberar los datos para evitar punteros colgantes en texturas `TEX_UNUSED`.
- **`vendor/vitaGL/source/ffp.c`**: en `_glDrawArrays_FixedFunctionIMPL`, `_glMultiDrawArrays_FixedFunctionIMPL`, `_glDrawElements_FixedFunctionIMPL` y `glEnd()`, añadida la guarda `if (tex->status != TEX_VALID) tex = &texture_slots[0];` antes de `sceGxmSetFragmentTexture()`.
- **`source/gles.c`**: mantenido `vglUseTripleBuffering(GL_FALSE)`, añadidas guardas `count <= 0` / `(!idx && !bound_element_buffer)` en `g_glDrawArrays`/`g_glDrawElements`, `w <= 0 || h <= 0` en `g_glTexImage2D`/`g_glCompressedTexImage2D` (necesarias bajo `NO_DEBUG=1`), y corregido el orden de `glActiveTexture(GL_TEXTURE0)` antes de consultar `GL_TEXTURE_2D` en `gles_present()`.
- **`source/uikit.c`**: eliminado el límite artificial `wait > 0.002` en `ui_runloop_tick()`.

### Pendiente
- Compilar (`cmake --build build -j4`), reinstalar VPK y probar en consola.
