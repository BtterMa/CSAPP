#include <stdio.h>
#include <stdlib.h>
long plus(long x, long y)
{
  long t = x+y;
  return t;
}
void sumstore(long x, long y, long *dest)
{
    long t = plus(x, y);
    *dest = t;
}
long accum = 0;
int main()
{
    long a=55, b=999;
    sumstore(a, b, &accum);
    printf("Hello world! a: %ld, b:%ld, accum:%ld\n",a,b,accum);
    return 0;
}