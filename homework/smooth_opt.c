#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROWS      8192
#define COLS      5120
#define LOOPS     500  

static long (*img)[COLS];

static double now_sec(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

static void init_image(void) {
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            img[i][j] = (long)i * COLS + j;
}

static void smooth_opt(void) {
    /* 仅分配 3 行缓冲（每行 40KB，共 120KB），替代 320MB 的完整备份 */
    long *row0 = (long *)malloc(COLS * sizeof(long));
    long *row1 = (long *)malloc(COLS * sizeof(long));
    long *row2 = (long *)malloc(COLS * sizeof(long));

    /* 加载最初三行原始数据 */
    memcpy(row0, img[0], COLS * sizeof(long));
    memcpy(row1, img[1], COLS * sizeof(long));
    memcpy(row2, img[2], COLS * sizeof(long));

    for (int i = 1; i < ROWS - 1; i++) {
        /*
         * 4 路循环展开：
         */
        int j;
        int limit = COLS - 4;  /* 保证 j+3 < COLS-1 */
        for (j = 1; j <= limit; j += 4) {
            img[i][j]   = (row0[j]   + row2[j]   + row1[j-1] + row1[j+1]) >> 2;
            img[i][j+1] = (row0[j+1] + row2[j+1] + row1[j]   + row1[j+2]) >> 2;
            img[i][j+2] = (row0[j+2] + row2[j+2] + row1[j+1] + row1[j+3]) >> 2;
            img[i][j+3] = (row0[j+3] + row2[j+3] + row1[j+2] + row1[j+4]) >> 2;
        }
        /* 处理尾部不足 4 个的像素 */
        for (; j < COLS - 1; j++) {
            img[i][j] = (row0[j] + row2[j] + row1[j-1] + row1[j+1]) >> 2;
        }

        /* 滑动窗口：加载下一行，三行缓冲轮转 */
        if (i + 2 < ROWS) {
            long *oldest = row0;  
            row0 = row1;           /* 原 i 行变成新 i-1 行 */
            row1 = row2;           /* 原 i+1 行变成新 i 行 */
            row2 = oldest;         /* 复用旧缓冲加载新 i+2 行 */
            memcpy(row2, img[i + 2], COLS * sizeof(long));
        }
    }

    free(row0); free(row1); free(row2);
}

int main(void) {
    img = (long (*)[COLS])malloc(ROWS * COLS * sizeof(long));
    if (!img) { perror("malloc img"); return 1; }

    init_image();

    double t0 = now_sec();
    for (int loop = 0; loop < LOOPS; loop++) {
        smooth_opt();
        if (loop < LOOPS - 1) init_image();
    }
    double t1 = now_sec();

    double elapsed = t1 - t0;
    printf("【优化版本】循环 %d 次, 总时间 %.3f 秒, 平均每次 %.3f 秒\n",
           LOOPS, elapsed, elapsed / LOOPS);
    printf("验证: img[%d][%d] = %ld\n",
           ROWS/2, COLS/2, img[ROWS/2][COLS/2]);

    free(img);
    return 0;
}
