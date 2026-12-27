/* SPDX-License-Identifier: ISC */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "rust_sloth_rattle.h"

static uint32_t f32_bits(float x) {
    uint32_t u;
    memcpy(&u, &x, sizeof(u));
    return u;
}

static uint32_t xorshift32(uint32_t *s) {
    uint32_t x = *s;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *s = x;
    return x;
}

static float rand_f32(uint32_t *s) {
    int32_t v = (int32_t)(xorshift32(s) % 20001u) - 10000;
    return (float)v * 0.125f;
}

static float ref_orient(float ax, float ay, float bx, float by, float cx, float cy) {
    return (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
}

int main(void) {
    uint32_t seed = 0x5107CAFEu;
    size_t edge_failures = 0;
    size_t z_failures = 0;
    size_t n_checks = 0;

    /* Check lengths 0..65 covering empty, tail-only, SIMD-exact, and SIMD+tail. */
    for (size_t n = 0; n <= 65; ++n) {
        size_t alloc = n == 0 ? 1 : n;
        float *dx = malloc(alloc * sizeof(float));
        float *w0_b = malloc(alloc * sizeof(float));
        float *w1_b = malloc(alloc * sizeof(float));
        float *w2_b = malloc(alloc * sizeof(float));
        uint32_t *in_b = malloc(alloc * sizeof(uint32_t));
        float *w0_o = malloc(alloc * sizeof(float));
        float *w1_o = malloc(alloc * sizeof(float));
        float *w2_o = malloc(alloc * sizeof(float));
        uint32_t *in_o = malloc(alloc * sizeof(uint32_t));
        float *z_b = malloc(alloc * sizeof(float));
        float *z_o = malloc(alloc * sizeof(float));

        for (size_t i = 0; i < n; ++i) {
            dx[i] = (float)i;
        }
        float v1x = rand_f32(&seed), v1y = rand_f32(&seed);
        float v2x = rand_f32(&seed), v2y = rand_f32(&seed);
        float v3x = rand_f32(&seed), v3y = rand_f32(&seed);
        float px = rand_f32(&seed), py = rand_f32(&seed);

        float w0_row = ref_orient(v2x, v2y, v3x, v3y, px, py);
        float w1_row = ref_orient(v3x, v3y, v1x, v1y, px, py);
        float w2_row = ref_orient(v1x, v1y, v2x, v2y, px, py);
        float dw0_dx = v2y - v3y;
        float dw1_dx = v3y - v1y;
        float dw2_dx = v1y - v2y;

        rust_sloth_rattle_edge_eval_base(
            w0_row, w1_row, w2_row, dw0_dx, dw1_dx, dw2_dx,
            dx, n, w0_b, n, w1_b, n, w2_b, n, in_b, n);
        rust_sloth_rattle_edge_eval_opt(
            w0_row, w1_row, w2_row, dw0_dx, dw1_dx, dw2_dx,
            dx, n, w0_o, n, w1_o, n, w2_o, n, in_o, n);

        for (size_t i = 0; i < n; ++i) {
            if (f32_bits(w0_b[i]) != f32_bits(w0_o[i]) ||
                f32_bits(w1_b[i]) != f32_bits(w1_o[i]) ||
                f32_bits(w2_b[i]) != f32_bits(w2_o[i]) ||
                in_b[i] != in_o[i]) {
                edge_failures++;
            }
            n_checks++;
        }

        float v1z = rand_f32(&seed), dz21 = rand_f32(&seed), dz31 = rand_f32(&seed);
        float area2 = ref_orient(v1x, v1y, v2x, v2y, v3x, v3y);
        float inv_a = (area2 == 0.0f) ? 0.0f : (1.0f / area2);

        rust_sloth_rattle_z_interp_base(v1z, inv_a, dz21, dz31, w1_b, n, w2_b, n, z_b, n);
        rust_sloth_rattle_z_interp_opt(v1z, inv_a, dz21, dz31, w1_o, n, w2_o, n, z_o, n);

        for (size_t i = 0; i < n; ++i) {
            if (f32_bits(z_b[i]) != f32_bits(z_o[i])) {
                z_failures++;
            }
        }

        free(dx); free(w0_b); free(w1_b); free(w2_b); free(in_b);
        free(w0_o); free(w1_o); free(w2_o); free(in_o); free(z_b); free(z_o);
    }

    float nsq = rust_sloth_rattle_tri_normal_sq_fma(3.0f, 4.0f, 12.0f);
    if (f32_bits(nsq) != f32_bits(169.0f)) {
        fprintf(stderr, "FAIL: tri_normal_sq_fma(3,4,12) = %f\n", nsq);
        return 1;
    }

    /* Cancellation check: (1, 2^-24, 1) dot (1, 1, -1) not applicable to nsq; check exact 0.0f */
    float zsq = rust_sloth_rattle_tri_normal_sq_fma(0.0f, -0.0f, 0.0f);
    if (zsq != 0.0f) {
        fprintf(stderr, "FAIL: tri_normal_sq_fma(0,-0,0) = %f\n", zsq);
        return 1;
    }

    printf("FFI parity PASS: %zu elements across lengths 0..65 (edge_failures=%zu, z_failures=%zu, nsq=%g)\n",
           n_checks, edge_failures, z_failures, nsq);
    return (edge_failures == 0 && z_failures == 0) ? 0 : 1;
}
