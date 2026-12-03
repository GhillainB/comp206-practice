char* longestCommonPrefix(char** strs, int strsSize) {
    char *temp = calloc (201, sizeof(char));
    char *result = calloc (201, sizeof(char));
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
