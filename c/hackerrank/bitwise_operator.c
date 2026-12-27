/* 
How 1 & 2 gives a number
First, convert both numbers into binary (just 0s and 1s):

1 in binary is 01
2 in binary is 10

Now line them up vertically and compare each column, one at a time. 
The rule for & is: if both bits in a column are 1, write 1; otherwise, write 0.

  0 1   (this is 1)
& 1 0   (this is 2)
-----
  0 0   (this is 0)

| (bitwise OR): write 1 if at least one bit is 1.
  01 
| 10 
= 11 (which is 3 in normal numbers)

^ (bitwise XOR): write 1 if the two bits are different.
  01 
^ 10 
= 11 (which is 3 in normal numbers)

*/

#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>


void calculate_the_maximum(int n, int k) {
  int and = 0;
  int or = 0;
  int xor = 0;
  for (int i = 1; i < n+1; i++){
    for (int j = i+1; j < n+1; j++){
      int alpha = i&j;
      if (alpha > and && alpha < k){
        and = alpha;
      }

      int beta = i|j;
      if (beta > or && beta < k){
        or = beta;
      }

      int gamma = i^j;
      if (gamma > xor && gamma < k){
        xor = beta;
      } 
    }
    
  }
  printf("%d\n%d\n%d\n", and, or, xor);
}

int main() {
    int n, k;
  
    scanf("%d %d", &n, &k);
    calculate_the_maximum(n, k);
 
    return 0;
}


Input (stdin)
5 4
Your Output (stdout)
2
3
3


