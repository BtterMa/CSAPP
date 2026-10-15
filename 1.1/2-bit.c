#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int bit1num(unsigned int n)		//请在codeblocks中用debug调试
{
    int count=32;
    n ^=    0xFFFFFFFF;
    while(n)
    {
    --count;
    n &= n - 1;
    }
    return count;
}

int main(int argc, char **argv)
{
    unsigned int x = 0;
    int res = 0;
    clock_t start,end;
    start = clock();
    for(int i = 0 ; i < 10000 ; ++i){
        for( int j =0; j<1000; ++j){
            res += bit1num(x++);
        }
    }
    end = clock();
    printf("res=%d",res);
    printf("bit1num:time=%f\n",(double)(end-start)/CLOCKS_PER_SEC);
    res = 0;
    x = 0;
    start=clock();
    for(int i = 0;i<10000;++i){
        for(int j=0;j<1000;++j){
            res+=__builtin_popcount(x++);
        }
    }
    end = clock();
    printf("res=%d", res);
    printf("builtin_popcount:time=%f\n",(double)(end-start)/CLOCKS_PER_SEC);
    return 0;
}
//第一个是C语言位运算，比较慢；第二部分是直接调用CPU硬件指令。