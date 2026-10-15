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
#define NUM_TESTS    5000 // 性能测试的迭代次数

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
void fc_unroll2(float32 x[N], float32 W[M][N], float32 b[M], float32 y[M])
{
    for(int i=0;i<M;i++)
    {
        float sum0 = 0.0f;
        float sum1 = 0.0f;

        int j;

        for(j=0;j<=N-2;j+=2)
        {
            sum0 += W[i][j]   * x[j];
            sum1 += W[i][j+1] * x[j+1];
        }

        float sum = sum0 + sum1;

        for(;j<N;j++)
            sum += W[i][j]*x[j];

        y[i] = sum + b[i];
    }
}

/**
 * @brief 4X4循环展开优化实现 y = Wx + b
 */
void fc_unroll4(float32 x[N], float32 W[M][N], float32 b[M], float32 y[M])
{
    for(int i=0;i<M;i++)
    {
        float s0=0,s1=0,s2=0,s3=0;

        int j;

        for(j=0;j<=N-4;j+=4)
        {
            s0 += W[i][j]   * x[j];
            s1 += W[i][j+1] * x[j+1];
            s2 += W[i][j+2] * x[j+2];
            s3 += W[i][j+3] * x[j+3];
        }

        float sum = s0+s1+s2+s3;

        for(;j<N;j++)
            sum += W[i][j]*x[j];

        y[i] = sum + b[i];
    }
}
/**
 * @brief 8X8循环展开优化实现 y = Wx + b
 */
void fc_unroll8(float32 x[N], float32 W[M][N], float32 b[M], float32 y[M])
{
    for(int i=0;i<M;i++)
    {
        float s0=0,s1=0,s2=0,s3=0;
        float s4=0,s5=0,s6=0,s7=0;

        int j;

        for(j=0;j<=N-8;j+=8)
        {
            s0 += W[i][j]   * x[j];
            s1 += W[i][j+1] * x[j+1];
            s2 += W[i][j+2] * x[j+2];
            s3 += W[i][j+3] * x[j+3];
            s4 += W[i][j+4] * x[j+4];
            s5 += W[i][j+5] * x[j+5];
            s6 += W[i][j+6] * x[j+6];
            s7 += W[i][j+7] * x[j+7];
        }

        float sum =
            s0+s1+s2+s3+s4+s5+s6+s7;

        for(;j<N;j++)
            sum += W[i][j]*x[j];

        y[i] = sum + b[i];
    }
}

/**
 * @brief 面向Cache缓存优化：循环分块（Tiling）实现
 * 核心：拆分大矩阵为小块，提升缓存命中率
 */
