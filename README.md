# x86-to-C interface programming project - Dot Product (C and x86-64)

Single-precision floating-point dot product kernel written in C and x86-64 assembly (NASM) using scalar SIMD registers (`xmm0`, `xmm1`) and scalar SIMD floating-point instructions (`movss`, `mulss`, `addss`).

## Authors:

Atienza, Lorenzo A.

Divinagracia, Karl Matthew T.

## Comparative Execution Time

Each kernel was timed over 20 runs for vector sizes `n = 2^20`, `2^24`, and `2^28` (`2^28` was used instead of `2^30` due to system memory limits).

### Debug Mode (x64)

| Vector Size (n) | C Average (ms) | x86-64 Average (ms) |
| --- | --- | --- |
| 1,048,576 (2^20) | 5.4317 | 1.3559 |
| 16,777,216 (2^24) | 63.9517 | 15.4677 |
| 268,435,456 (2^28) | 1414.6873 | 367.7191 |

### Release Mode (x64)

| Vector Size (n) | C Average (ms) | x86-64 Average (ms) |
| --- | --- | --- |
| 1,048,576 (2^20) | 1.3682 | 1.4136 |
| 16,777,216 (2^24) | 21.6847 | 21.2373 |
| 268,435,456 (2^28) | 353.9952 | 359.3742 |

## Performance Analysis

In Debug mode, the x86-64 assembly kernel is roughly 3.8x to 4.1x faster than the C kernel across all three vector sizes. Without compiler optimizations (`/Od`), the C version stores and reloads local variables like `sum` and `i` from stack memory on every iteration, whereas the assembly kernel keeps the running sum in `xmm0` and the loop counter in `rax`.

In Release mode (`/O2`), both kernels perform nearly identically (within ~1.5-3.5% of each other). Once the C compiler optimizes the loop into registers, both implementations execute the same scalar single-precision operations in sequence and hit the same bottleneck: the loop-carried dependency on `addss` and memory bandwidth when streaming the two vectors. Across both modes, runtime scales linearly with `n` (with some extra overhead at `2^28` in Debug mode as the vectors exceed cache and hit main memory).

## Program Output and Correctness Check

Both the C and x86-64 kernels produce identical `sdot` values for all tested vector sizes, passing the correctness check (`x86-64 kernel output is correct`):

### Debug Output
![Debug Program Output](debug_tests.png)

### Release Output
![Release Program Output](release_tests.png)

## Video Walkthrough

- [Source Code, Compilation, and Execution Video](https://youtu.be/6-bjyFVvknc)
