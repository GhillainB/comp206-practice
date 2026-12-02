#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int main() {
    int a, b;
    scanf("%d\n%d", &a, &b);
    
    int i = a;
    for (; i<=b && i<=9; i++){
        switch (i){
            case 1: printf("one\n"); break;
            case 2: printf("two\n"); break;
            case 3: printf("three\n"); break;
            case 4: printf("four\n"); break;
            case 5: printf("five\n"); break;
            case 6: printf("six\n"); break;
            case 7: printf("seven\n"); break;
            case 8: printf("eight\n"); break;
            case 9: printf("nine\n"); break;
        }

    }
    for (; i<=b; i++){
        ((i%2) == 0)? printf("even\n") : printf("odd\n");
    }
    return 0;    
}

/*
Input (stdin)
8
11

Your Output (stdout)
eight
nine
even
odd
*/
