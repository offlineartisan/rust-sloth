/* SPDX-License-Identifier: ISC */
#ifndef RUST_SLOTH_RATTLE_H
#define RUST_SLOTH_RATTLE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Preconditions (from Rattle `requires`):
 * - All pointers non-NULL and non-aliasing.
 * - w0_len == w1_len == w2_len == inside_len == dx_len.
 */
void rust_sloth_rattle_edge_eval_base(
    float w0_row, float w1_row, float w2_row,
    float dw0_dx, float dw1_dx, float dw2_dx,
    const float *dx_ptr, size_t dx_len,
    float *w0_ptr, size_t w0_len,
    float *w1_ptr, size_t w1_len,
    float *w2_ptr, size_t w2_len,
    uint32_t *inside_ptr, size_t inside_len);

void rust_sloth_rattle_edge_eval_opt(
    float w0_row, float w1_row, float w2_row,
    float dw0_dx, float dw1_dx, float dw2_dx,
    const float *dx_ptr, size_t dx_len,
    float *w0_ptr, size_t w0_len,
    float *w1_ptr, size_t w1_len,
    float *w2_ptr, size_t w2_len,
    uint32_t *inside_ptr, size_t inside_len);

/*
 * Preconditions (from Rattle `requires`):
 * - All pointers non-NULL and non-aliasing.
 * - w2_len == z_len == w1_len.
 */
void rust_sloth_rattle_z_interp_base(
    float v1z, float inv_a, float dz21, float dz31,
    const float *w1_ptr, size_t w1_len,
    const float *w2_ptr, size_t w2_len,
    float *z_ptr, size_t z_len);

void rust_sloth_rattle_z_interp_opt(
    float v1z, float inv_a, float dz21, float dz31,
    const float *w1_ptr, size_t w1_len,
    const float *w2_ptr, size_t w2_len,
    float *z_ptr, size_t z_len);

float rust_sloth_rattle_tri_normal_sq_fma(float nx, float ny, float nz);

#ifdef __cplusplus
}
#endif

#endif /* RUST_SLOTH_RATTLE_H */
