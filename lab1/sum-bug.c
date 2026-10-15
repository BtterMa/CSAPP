#include "stdio.h"
int sum(int a[], unsigned len)
{   int i, sum=0;   
    for(i = 0; i<= len-1;i++)	  
    {sum += a[i];   }
    return sum;
}
          
int main()
{  int a[10]={1,2,3,4};  
   int n = sum(a,0);  
   printf("sum=%d\n",n);  
   return 0;
}

// mkdir lab1
// cp LAB-1/sum-bug.c lab1/
// cd lab1
// gcc -g sum-bug.c -o test
// gdb ./test  break main  run next