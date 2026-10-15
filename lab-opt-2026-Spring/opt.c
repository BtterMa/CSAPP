#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
//#include <pmmintrin.h>   //使用SSE向量指令头需要的文件，编译选项添加：-msse4.1
#include <immintrin.h>  // AVX/AVX2/AVX512指令集头文件(Linux下兼容)

//gcc opt-ans.c -o opt-ans -msse4.1 -mavx2 -mavx512f -O2 
//或
//gcc opt-ans.c -o opt-ans -march=native -O2
// -march=native 全自动、全覆盖、零报错,让 GCC 自动检测电脑的CPU，开启本机支持的所有最高指令集优化。
//测试中，选用合适的优化选项，这里的-O2仅是例子

// 实验矩阵向量维度参数设定
#define M 1024        //选择适合自己机器CPU的数值
#define N 1024        //选择适合自己机器CPU的数值
#define BLOCK_SIZE 64 // Cache分块大小，适配CPU L1缓存
#define NUM_TESTS    500 // 性能测试的迭代次数

// 浮点数据类型，贴合深度学习推理float32
typedef float float32;

/**
 * @brief 原始朴素循环实现 y = Wx + b
 * @param w 权重矩阵 [M][N]
 * @param x 输入向量 [N][1]
 * @param b 偏置向量 [M][1]
 * @param y 输出向量 [M][1]
 */
void  fc_base(float32 x[N],float32 W[M][N],  float32 b[M], float32 y[M])
{
    for (int i = 0; i < M; i++)
    {
        float32 sum = 0.0f;
        for (int j = 0; j < N; j++)
        {
            sum += W[i][j] * x[j];
        }
        y[i] = sum + b[i];
    }
}

/**
 * @brief 2X2循环展开优化实现 y = Wx + b   
 */
void fc_unroll2(float32 x[N], float32 W[M][N], float32 b[M], float32 y[M]) {
    for (int i = 0; i < M; i++) {
        float32 sum = 0.0f;
        int j = 0;
        // 单次迭代处理 2 个元素，拆解为独立语句严格保证累加顺序
        for (; j <= N - 2; j += 2) {
            sum += W[i][j] * x[j];
            sum += W[i][j+1] * x[j+1];
        }
        // 处理余数
        for (; j < N; j++) {
            sum += W[i][j] * x[j];
        }
        y[i] = sum + b[i];
    }
}

/**
 * @brief 4X4循环展开优化实现 y = Wx + b
 */
void fc_unroll4(float32 x[N], float32 W[M][N], float32 b[M], float32 y[M]) {
    for (int i = 0; i < M; i++) {
        float32 sum = 0.0f;
        int j = 0;
        for (; j <= N - 4; j += 4) {
            sum += W[i][j] * x[j];
            sum += W[i][j+1] * x[j+1];
            sum += W[i][j+2] * x[j+2];
            sum += W[i][j+3] * x[j+3];
        }
        for (; j < N; j++) {
            sum += W[i][j] * x[j];
        }
        y[i] = sum + b[i];
    }
}
/**
 * @brief 8X8循环展开优化实现 y = Wx + b
 */
void fc_unroll8(float32 x[N], float32 W[M][N], float32 b[M], float32 y[M]) {
    for (int i = 0; i < M; i++) {
        float32 sum = 0.0f;
        int j = 0;
        for (; j <= N - 8; j += 8) {
            sum += W[i][j] * x[j];
            sum += W[i][j+1] * x[j+1];
            sum += W[i][j+2] * x[j+2];
            sum += W[i][j+3] * x[j+3];
            sum += W[i][j+4] * x[j+4];
            sum += W[i][j+5] * x[j+5];
            sum += W[i][j+6] * x[j+6];
            sum += W[i][j+7] * x[j+7];
        }
        for (; j < N; j++) {
            sum += W[i][j] * x[j];
        }
        y[i] = sum + b[i];
    }
}

/**
 * @brief 面向Cache缓存优化：循环分块（Tiling）实现
 * 核心：拆分大矩阵为小块，提升缓存命中率
 */
void fc_cache_block(float32 x[N], float32 W[M][N], float32 b[M], float32 y[M]) {
    for (int i = 0; i < M; i++) {
        y[i] = 0.0f;
    }
    
    for (int j = 0; j < N; j += BLOCK_SIZE) {
        for (int i = 0; i < M; i += BLOCK_SIZE) {
            // 块内连续访问
            for (int ii = i; ii < i + BLOCK_SIZE && ii < M; ii++) {
                // 承接上一个分块对于同一行的累加结果
                float32 sum = y[ii]; 
                for (int jj = j; jj < j + BLOCK_SIZE && jj < N; jj++) {
                    sum += W[ii][jj] * x[jj];
                }
                y[ii] = sum; 
            }
        }
    }
    //计算完毕后统一加上偏置
    for (int i = 0; i < M; i++) {
        y[i] += b[i];
    }
}
/**
 * @brief 面向向量运算优化：SSE SIMD并行计算
 * 单次指令并行计算4个float32乘加，指令级并行加速
 */
