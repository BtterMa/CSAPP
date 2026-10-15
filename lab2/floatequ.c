#include <stdio.h>
#include <math.h>  

int main()
{

    double a = 646616.10;
    double b = 234732.45;

    double c = a + b;

    printf("%.2lf\n", a);
    printf("%.2lf\n", b);
    printf("%.2lf\n", c);

    double target = 881348.55;
    if (fabs(c - target) < 1e-6) 
        printf("OK!\n");
    else
        printf("Error!\n");

    return 0;
}