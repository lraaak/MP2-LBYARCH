#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>

extern void dot_asm(const float* a, const float* b, int n, float* sdot);

void dot_c(const float* a, const float* b, int n, float* sdot) {
    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += a[i] * b[i];
    }
    *sdot = sum;
}

double elapsed_ms(LARGE_INTEGER start, LARGE_INTEGER end, LARGE_INTEGER freq) {
    return (double)(end.QuadPart - start.QuadPart) * 1000.0 / (double)freq.QuadPart;
}

int main(void) {
    int sizes[] = { 1 << 20, 1 << 24, 1 << 28 };
    int runs = 20;

    LARGE_INTEGER freq, t0, t1;
    QueryPerformanceFrequency(&freq);

    for (int s = 0; s < 3; s++) {
        int n = sizes[s];
        printf("========================================\n");
        printf("Vector size n = %d\n", n);

        float* a = (float*)malloc((size_t)n * sizeof(float));
        float* b = (float*)malloc((size_t)n * sizeof(float));
        if (!a || !b) {
            printf("Memory allocation failed for n = %d\n\n", n);
            free(a);
            free(b);
            continue;
        }

        srand(67);
        for (int i = 0; i < n; i++) {
            a[i] = (float)rand() / (float)RAND_MAX;
            b[i] = (float)rand() / (float)RAND_MAX;
        }

        float sdot_c = 0.0f;
        float sdot_asm = 0.0f;
        double total_c_ms = 0.0;
        double total_asm_ms = 0.0;

        for (int r = 0; r < runs; r++) {
            QueryPerformanceCounter(&t0);
            dot_c(a, b, n, &sdot_c);
            QueryPerformanceCounter(&t1);
            total_c_ms += elapsed_ms(t0, t1, freq);

            QueryPerformanceCounter(&t0);
            dot_asm(a, b, n, &sdot_asm);
            QueryPerformanceCounter(&t1);
            total_asm_ms += elapsed_ms(t0, t1, freq);
        }

        float diff = fabsf(sdot_c - sdot_asm);
        float tol = 1e-5f * fabsf(sdot_c) + 1e-6f;

        printf("C sdot:      %.6f | Avg (%d runs): %.4f ms\n", sdot_c, runs, total_c_ms / runs);
        printf("x86-64 sdot: %.6f | Avg (%d runs): %.4f ms\n", sdot_asm, runs, total_asm_ms / runs);
        if (diff <= tol) {
            printf("Check:       x86-64 kernel output is correct\n\n");
        } else {
            printf("Check:       MISMATCH (diff = %.9f)\n\n", diff);
        }

        free(a);
        free(b);
    }

    return 0;
}