#include <stdio.h>

// 全局变量并赋值
char           c = 'A';
short          s = 10;
int            i = 100;
long           l = 1000;
long long      ll = 10000;
float          f = 3.14f;
double         d = 3.14159;
long double    ld = 3.1415926L;

// 指针
char*          cp = &c;
short*         sp = &s;
int*           ip = &i;
long*          lp = &l;
long long*     llp = &ll;
float*         fp = &f;
double*        dp = &d;
long double*   ldp = &ld;

// 数组
int arr[5] = {1,2,3,4,5};

int main()
{
    printf("char         = %zu 字节\n", sizeof(c));
    printf("short        = %zu 字节\n", sizeof(s));
    printf("int          = %zu 字节\n", sizeof(i));
    printf("long         = %zu 字节\n", sizeof(l));
    printf("long long    = %zu 字节\n", sizeof(ll));
    printf("float        = %zu 字节\n", sizeof(f));
    printf("double       = %zu 字节\n", sizeof(d));
    printf("long double  = %zu 字节\n", sizeof(ld));

    printf("\n===== 指针 =====\n");
    printf("char*        = %zu 字节\n", sizeof(cp));
    printf("short*       = %zu 字节\n", sizeof(sp));
    printf("int*         = %zu 字节\n", sizeof(ip));
    printf("long*        = %zu 字节\n", sizeof(lp));
    printf("long long*   = %zu 字节\n", sizeof(llp));
    printf("float*       = %zu 字节\n", sizeof(fp));
    printf("double*      = %zu 字节\n", sizeof(dp));
    printf("long double* = %zu 字节\n", sizeof(ldp));

    printf("\n===== 数组 =====\n");
    printf("int arr[5]   = %zu 字节\n", sizeof(arr));

    return 0;
}