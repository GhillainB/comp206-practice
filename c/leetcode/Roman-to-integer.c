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
