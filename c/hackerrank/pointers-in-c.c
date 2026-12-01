/* About:
The function receives two integer pointers, int* a and int* b. 
Set the value of a to their sum, and b to their absolute difference. --> not changing pointers but their values
There is no return value, and no return statement is needed. */



#include <stdio.h>

void update(int *a,int *b) {
    // Complete this function
    int sum = *a + *b;
    int diff;
    diff = (*a > *b) ? *a - *b : *b - *a;
    *a = sum;
    *b = diff;
}

int main() {
    int a, b;
    int *pa = &a, *pb = &b;
    
    scanf("%d %d", &a, &b);
    update(pa, pb);
    printf("%d\n%d", a, b);

    return 0;
}
