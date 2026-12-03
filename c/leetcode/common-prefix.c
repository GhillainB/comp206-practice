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
