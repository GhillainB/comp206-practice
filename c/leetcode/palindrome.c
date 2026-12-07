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

    rewind(file);
    int buffer[100];
    fgets(buffer, 99, ptr);
    int size = strlen(buffer);

    int tempA[strlen/2];
    int tempB[strlen/2];

    for (int i = 0; i<(strlen/2); i++){
      
    }
    
    
    fclose(ptr);
  }
}
