/* fh5_rtti_resolver.inc - Runtime RTTI symbol resolver stub for Forza Horizon 5
 * Scans the loaded FH5 module for RTTI target names listed in fh5_profile.h
 * instead of patching eboot.bin on disk.
 */
#pragma once

#include "fh5_profile.h"

#include <stddef.h>
#include <stdint.h>
#include <string.h>

typedef struct fh5_rtti_table
{
    uintptr_t game_base;
    size_t    image_size;

    /* Dynamic resolution & upscaling */
    uintptr_t allow_dynamic_res;
    uintptr_t frame_dynamic_res_mode;
    uintptr_t upscale_method;
    uintptr_t fsr2_mode;
    uintptr_t fsr2_sharpness;

    /* Texture LOD bias */
    uintptr_t mip_lod_bias;
    uintptr_t mip_lod_bias_modifier;
    uintptr_t car_shader_lod_bias;

    int resolved_count;
} fh5_rtti_table_t;

/* Simple byte-pattern lookup within a mapped image range.
 * Returns the address of the first exact match, or 0 if not found.
 */
static inline uintptr_t fh5_find_symbol_str(uintptr_t base, size_t size, const char *needle)
{
    if (!base || !needle || size == 0)
        return 0;

    size_t nlen = strlen(needle);
    if (nlen == 0 || nlen > size)
        return 0;

    const uint8_t *p   = (const uint8_t *)base;
    const uint8_t *end = p + (size - nlen);
    for (; p <= end; ++p)
    {
        if (p[0] == (uint8_t)needle[0] && memcmp(p, needle, nlen) == 0)
            return (uintptr_t)p;
    }
    return 0;
}

/* Populate fh5_rtti_table_t with runtime string addresses inside the mapped game image.
 * Returns the number of verified FH5 symbols located.
 */
static inline int fh5_rtti_resolve(fh5_rtti_table_t *tbl, uintptr_t game_base, size_t image_size)
{
    if (!tbl)
        return 0;

    memset(tbl, 0, sizeof(*tbl));
    tbl->game_base  = game_base;
    tbl->image_size = image_size;

    if (!game_base || image_size == 0)
        return 0;

    tbl->allow_dynamic_res      = fh5_find_symbol_str(game_base, image_size, "AllowDynamicResolution");
    tbl->frame_dynamic_res_mode = fh5_find_symbol_str(game_base, image_size, "FrameDynamicResolutionMode");
    tbl->upscale_method         = fh5_find_symbol_str(game_base, image_size, "UpscaleMethod");
    tbl->fsr2_mode              = fh5_find_symbol_str(game_base, image_size, "FSR2Mode");
    tbl->fsr2_sharpness         = fh5_find_symbol_str(game_base, image_size, "FSR2Sharpness");
    tbl->mip_lod_bias           = fh5_find_symbol_str(game_base, image_size, "MipLODBias");
    tbl->mip_lod_bias_modifier  = fh5_find_symbol_str(game_base, image_size, "MipMapLodBiasModifier");
    tbl->car_shader_lod_bias    = fh5_find_symbol_str(game_base, image_size, "CarShaderLODBias");

    int count = 0;
    if (tbl->allow_dynamic_res)      count++;
    if (tbl->frame_dynamic_res_mode) count++;
    if (tbl->upscale_method)         count++;
    if (tbl->fsr2_mode)              count++;
    if (tbl->fsr2_sharpness)         count++;
    if (tbl->mip_lod_bias)           count++;
    if (tbl->mip_lod_bias_modifier)  count++;
    if (tbl->car_shader_lod_bias)    count++;

    tbl->resolved_count = count;
    return count;
}
