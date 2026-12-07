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

    char tempA[size/2]='\0';
    char tempB[size/2]='\0';

    for (int i = 0; i<size; i++){
      if (i<size/2) tempA[i]=buffer[i];
      if (i>size/2) tempB[i-(size/2)]=buffer[i];
    }
    
    
    fclose(ptr);
  }
}
