/* fh5_upscale_adapter.inc - Forza Horizon 5 scaling & LOD bias adapter
 * Mirrors upscale_live.inc's live flag interface without PPSA38500 offsets.
 * Uses fh5_rtti_resolver.inc to locate FH5 RTTI targets at runtime.
 */
#pragma once

#include "fh5_profile.h"
#include "fh5_rtti_resolver.inc"

#include <math.h>
#include <stdint.h>
#include <sys/stat.h>

enum fh5_render_mode
{
    FH5_RENDER_KEEP = 0, /* 1080p default (FH5_DEFAULT_RENDER_W/H) */
    FH5_RENDER_1080 = 1, /* 1920x1080 */
    FH5_RENDER_720  = 2  /* 1280x720 */
};

typedef struct fh5_scale_state
{
    uint32_t render_w;
    uint32_t render_h;
    uint32_t output_w;
    uint32_t output_h;
    float    lod_bias;
    int      auto_lodbias;
    int      camera_cut; /* set to 1 on resolution transition to reset LSFG history */
} fh5_scale_state_t;

static inline int fh5_flag_exists(const char *path)
{
    struct stat st;
    return stat(path, &st) == 0;
}

/* Compute texture mip LOD bias: log2(render_w / output_w) - 1.0f
 * Example: 1920 -> 2560 gives ~ -1.4150f
 */
static inline float fh5_compute_lod_bias(uint32_t render_w, uint32_t output_w)
{
    if (render_w == 0u || output_w == 0u)
        return 0.0f;
    return log2f((float)render_w / (float)output_w) - 1.0f;
}

/* Read menu/flag files and populate the desired FH5 scale state. */
static inline void fh5_read_scale_flags(fh5_scale_state_t *out, const fh5_scale_state_t *prev)
{
    uint32_t rw = FH5_DEFAULT_RENDER_W;
    uint32_t rh = FH5_DEFAULT_RENDER_H;
    uint32_t ow = FH5_DEFAULT_OUTPUT_W;
    uint32_t oh = FH5_DEFAULT_OUTPUT_H;

    if (fh5_flag_exists(FH5_FLAG_RENDER_720))
    {
        rw = 1280u;
        rh = 720u;
    }
    else if (fh5_flag_exists(FH5_FLAG_RENDER_1080))
    {
        rw = 1920u;
        rh = 1080u;
    }

    if (fh5_flag_exists(FH5_FLAG_OUTPUT_4K))
    {
        ow = 3840u;
        oh = 2160u;
    }

    int auto_lod = fh5_flag_exists(FH5_FLAG_LODBIAS_AUTO);

    out->render_w     = rw;
    out->render_h     = rh;
    out->output_w     = ow;
    out->output_h     = oh;
    out->auto_lodbias = auto_lod;
    out->lod_bias     = auto_lod ? fh5_compute_lod_bias(rw, ow) : 0.0f;
    out->camera_cut   = prev && (prev->render_w != rw || prev->render_h != rh ||
                                 prev->output_w != ow || prev->output_h != oh);
}

/* Runtime binding entry: uses resolved FH5 RTTI addresses when available. */
static inline void fh5_apply_scale_state(const fh5_scale_state_t *state, const fh5_rtti_table_t *rtti)
{
    if (!state || !rtti || rtti->resolved_count == 0)
        return;

    /* Hook points ready for live FH5 accessor wiring:
     * 1. rtti->frame_dynamic_res_mode / rtti->allow_dynamic_res
     * 2. rtti->upscale_method / rtti->fsr2_mode (render_w x render_h -> output_w x output_h)
     * 3. rtti->mip_lod_bias / rtti->mip_lod_bias_modifier = state->lod_bias
     * 4. Signal LSFG history reset when state->camera_cut != 0
     */
}
