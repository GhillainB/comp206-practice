#include <stdio.h>
/*
Add `int max_of_four(int a, int b, int c, int d)` here.
*/
int max_of_four(int q, int w, int e, int r){
    int great1;
    int great2;
    great1 = (q > w)? q : w;
    great2 = (e > r)? e : r;
    return (great1>great2)? great1 : great2;
}


int main() {
    int a, b, c, d;
    scanf("%d %d %d %d", &a, &b, &c, &d);
    int ans = max_of_four(a, b, c, d);
    printf("%d", ans);
    
    return 0;
}
