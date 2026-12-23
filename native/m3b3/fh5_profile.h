/* fh5_profile.h - Forza Horizon 5 integration profile for ps5-vicefx
 * Keeps fh5eboot/eboot.bin.orig untouched; documents verified FH5 RTTI targets
 * and clean defaults for 1080p -> 1440p scaling + LSFG 3.1 (Lossless.dll 3.2.2.0).
 */
#pragma once

#include <stdint.h>

#define FH5_TARGET_NAME "Forza Horizon 5"
#define FH5_DEFAULT_RENDER_W 1920u
#define FH5_DEFAULT_RENDER_H 1080u
#define FH5_DEFAULT_OUTPUT_W 2560u
#define FH5_DEFAULT_OUTPUT_H 1440u

/* Verified FH5 RTTI / engine symbols from fh5eboot/eboot.bin (PS5 SELF, read-only scan):
 *   - Dynamic resolution: AllowDynamicResolution, AllowDynamicResolutionInCinematics,
 *                         DynamicResolutionMode, FrameDynamicResolutionMode
 *   - Built-in upscalers: UpscaleMethod, AllowUpscaling, FSR2, FSR2AA, FSR2Mode,
 *                         FSR2Sharpness, FidelityFXFSR, FidelityFXFSROptions, MFSR, EnablePSMFSR
 *   - Post / sharpen:     ImageProcessor::UpscaleFidelityFXFSR,
 *                         ImageProcessor::UpscaleFidelityFXCAS,
 *                         ImageProcessor_UpscaleFidelityRCAS,
 *                         ImageProcessor_GenerateVelocity_DynamicRes
 *   - LOD bias:           MipLODBias, MipMapLodBiasModifier, CarShaderLODBias
 */

/* LSFG 3.1 baseline: verified against D:\Projects\Mvgf\Lossless.dll (3.2.2.0)
 * Native FP32 SPIR-V resource IDs start at 352; FP16 variants at 303..351.
 */
#define FH5_LSFG_DLL_VERSION "3.2.2.0"
#define FH5_LSFG_SPIRV_FP32_BASE 352u
#define FH5_LSFG_SPIRV_FP16_BASE 303u

/* Scaling presets (matching upscale_live.inc switch conventions) */
#define FH5_FLAG_RENDER_1080 "/data/ps5-fg-render-1080"
#define FH5_FLAG_RENDER_720  "/data/ps5-fg-render-720"
#define FH5_FLAG_OUTPUT_4K   "/data/ps5-fg-output-4k"
#define FH5_FLAG_LODBIAS_AUTO "/data/ps5-fg-lodbias-auto"
