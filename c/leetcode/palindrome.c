#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

bool isPalindrome(int x){
    if (x<0) return false;
    else {
        FILE *ptr;
        ptr = fopen("file.txt", "w+");
        if (ptr == NULL) return false;
        fprintf(ptr, "%d", x);

        rewind(ptr);
        char buffer[100];
        fgets(buffer, 99, ptr);
        int size = strlen(buffer);

        char tempA[(size/2)+1]={'\0'};
        char tempB[(size/2)+1]={'\0'};

        for (int i = 0; i<size; i++){
            if (size%2 != 0){
                if (i<size/2) tempA[i]=buffer[i];
                else (i>size/2) tempB[i-(size/2)]=buffer[i];
            }
                
            else {
                if (i<size/2) tempA[i]=buffer[i];
                else (i>=size/2) tempB[i-(size/2)]=buffer[i];
            } 
        }
        (strcmp(tempA, tempB)==0)? return true: return false;
        fclose(ptr);
    }    
}