void  fc_sse(float32 x[N],float32 W[M][N],  float32 b[M], float32 y[M])
{
    for (int i = 0; i < M; i++)
    {
        int j = 0;
        // 定义4路向量寄存器，初始化为0
        __m128 sum_vec = _mm_setzero_ps();
        // 主循环：单次迭代并行计算4组乘加
        for (; j <= N - 4; j += 4)
        {
            __m128 w_vec = _mm_load_ps(&W[i][j]);  // 加载4个权重值
            __m128 x_vec = _mm_load_ps(&x[j]);     // 加载4个输入值
            sum_vec = _mm_add_ps(sum_vec, _mm_mul_ps(w_vec, x_vec)); // 向量乘加
        }
        // 累加向量4个通道结果
        float32 __attribute__((aligned(16))) sum_buf[4];
        _mm_store_ps(sum_buf, sum_vec);
        float32 sum = sum_buf[0] + sum_buf[1] + sum_buf[2] + sum_buf[3];

        // 处理剩余余数元素
        for (; j < N; j++)
        {
            sum += W[i][j] * x[j];
        }
        y[i] = sum + b[i];
    }
}

// ======== 256位 AVX 向量优化函数（一次8个float） ========
void fc_avx256(float32 x[N],float32 W[M][N],  float32 b[M], float32 y[M])
{
    int i, j;
    for (i = 0; i < M; i++)
    {
        __m256 sum_vec = _mm256_setzero_ps();
        j = 0;
        // AVX256：单次并行计算8个浮点乘加
        for (; j <= N - 8; j += 8)
        {
            __m256 w = _mm256_load_ps(&W[i][j]);
            __m256 xv = _mm256_load_ps(&x[j]);
            sum_vec = _mm256_add_ps(sum_vec, _mm256_mul_ps(w, xv));
        }
        // 累加256位向量内8个浮点结果
        float32 __attribute__((aligned(32))) tmp[8];
        _mm256_store_ps(tmp, sum_vec);
        float32 sum = tmp[0]+tmp[1]+tmp[2]+tmp[3]+tmp[4]+tmp[5]+tmp[6]+tmp[7];
        // 处理剩余余数
        for (; j < N; j++)
        {
            sum += W[i][j] * x[j];
        }
        y[i] = sum + b[i];
    }
}

// ======== 512位 AVX512 向量优化函数（一次16个float） ========
void fc_avx512(float32 x[N],float32 W[M][N],  float32 b[M], float32 y[M])
{
    int i, j;
    for (i = 0; i < M; i++)
    {
        __m512 sum_vec = _mm512_setzero_ps();
        j = 0;
        // AVX512：单次并行计算16个浮点乘加
        for (; j <= N - 16; j += 16)
        {
            __m512 w = _mm512_load_ps(&W[i][j]);
            __m512 xv = _mm512_load_ps(&x[j]);
            sum_vec = _mm512_add_ps(sum_vec, _mm512_mul_ps(w, xv));
        }
        // 累加512位向量内16个浮点结果
        float32 __attribute__((aligned(64))) tmp[16];
        _mm512_store_ps(tmp, sum_vec);
        float32 sum = 0.0f;
        for(int k=0;k<16;k++) sum += tmp[k];
        // 处理剩余余数
        for (; j < N; j++)
        {
            sum += W[i][j] * x[j];
        }
        y[i] = sum + b[i];
    }
}

// ======== 综合优化函数ver0
void fc_optimal0(float32 x[N],float32 W[M][N],  float32 b[M], float32 y[M])
{
   fc_base( x, W,  b,  y);
}


// ======== 综合优化函数ver1: Cache分块 + 4阶循环展开
void fc_optimal01(float32 x[N], float32 W[M][N], float32 b[M], float32 y[M]) {
    for (int i = 0; i < M; i++) {
        y[i] = 0.0f;
    }

    for (int j = 0; j < N; j += BLOCK_SIZE) {
        for (int i = 0; i < M; i += BLOCK_SIZE) {
            for (int ii = i; ii < i + BLOCK_SIZE && ii < M; ii++) {
                float32 sum = y[ii];
                int jj = j;
                
                for (; jj <= j + BLOCK_SIZE - 4 && jj <= N - 4; jj += 4) {
                    sum += W[ii][jj] * x[jj];
                    sum += W[ii][jj+1] * x[jj+1];
                    sum += W[ii][jj+2] * x[jj+2];
                    sum += W[ii][jj+3] * x[jj+3];
                }
                
                for (; jj < j + BLOCK_SIZE && jj < N; jj++) {
                    sum += W[ii][jj] * x[jj];
                }
                y[ii] = sum;
            }
        }
    }
    
    for (int i = 0; i < M; i++) {
        y[i] += b[i];
    }
}

