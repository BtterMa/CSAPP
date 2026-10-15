//gcc opt-mat-ans.c -o opt-mat -march=native -O3 -g
//-march=native 全自动、全覆盖、零报错,让 GCC 自动检测电脑的CPU，开启本机支持的所有最高指令集优化。
//测试中，选用合适的优化选项，这里的-O3仅是例子

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <immintrin.h> // 包含 SSE, AVX, AVX-512 指令集头文件


#define IN_FEATURES  1024
#define OUT_FEATURES 1024
#define NUM_TESTS    500 // 性能测试的迭代次数


// 1. 原始计算函数 (Baseline)
// int in_f: 表示输入向量 X 的特征维度（或称为长度），
// int out_f: 表示输出向量Y 的特征维度，也等于权重矩阵W的行数，对应公式中的M 。
// 通过传递这两个参数，函数内部的循环边界就不再硬编码为 IN_FEATURES 和 OUT_FEATURES，
// 而是使用传入的 in_f 和 out_f。 这种通用性设计在构建神经网络库时至关重要。

void fc_base(const float* x, const float* w, const float* b, float* y, int in_f, int out_f) {
    for (int i = 0; i < out_f; ++i) {
        float sum = 0.0f;
        for (int j = 0; j < in_f; ++j) {
            sum += x[j] * w[i * in_f + j];
        }
        y[i] = sum + b[i];
    }
}

// 2. 2X2循环展开优化版本  ??
void fc_unroll2(const float* x, const float* w, const float* b, float* y, int in_f, int out_f) {
   fc_base( x, w,  b,  y, in_f, out_f);
}

// 3. 4X4循环展开优化版本  ??
void fc_unroll4(const float* x, const float* w, const float* b, float* y, int in_f, int out_f) {
   fc_base( x, w,  b,  y, in_f, out_f);

}

// 4. 8X8循环展开优化版本 ??
void fc_unroll8(const float* x, const float* w, const float* b, float* y, int in_f, int out_f) {
   fc_base( x, w,  b,  y, in_f, out_f);

}

// 5. SSE SIMD128 优化版本 (4个float并行 + 对齐Load + FMA)
void fc_sse(const float* x, const float* w, const float* b, float* y, int in_f, int out_f) {
    for (int i = 0; i < out_f; ++i) {
        __m128 vsum = _mm_setzero_ps();
        int j = 0;
        for (; j + 3 < in_f; j += 4) {
            __m128 vx = _mm_load_ps(&x[j]);
            __m128 vw = _mm_load_ps(&w[i * in_f + j]);
            vsum = _mm_fmadd_ps(vx, vw, vsum); // 使用 FMA
        }
        float sum = vsum[0] + vsum[1] + vsum[2] + vsum[3];
        for (; j < in_f; ++j) sum += x[j] * w[i * in_f + j];
        y[i] = sum + b[i];
    }
}

// 6. AVX SIMD256 优化版本 (8个float并行 + 对齐Load + FMA)
void fc_avx256(const float* x, const float* w, const float* b, float* y, int in_f, int out_f) {
    for (int i = 0; i < out_f; ++i) {
        __m256 vsum = _mm256_setzero_ps();
        int j = 0;
        for (; j + 7 < in_f; j += 8) {
            __m256 vx = _mm256_load_ps(&x[j]);
            __m256 vw = _mm256_load_ps(&w[i * in_f + j]);
            vsum = _mm256_fmadd_ps(vx, vw, vsum); // 使用 FMA
        }
        float sum = vsum[0] + vsum[1] + vsum[2] + vsum[3] + vsum[4] + vsum[5] + vsum[6] + vsum[7];
        for (; j < in_f; ++j) sum += x[j] * w[i * in_f + j];
        y[i] = sum + b[i];
    }
}

// 7. AVX-512 SIMD512 优化版本 (16个float并行 + 对齐Load + FMA)
void fc_avx256512(const float* x, const float* w, const float* b, float* y, int in_f, int out_f) {
    for (int i = 0; i < out_f; ++i) {
        __m512 vsum = _mm512_setzero_ps();
        int j = 0;
        for (; j + 15 < in_f; j += 16) {
            __m512 vx = _mm512_load_ps(&x[j]);
            __m512 vw = _mm512_load_ps(&w[i * in_f + j]);
            vsum = _mm512_fmadd_ps(vx, vw, vsum); // 使用 FMA
        }
        float sum = _mm512_reduce_add_ps(vsum);
        for (; j < in_f; ++j) sum += x[j] * w[i * in_f + j];
        y[i] = sum + b[i];
    }
}

