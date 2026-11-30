#include <stdio.h>

// Prototype: includes types AND names
int romanToInt(char* s);
// when you place main at top, you must call a prototype

int main(void) {
    const char *tests[] = {"D", "III", "IV", "MCMXCIV"};
    size_t n = sizeof(tests) / sizeof(tests[0]);

    for (size_t i = 0; i < n; i++) {
        printf("%s -> %d\n", tests[i], romanToInt((char *)tests[i]));
    }

    return 0;
}

int romanToInt(char* s) {
    int i = 0;
    for(; s[i] != '\0'; i++){}
    int *num = malloc(i * sizeof(int *));

    for (int j = 0; j<i; j++){
        switch (s[j]){
            case 'I':
                num[j]=1;
                break;
            case 'V':
                num[j]=5;
                break;
            case 'X':
                num[j]=10;
                break;
            case 'L':
                num[j]=50;
                break;
            case 'C':
                num[j]=100;
                break;
            case 'D':
                num[j]=500;
                break;
            case 'M':
                num[j]=1000;
                break;
        }
    }

    int sum = 0;
    //int p = 0; in loop
    for (int q = 0, p = 0; q<i; q++){
        p = (p < num[q]) ? num[q]-(2*p) : num[q];
        printf("%d\n",p);
        sum += p;
    }
    for (int g = 0; g < i; g++) {
    printf("%d ", num[g]);
    }
    free(num);
    return sum;

}



// Alternative shorter
// No malloc
// No length pre-pass

#include <stdio.h>

int val(char c) {
    switch (c) {
        case 'I': return 1;
        case 'V': return 5;
        case 'X': return 10;
        case 'L': return 50;
        case 'C': return 100;
        case 'D': return 500;
        case 'M': return 1000;
        default:  return 0;
    }
}

int romanToInt(char *s) {
    int sum = 0;

    for (int i = 0; s[i] != '\0'; i++) {
        int curr = val(s[i]);
        int next = val(s[i + 1]);
        sum += (curr < next) ? -curr : curr;
    }

    return sum;
}


