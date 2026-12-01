#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <windows.h>

extern void dot_asm(const float* a, const float* b, int n, float* sdot);

__declspec(noinline) void dot_c(const float* a, const float* b, int n, float* sdot) {
    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += a[i] * b[i];
    }
    *sdot = sum;
}

static uint32_t xorshift32(uint32_t* state) {
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

static double elapsed_ms(LARGE_INTEGER start, LARGE_INTEGER end, LARGE_INTEGER freq) {
    return (double)(end.QuadPart - start.QuadPart) * 1000.0 / (double)freq.QuadPart;
}

int main(void) {
    const int sizes[] = { 1 << 20, 1 << 24, 1 << 28 };
    const int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    const int runs = 20;

    LARGE_INTEGER freq, t0, t1;
    QueryPerformanceFrequency(&freq);

    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];
        printf("========================================\n");
        printf("Vector size n = %d\n", n);
        fflush(stdout);

        float* a = (float*)malloc((size_t)n * sizeof(float));
        float* b = (float*)malloc((size_t)n * sizeof(float));
        if (!a || !b) {
            printf("Memory allocation failed for n = %d\n\n", n);
            free(a);
            free(b);
            continue;
        }

        uint32_t rng = 42u;
        const float inv_24 = 1.0f / 16777216.0f;
        for (int i = 0; i < n; i++) {
            a[i] = (float)(xorshift32(&rng) & 0x00FFFFFFu) * inv_24;
            b[i] = (float)(xorshift32(&rng) & 0x00FFFFFFu) * inv_24;
        }

        float sdot_c = 0.0f;
        float sdot_asm = 0.0f;
        volatile float sink = 0.0f;
        double total_c_ms = 0.0;
        double total_asm_ms = 0.0;

        for (int r = 0; r < runs; r++) {
            QueryPerformanceCounter(&t0);
            dot_c(a, b, n, &sdot_c);
            QueryPerformanceCounter(&t1);
            total_c_ms += elapsed_ms(t0, t1, freq);
            sink = sdot_c;

            QueryPerformanceCounter(&t0);
            dot_asm(a, b, n, &sdot_asm);
            QueryPerformanceCounter(&t1);
            total_asm_ms += elapsed_ms(t0, t1, freq);
            sink = sdot_asm;
        }
        (void)sink;

        float diff = fabsf(sdot_c - sdot_asm);
        float tol = 1e-5f * fabsf(sdot_c) + 1e-6f;

        printf("C sdot:      %.6f | Avg (%d runs): %.4f ms\n", sdot_c, runs, total_c_ms / runs);
        printf("x86-64 sdot: %.6f | Avg (%d runs): %.4f ms\n", sdot_asm, runs, total_asm_ms / runs);
        if (diff <= tol) {
            printf("Check:       x86-64 kernel output is correct\n\n");
        }
        else {
            printf("Check:       MISMATCH (diff = %.9f)\n\n", diff);
        }
        fflush(stdout);

        free(a);
        free(b);
    }

    return 0;
}