// 8. 最优版本???
void fc_optimal01(const float* x, const float* w, const float* b, float* y, int in_f, int out_f) {
   fc_base( x, w,  b,  y, in_f, out_f);

}
// 8. 最优版本-02???
void fc_optimal02(const float* x, const float* w, const float* b, float* y, int in_f, int out_f) {
   fc_base( x, w,  b,  y, in_f, out_f);

}
// 9. 计算误差
float compute_error(const float* y1, const float* y2, int size) {
    float max_err = 0.0f;
    for (int i = 0; i < size; ++i) {
        float err = fabsf(y1[i] - y2[i]);
        if (err > max_err) max_err = err;
    }
    return max_err;
}

// 10. 测试函数
void benchmark(const char* name, void (*func)(const float*, const float*, const float*, float*, int, int), 
               const float* x, const float* w, const float* b, float* y, int in_f, int out_f, const float* base_y) {
    clock_t start, end;
    func(x, w, b, y, in_f, out_f); // 预热
    float err = compute_error(base_y, y, out_f);
    
    start = clock();
    for (int t = 0; t < NUM_TESTS; ++t) {
        func(x, w, b, y, in_f, out_f);
    }
    end = clock();
    double time_ms = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
	static double base_ms=0;
	if( fc_base == func)
		base_ms = 	time_ms;
    printf("%-15s | Max Error: %10.8f | Time:%6.2fms | SpeedRatio:%.1f\n", 
	             name, err, time_ms,base_ms/time_ms);
}

int main() {
    float *x = NULL, *w = NULL, *b = NULL, *y = NULL, *base_y = NULL;

    // 使用 posix_memalign 分配 64 字节对齐的内存
    if (posix_memalign((void**)&x, 64, IN_FEATURES * sizeof(float)) != 0) return -1;
    if (posix_memalign((void**)&w, 64, OUT_FEATURES * IN_FEATURES * sizeof(float)) != 0) return -1;
    if (posix_memalign((void**)&b, 64, OUT_FEATURES * sizeof(float)) != 0) return -1;
    if (posix_memalign((void**)&y, 64, OUT_FEATURES * sizeof(float)) != 0) return -1;
    if (posix_memalign((void**)&base_y, 64, OUT_FEATURES * sizeof(float)) != 0) return -1;

    srand(time(NULL));
    for (int i = 0; i < IN_FEATURES; ++i) x[i] = (float)rand() / RAND_MAX;
    for (int i = 0; i < OUT_FEATURES * IN_FEATURES; ++i) w[i] = (float)rand() / RAND_MAX;
    for (int i = 0; i < OUT_FEATURES; ++i) b[i] = (float)rand() / RAND_MAX;

    fc_base(x, w, b, base_y, IN_FEATURES, OUT_FEATURES);

    printf("Running Full-Connected Layer Optimization Tests ...\n");
    printf("------------------------------------------------------------------\n");
    benchmark("1. Baseline", fc_base, x, w, b, y, IN_FEATURES, OUT_FEATURES, base_y);
    benchmark("2. Unroll-2", fc_unroll2, x, w, b, y, IN_FEATURES, OUT_FEATURES, base_y);
    benchmark("3. Unroll-4", fc_unroll4, x, w, b, y, IN_FEATURES, OUT_FEATURES, base_y);
    benchmark("4. Unroll-8", fc_unroll8, x, w, b, y, IN_FEATURES, OUT_FEATURES, base_y);
    benchmark("5. SSE-128", fc_sse, x, w, b, y, IN_FEATURES, OUT_FEATURES, base_y);
    benchmark("6. AVX-256", fc_avx256, x, w, b, y, IN_FEATURES, OUT_FEATURES, base_y);
    benchmark("7. AVX-512", fc_avx256512, x, w, b, y, IN_FEATURES, OUT_FEATURES, base_y);
    benchmark("8. Optimal01", fc_optimal01, x, w, b, y, IN_FEATURES, OUT_FEATURES, base_y);
    benchmark("8. Optimal02", fc_optimal02, x, w, b, y, IN_FEATURES, OUT_FEATURES, base_y);

    // 使用 free 释放 posix_memalign 分配的内存
    free(x); 
    free(w); 
    free(b); 
    free(y); 
    free(base_y);
    return 0;
}