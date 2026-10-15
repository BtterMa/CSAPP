#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROWS    8192
#define COLS    5120
#define LOOPS   500

static long (*img)[COLS];

static double now_sec(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

/* 初始化图像：按行列递增赋值 */
static void init_image(void) {
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            img[i][j] = (long)i * COLS + j;
}


static void smooth_naive(void) {
    /* 分配完整备份 */
    long (*backup)[COLS] = malloc(ROWS * COLS * sizeof(long));
    if (!backup) { perror("malloc backup"); exit(1); }
    memcpy(backup, img, ROWS * COLS * sizeof(long));

    /* 遍历内部点（跳过边缘），从备份读取，写入原图 */
    for (int i = 1; i < ROWS - 1; i++) {
        for (int j = 1; j < COLS - 1; j++) {
            img[i][j] = (backup[i-1][j] + backup[i+1][j] +
                         backup[i][j-1] + backup[i][j+1]) / 4;
        }
    }

    free(backup);
}

int main(void) {
    /* 动态分配图像*/
    img = malloc(ROWS * COLS * sizeof(long));
    if (!img) { perror("malloc img"); return 1; }

    init_image();

    double t0 = now_sec();
    for (int loop = 0; loop < LOOPS; loop++) {
        smooth_naive();
        /* 每次平滑后用原值重新初始化、*/
        if (loop < LOOPS - 1) init_image();
    }
    double t1 = now_sec();

    double elapsed = t1 - t0;
    printf("【原始版本】循环 %d 次, 总时间 %.3f 秒, 平均每次 %.3f 秒\n",
           LOOPS, elapsed, elapsed / LOOPS);

    /* 验证*/
    printf("验证: img[%d][%d] = %ld\n",
           ROWS/2, COLS/2, img[ROWS/2][COLS/2]);

    free(img);
    return 0;
}
