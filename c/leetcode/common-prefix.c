#include <stdio.h>
#include <stdlib.h>

// ⚠️ free only used in main after values have been displayed

char* longestCommonPrefix(char** strs, int strsSize);

int main(void) {
    char *case1[] = {"flower", "flow", "flight"};
    int size1 = sizeof(case1) / sizeof(case1[0]);
    char *ans1 = longestCommonPrefix(case1, size1);
    if (ans1 != NULL) {
        printf("Case 1: \"%s\"\n", ans1);
        free(ans1);
    }

    char *case2[] = {"dog", "racecar", "car"};
    int size2 = sizeof(case2) / sizeof(case2[0]);
    char *ans2 = longestCommonPrefix(case2, size2);
    if (ans2 != NULL) {
        printf("Case 2: \"%s\"\n", ans2);
        free(ans2);
    }

    return 0;
}


char* longestCommonPrefix(char** strs, int strsSize) {
    int size = strlen(strs[0])+1;
    char *temp = calloc (size, sizeof(char));
    char *result = calloc (size, sizeof(char));
    strcpy(temp, strs[0]);

    for (int i = 1; i<strsSize; i++){

        for (int j = 0; strs[i][j] != '\0' && temp[j] != '\0'; j++){
            if (strs[i][j] == temp[j]){
                result[j]=temp[j];
            } else {
                break;
            }
        }

        strcpy(temp, result);
        for (int i = 0; i < strlen(strs[0]); i++){
            //result[i] = '\0';
            strcpy(&result[i], "");
        }
        

    }
    return temp;
}



// Alternative

#include <stdlib.h>
#include <string.h>

char* longestCommonPrefix(char** strs, int strsSize) {
    if (strsSize <= 0 || strs == NULL || strs[0] == NULL) {
        char *empty = calloc(1, sizeof(char));
        return empty;
    }

    size_t len0 = strlen(strs[0]);
    char *prefix = malloc((len0 + 1) * sizeof(char));
    if (prefix == NULL) {
        return NULL;
    }
    strcpy(prefix, strs[0]);

    for (int i = 1; i < strsSize; i++) {
        int j = 0;
        while (prefix[j] != '\0' && strs[i][j] != '\0' && prefix[j] == strs[i][j]) {
            j++;
        }
        // Cut the prefix off at the first mismatch or end of either string
        prefix[j] = '\0';

        if (j == 0) {
            break;
        }
    }

    return prefix;
}
