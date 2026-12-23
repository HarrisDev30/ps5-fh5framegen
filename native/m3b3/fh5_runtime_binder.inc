/* fh5_runtime_binder.inc - Per-frame runtime binder for Forza Horizon 5
 * Connects fh5_rtti_resolver.inc and fh5_upscale_adapter.inc to:
 *   1. HUD-safe RCAS sharpening (post_rcas.inc)
 *   2. One-shot LSFG 3.1 history reset signaling (camera_cut / lsfg_reset)
 */
#pragma once

#include "fh5_profile.h"
#include "fh5_rtti_resolver.inc"
#include "fh5_upscale_adapter.inc"

#include <stddef.h>
#include <stdint.h>
#include <string.h>

typedef struct fh5_runtime_ctx
{
    fh5_rtti_table_t  rtti;
    fh5_scale_state_t scale;
    int               rtti_ready;
    int               lsfg_reset_pending;
    float             rcas_sharpness;
    uint64_t          tick_count;
} fh5_runtime_ctx_t;

/* Derive a HUD-safe RCAS sharpness value matching post_rcas.inc tiers
 * (0.00 OFF, 0.40 LOW, 0.68 MED, 0.92 HIGH) from render/output dimensions.
 */
static inline float fh5_compute_rcas_sharpness(uint32_t render_w, uint32_t output_w)
{
    if (render_w == 0u || output_w == 0u || render_w >= output_w)
        return 0.0f;

    float ratio = (float)output_w / (float)render_w;
    if (ratio >= 2.0f)
        return 0.68f; /* MED for heavy upscaling (e.g., 720p -> 1440p/4K, 1080p -> 4K) */
    if (ratio >= 1.25f)
        return 0.40f; /* LOW for moderate upscaling (e.g., 1080p -> 1440p) */
    return 0.0f;
}

/* Initialize FH5 runtime context and perform read-only RTTI string scan. */
static inline int fh5_runtime_init(fh5_runtime_ctx_t *ctx, uintptr_t game_base, size_t image_size)
{
    if (!ctx)
        return 0;

    memset(ctx, 0, sizeof(*ctx));
    ctx->scale.render_w = FH5_DEFAULT_RENDER_W;
    ctx->scale.render_h = FH5_DEFAULT_RENDER_H;
    ctx->scale.output_w = FH5_DEFAULT_OUTPUT_W;
    ctx->scale.output_h = FH5_DEFAULT_OUTPUT_H;
    ctx->rcas_sharpness = fh5_compute_rcas_sharpness(ctx->scale.render_w, ctx->scale.output_w);

    int found = fh5_rtti_resolve(&ctx->rtti, game_base, image_size);
    ctx->rtti_ready = (found > 0) ? 1 : 0;
    return found;
}

/* Per-frame tick: polls /data/ps5-fg-* flags, updates LOD bias and RCAS sharpness,
 * and latches a one-shot LSFG history reset on render/output resolution changes.
 */
static inline void fh5_tick(fh5_runtime_ctx_t *ctx)
{
    if (!ctx)
        return;

    fh5_scale_state_t prev = ctx->scale;
    fh5_read_scale_flags(&ctx->scale, &prev);
    ctx->rcas_sharpness = fh5_compute_rcas_sharpness(ctx->scale.render_w, ctx->scale.output_w);

    if (ctx->scale.camera_cut)
        ctx->lsfg_reset_pending = 1;

    if (ctx->rtti_ready)
        fh5_apply_scale_state(&ctx->scale, &ctx->rtti);

    ctx->tick_count++;
}

/* Consume and clear the one-shot LSFG history reset flag.
 * Returns 1 if LSFG should reset its motion/frame history this frame, 0 otherwise.
 */
static inline int fh5_consume_lsfg_reset(fh5_runtime_ctx_t *ctx)
{
    if (!ctx || !ctx->lsfg_reset_pending)
        return 0;

    ctx->lsfg_reset_pending = 0;
    return 1;
}