// ======== 综合优化函数ver2: Cache分块 + 8阶循环展开
void fc_optimal02(float32 x[N], float32 W[M][N], float32 b[M], float32 y[M]) {
    for (int i = 0; i < M; i++) {
        y[i] = 0.0f;
    }

    for (int j = 0; j < N; j += BLOCK_SIZE) {
        for (int i = 0; i < M; i += BLOCK_SIZE) {
            for (int ii = i; ii < i + BLOCK_SIZE && ii < M; ii++) {
                float32 sum = y[ii];
                int jj = j;
   
                for (; jj <= j + BLOCK_SIZE - 8 && jj <= N - 8; jj += 8) {
                    sum += W[ii][jj] * x[jj];
                    sum += W[ii][jj+1] * x[jj+1];
                    sum += W[ii][jj+2] * x[jj+2];
                    sum += W[ii][jj+3] * x[jj+3];
                    sum += W[ii][jj+4] * x[jj+4];
                    sum += W[ii][jj+5] * x[jj+5];
                    sum += W[ii][jj+6] * x[jj+6];
                    sum += W[ii][jj+7] * x[jj+7];
                }
                
                for (; jj < j + BLOCK_SIZE && jj < N; jj++) {
                    sum += W[ii][jj] * x[jj];
                }
                y[ii] = sum;
            }
        }
    }
    
    for (int i = 0; i < M; i++) {
        y[i] += b[i];
    }
}

// 计算误差
float compute_error(const float* y1, const float* y2, int size) {
    float max_err = 0.0f;
    for (int i = 0; i < size; ++i) {
        float err = fabsf(y1[i] - y2[i]);
        if (err > max_err) max_err = err;
    }
    return max_err;
}

//  测试函数
void benchmark(const char* name, void (*func)(const float*, const float*, const float*, float*), 
               const float* x, const float* w, const float* b, float* y, const float* base_y) {
    clock_t start, end;
    func(x, w, b, y); // 预热
    float err = compute_error(base_y, y, M);
    
    start = clock();
    for (int t = 0; t < NUM_TESTS; ++t) {
        func(x, w, b, y);
    }
    end = clock();
    double time_ms = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
	static double base_ms=0;
	if( fc_base == func)
		base_ms = 	time_ms;
    printf("%-15s | Max Error: %10.8f | Time:%6.2fms | SpeedRatio:%.1f\n", 
	             name, err, time_ms,base_ms/time_ms);
}

float32 __attribute__((aligned(64)))  W[M][N], x[N], b[M];
float32 __attribute__((aligned(64))) base_y[M], y[M];
float32 __attribute__((aligned(64))) y_cache[M], y_simd128[M],y_simd256[M],y_simd512[M],y_final[M];

int main()
{
    // 1. 初始化随机数据（固定种子，实验可复现）
    srand(0);

    // 随机初始化权重、输入、偏置
    for (int i = 0; i < M; i++)
    {
        b[i] = (float32)(rand() % 1000) / 1000.0f;
        for (int j = 0; j < N; j++)
        {
            W[i][j] = (float32)(rand() % 1000) / 1000.0f;
        }
    }
    for (int j = 0; j < N; j++)
    {
        x[j] = (float32)(rand() % 1000) / 1000.0f;
    }

	fc_base(x, W, b, base_y);

    printf("Running Full-Connected Layer Optimization Tests...\n");
    printf("------------------------------------------------------------------\n");
    benchmark("1. Baseline", fc_base, x, W, b, y, base_y);
    benchmark("2. Unroll-2", fc_unroll2, x, W, b, y, base_y);
    benchmark("3. Unroll-4", fc_unroll4, x, W, b,y, base_y);
    benchmark("4. Unroll-8", fc_unroll8, x, W, b, y, base_y);
    benchmark("5.Cache-Block", fc_cache_block, x, W, b, y, base_y);
    benchmark("6. SSE-128", fc_sse, x, W, b, y, base_y);
    benchmark("7. AVX-256", fc_avx256, x, W, b, y, base_y);
    benchmark("8. AVX-512", fc_avx512, x, W, b, y, base_y);
    benchmark("9. Optimal01", fc_optimal01, x, W, b, y, base_y);
    benchmark("10. Optimal02", fc_optimal02, x, W, b, y, base_y);

    return 0;
}