void fc_cache_block(float32 x[N], float32 W[M][N], float32 b[M], float32 y[M])
{
    for(int i=0;i<M;i++)
        y[i]=b[i];

    for(int jj=0;jj<N;jj+=BLOCK_SIZE)
    {
        int end = jj + BLOCK_SIZE;

        if(end>N)
            end=N;

        for(int i=0;i<M;i++)
        {
            float sum=y[i];

            for(int j=jj;j<end;j++)
            {
                sum += W[i][j]*x[j];
            }

            y[i]=sum;
        }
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
void fc_avx256(float32 x[N], float32 W[M][N],
               float32 b[M], float32 y[M])
{
    for(int i=0;i<M;i++)
    {
        __m256 sum_vec = _mm256_setzero_ps();

        int j;

        for(j=0;j<=N-8;j+=8)
        {
            __m256 w = _mm256_load_ps(&W[i][j]);
            __m256 xv = _mm256_load_ps(&x[j]);

            sum_vec =
                _mm256_add_ps(
                    sum_vec,
                    _mm256_mul_ps(w,xv));
        }

        float tmp[8] __attribute__((aligned(32)));

        _mm256_store_ps(tmp,sum_vec);

        float sum =
            tmp[0]+tmp[1]+tmp[2]+tmp[3]+
            tmp[4]+tmp[5]+tmp[6]+tmp[7];

        for(;j<N;j++)
            sum += W[i][j]*x[j];

        y[i] = sum+b[i];
    }
}

// ======== 512位 AVX512 向量优化函数（一次16个float） ========
void fc_avx512(float32 x[N], float32 W[M][N],
               float32 b[M], float32 y[M])
{
    for(int i=0;i<M;i++)
    {
        __m512 sum_vec = _mm512_setzero_ps();

        int j;

        for(j=0;j<=N-16;j+=16)
        {
            __m512 w =
                _mm512_load_ps(&W[i][j]);

            __m512 xv =
                _mm512_load_ps(&x[j]);

            sum_vec =
                _mm512_add_ps(
                    sum_vec,
                    _mm512_mul_ps(w,xv));
        }

        float sum =
            _mm512_reduce_add_ps(sum_vec);

        for(;j<N;j++)
            sum += W[i][j]*x[j];

        y[i] = sum+b[i];
    }
}

// ======== 综合优化函数ver0  ？？？
void fc_optimal0(float32 x[N], float32 W[M][N],
                 float32 b[M], float32 y[M])
{
    for(int i=0;i<M;i++)
        y[i]=b[i];

    for(int jj=0;jj<N;jj+=BLOCK_SIZE)
    {
        int end=jj+BLOCK_SIZE;

        if(end>N)
            end=N;

        for(int i=0;i<M;i++)
        {
            float sum=y[i];

            for(int j=jj;j<end;j++)
            {
                sum += W[i][j]*x[j];
            }

            y[i]=sum;
        }
    }
}


// ======== 综合优化函数ver1  ？？？
void fc_optimal01(float32 x[N], float32 W[M][N],
                  float32 b[M], float32 y[M])
{
    for(int i=0;i<M;i++)
    {
        __m256 acc0 = _mm256_setzero_ps();
        __m256 acc1 = _mm256_setzero_ps();

        int j;

        for(j=0;j<=N-16;j+=16)
        {
            acc0 = _mm256_fmadd_ps(
                    _mm256_load_ps(&W[i][j]),
                    _mm256_load_ps(&x[j]),
                    acc0);

            acc1 = _mm256_fmadd_ps(
                    _mm256_load_ps(&W[i][j+8]),
                    _mm256_load_ps(&x[j+8]),
                    acc1);
        }

        __m256 sumv = _mm256_add_ps(acc0,acc1);

        float tmp[8] __attribute__((aligned(32)));
        _mm256_store_ps(tmp,sumv);

        float sum =
            tmp[0]+tmp[1]+tmp[2]+tmp[3]+
            tmp[4]+tmp[5]+tmp[6]+tmp[7];

        for(;j<N;j++)
            sum += W[i][j]*x[j];

        y[i] = sum + b[i];
    }
}

void fc_optimal02(float32 x[N], float32 W[M][N],
                  float32 b[M], float32 y[M])
{
    for(int i=0;i<M;i++)
    {
        __m512 acc0 = _mm512_setzero_ps();
        __m512 acc1 = _mm512_setzero_ps();
        __m512 acc2 = _mm512_setzero_ps();
        __m512 acc3 = _mm512_setzero_ps();

        int j;

        for(j=0;j<=N-64;j+=64)
        {
            acc0 = _mm512_fmadd_ps(
                _mm512_load_ps(&W[i][j]),
                _mm512_load_ps(&x[j]),
                acc0);

            acc1 = _mm512_fmadd_ps(
                _mm512_load_ps(&W[i][j+16]),
                _mm512_load_ps(&x[j+16]),
                acc1);

            acc2 = _mm512_fmadd_ps(
                _mm512_load_ps(&W[i][j+32]),
                _mm512_load_ps(&x[j+32]),
                acc2);

            acc3 = _mm512_fmadd_ps(
                _mm512_load_ps(&W[i][j+48]),
                _mm512_load_ps(&x[j+48]),
                acc3);
        }

        __m512 total =
            _mm512_add_ps(
                _mm512_add_ps(acc0,acc1),
                _mm512_add_ps(acc2,acc3));

        float sum = _mm512_reduce_add_ps(total);

        for(;j<N;j++)
            sum += W[i][j]*x[j];

        y[i] = sum + b[i];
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
void benchmark(
    const char* name,
    void (*func)(
        float32 *,
        float32 (*)[N],
        float32 *,
        float32 *),
    float32 *x,
    float32 w[M][N],
    float32 *b,
    float32 *y,
    float32 *base_y) {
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
    benchmark("5. SSE-128", fc_sse, x, W, b, y, base_y);
    benchmark("6. AVX-256", fc_avx256, x, W, b, y, base_y);
    benchmark("7. AVX-512", fc_avx512, x, W, b, y, base_y);
    benchmark("8. Optimal01", fc_optimal01, x, W, b, y, base_y);
    benchmark("8. Optimal02", fc_optimal02, x, W, b, y, base_y);

    return 0;
}