/**
 * @file patch.c
 * @brief Game-specific hooks, memory patches, and custom symbol intercepts.
 */
#include <stdio.h>
#include <string.h>

#include "imports.h"
#include "log.h"
#include "macho.h"
#include "patch.h"

// Game-specific import tables for the port being developed.
// Register any guest binary symbols you wish to intercept or replace here.
const import_entry patch_imports[] = {
    // Example:
    // F(my_custom_function, my_implementation),
};
const int patch_imports_count = sizeof(patch_imports) / sizeof(patch_imports[0]);

void patch_init(void) {
    l_info("Initializing game-specific patches...");

    // ios_prep.py (modo heurístico) incluyó constantes numéricas del literal pool en rebase.bin
    // porque caen dentro del rango VM del Mach-O. Restaurarlas al valor original antes de macho_finalize():
    // - 0x128dc (0x001dffff = 479.999 en punto fijo 20.12) en CGameplayElement::Paint:
    //   al rebasarse a MACHO_SLIDE+0x1dffff quedaba negativo con signo y `cmp posY, r6; bgt` saltaba PaintNote siempre.
    static const struct {
        uint32_t vm;
        uint32_t val;
    } unrebase_consts[] = {
        { 0x128dc, 0x001dffffu }, // CGameplayElement::Paint posY <= 479.999 umbral de PaintNote
        { 0x0dfb4, 0x001ea3c1u }, // constante literal pool en __text
        { 0x1053c, 0x0010f000u }, // CGameplayDrumsManager::UpdateInputs constante punto fijo
        { 0x246f0, 0x000f4240u }, // 1000000 us
        { 0x442f8, 0x000f4240u }, // 1000000 us
        { 0x5db60, 0x001f0001u }, // constante literal pool en CAniMesh
        { 0x8a988, 0x000fffffu }, // máscara 20 bits
    };
    for (size_t i = 0; i < sizeof(unrebase_consts) / sizeof(unrebase_consts[0]); i++) {
        uint32_t cur = macho_read_text(unrebase_consts[i].vm);
        if (cur != unrebase_consts[i].val) {
            l_info("patch: restaurando literal 0x%05x: 0x%08x -> 0x%08x",
                   unrebase_consts[i].vm, cur, unrebase_consts[i].val);
            macho_patch_text(unrebase_consts[i].vm, &unrebase_consts[i].val, sizeof(uint32_t));
        }
    }
}

void patch_frame(void) {
    // Per-frame logic if required by target engine
}
