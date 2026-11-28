#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int main()
{
	int a, b;
    float c, d;
    scanf("%d %d", &a, &b);
    scanf("%f %f", &c, &d);
    
    printf("%d %d\n", (a+b), (a-b));
    printf("%.1f %.1f\n", (c+d), (c-d)); // %.f doesnt work. It only means 6 instead of 6.0
    
    return 0;
}
