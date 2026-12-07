#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

bool isPalindrome(int x){
  if (x<0) return false;
  else {
    FILE *ptr;
    ptr = fopen("file.txt", "w");
    if (ptr == NULL) return false;
    fprintf(ptr, "%d", x);

    rewind(file);
    int buffer[100];
    while (fgets(buffer,99, ptr)){
      
    }
    
    fclose(ptr);
  }
}
