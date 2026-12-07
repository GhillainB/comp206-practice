# 🧰 C QUICK REFERENCE

<a id="contents"></a>

[🧵 String mistakes and solutions — worked examples](mistakes-and-solutions.md)

## 📑 Contents

- [1. 🛠️ COMPILING & COMMENTS](#section-1)
- [2. 📚 HEADER FILES](#section-2)
- [3. 🖨️ OUTPUT, FORMAT SPECIFIERS & ESCAPES](#section-3)
- [4. 🔢 TYPES, SIZEOF & CONVERSION](#section-4)
- [5. 🚦 TRUTH VALUES & CONDITIONS](#section-5)
- [6. 🔁 LOOPS](#section-6)
- [7. 🔤 CHARACTERS & CTYPE FUNCTIONS](#section-7)
- [8. 📦 ARRAYS](#section-8)
- [9. 🧵 STRINGS & STRING ARRAYS](#section-9)
- [10. 📥 INPUT — SCANF & FGETS](#section-10)
- [11. 📍 POINTERS](#section-11)
- [12. 🧩 FUNCTIONS, ARGUMENTS & RECURSION](#section-12)
- [13. 🔀 FUNCTION POINTERS & CALLBACKS](#section-13)
- [14. 🧮 MATH FUNCTIONS](#section-14)
- [15. 🏗️ STRUCTURES, UNIONS & TYPEDEF](#section-15)
- [16. 💾 MEMORY ALLOCATION](#section-16)
- [17. 📁 FILES](#section-17)
- [18. 🔗 LINKED LISTS](#section-18)


---

<a id="section-1"></a>

## 1. 🛠️ COMPILING & COMMENTS

### Compile and run

Recompile after editing a source file. `gcc file.c` creates `a.out` by default. Run it with `./a.out`. With `-o lastlines`, run `./lastlines`.

### HW8 — how the Makefile pieces fit

The header declares the interface. Each `.c` file compiles to an object file. The final command links the objects into one executable. If the header changes, rebuild each object that includes it. Makefile recipe lines begin with a tab.

```makefile
lastlines: main.o ringbuffer.o
	gcc main.o ringbuffer.o -o lastlines

main.o: main.c ringbuffer.h
	gcc -Wall -Wextra -c main.c

ringbuffer.o: ringbuffer.c ringbuffer.h
	gcc -Wall -Wextra -c ringbuffer.c
```

For HW5 on Linux, put the math library after the source or objects when linking, e.g. `gcc minicalc.c -o minicalc -lm`.

### Comments

```c
// This is a comment

     /* The code here is
    commented */
```

---

[⬆️ Back to contents](#contents)

<a id="section-2"></a>

## 2. 📚 HEADER FILES

```c
#include <stdio.h> // I/O input output operations: printf, scanf, fgets
#include <string.h> // strlen, strcpy, strcmp
#include <stdlib.h> // malloc, calloc, realloc, free, strtol, strtod
#include <errno.h> // errno, ERANGE for conversion range checks
#include <math.h> // sqrt, ceil, floor, pow
#include <ctype.h> // isupper, isalnum, tolower
#include <stdbool.h> // bool istrue = true;
```

---

[⬆️ Back to contents](#contents)

<a id="section-3"></a>

## 3. 🖨️ OUTPUT, FORMAT SPECIFIERS & ESCAPES

### printf reminders

- End a completed output line with `\n`. Some shells display a `%` marker after output that lacks a final newline.
- `printf` writes to stdout. `fprintf(stderr, "Invalid argument\n");` writes a diagnostic. Both usually appear in the terminal. Run `./minicalc >results.txt` to redirect stdout while diagnostics stay visible.
- printf formula is printf("%.3s", "Hello"); don't forget quotation marks

### Escape characters

```text
\t	Inserts a horizontal tab
\\	Inserts a backslash character (\)
\"	Inserts a double quote character.\"
```

### Format specifiers

```c
    "%.3f"
    %f --> printf: float (promoted to double) or double; scanf: float *
    %d --> int
    %c --> char
    %s --> string
    %lf --> scanf: double *
    %p --> address // printf("%p", (void *)&myAge); // Outputs 0x7ffe5367e044
                   // int* ptr = &myAge;
                   // printf("%p\n", (void *)ptr); // Outputs 0x7ffe5367e044
                   // pointers store address

    short int small = -100;                     // smaller int             --> %hd
    unsigned int count = 25;                    // zero or positive int      --> %u
    long int big = 1234567890;                  // larger int             --> %ld
    long long int veryBig = 9223372036854775807; // very large int        --> %lld
    unsigned long long int huge = 18446744073709551615U; // very large, positive --> %llu
    long double precise = 3.141592653589793238L; // extended precision    --> %Lf
```

### Floating-point display

```c 
    float myFloatNum = 3.5;
    printf("%.2f\n", myFloatNum); // show 2 digits --> 3.50
```

---

[⬆️ Back to contents](#contents)

<a id="section-4"></a>

## 4. 🔢 TYPES, SIZEOF & CONVERSION

### sizeof — space in bytes

```c
    int myInt;
    float myFloat;
    double myDouble;
    char myChar;

    printf("%zu\n", sizeof(myInt)); // Example: 4 bytes (32 bits on an 8-bit-byte system)
    printf("%zu\n", sizeof(myFloat)); // 4
    printf("%zu\n", sizeof(myDouble)); // 8
    printf("%zu\n", sizeof(myChar)); // 1

int arr[] = {10, 20, 30, 40, 50};
printf("%zu\n", sizeof(arr)); // 5 elements × sizeof(int), e.g. 20 bytes

```

### Type conversion

```c
 int myInt = 9.99;
 printf("%d", myInt); // 9
```

### HW8 — did `strtol` read the whole argument?

In `lastlines`, check that the expected arguments exist before reading `argv[1]`. For a nonnegative count stored as a `long`:

```c
char *end;  // Reserves a pointer variable. strtol will fill it in.
errno = 0;
long n = strtol(argv[1], &end, 10);  // For "12x", n gets 12 and end points at 'x' inside argv[1].
if (end == argv[1] || *end != '\0' || errno == ERANGE || n < 0) {
    fprintf(stderr, "Invalid line count\n");
    return 1;
}
```

| Input | Where does `end` point? | Decision |
| --- | --- | --- |
| `"12"` | At the terminating `'\0'` | Accept 12. |
| `"12x"` | At `'x'` | Reject trailing text. |
| `""` | At the start | Reject because no digits were read. |
| `"0"` | At the terminating `'\0'` | Valid zero. Handle the empty result before ring indexing. |

If the destination type is narrower, check its range before converting. For HW5 decimal input, `strtod(text, &end)` uses the same end-pointer idea. With a line from `fgets`, remove its captured newline first if you require an exact match.

---

[⬆️ Back to contents](#contents)

<a id="section-5"></a>

## 5. 🚦 TRUTH VALUES & CONDITIONS

### ⚠️ C versus Bash

- In a C condition, zero is false and any nonzero value is true.
- Read a return value according to the function. `strcmp(a, b) == 0` means equal. `return 0;` from `main` signals success to the shell.

- In Bash, 0 means Success (Exit Code 0),
- and any non-zero number (1 to 255) means Error.

### Booleans

```c
#include <stdbool.h>

bool isProgrammingFun = true;
bool isFishTasty = false;

// Print boolean values
printf("%d\n", isProgrammingFun); // Prints 1 (true)
printf("%d", isFishTasty);        // Prints 0 (false)
```

```c
other boolean,
printf("%d\n", 10 == 10); // Prints 1 (true), because 10 is equal to 10
printf("%d\n", 10 == 15); // Prints 0 (false), because 10 is not equal to 15
```

```c
bool isGreater = x > y;
printf("%d", isGreater); // Prints 1 (true)
```

```c
bool isHamburgerTasty = true;
bool isPizzaTasty = true;

// Check if both have the same value (both true, or both false)
printf("%d", isHamburgerTasty == isPizzaTasty); //Prints 1
```

### if / else

```c
if (condition1) {
    // Executes if condition1 is true
} else if (condition2) {
    // Executes if condition1 is false and condition2 is true
} else {
    // Executes if all previous conditions are false
}
```

```c
  int x = 20;
  int y = 18;

  bool isGreater = x > y;

  if (isGreater) {
  printf("x is greater than y");
}
```

```c
// Conditional expression: choose between two values.

condition ? expression_if_true : expression_if_false;
int max = (a > b) ? a : b;
// return is a statement. For an early exit, write:
if (scanf("%d", &space) != 1) return 1;

```

### switch

```c
int day = 4;

switch (day) {
  case 6:
    printf("Today is Saturday");
    break;
  case 7:
    printf("Today is Sunday");
    break;
  default:
    printf("Looking forward to the Weekend");
}
```

---

[⬆️ Back to contents](#contents)

<a id="section-6"></a>

## 6. 🔁 LOOPS

### while

```c
int i = 0;

while (i < 5) {
  printf("%d\n", i);
  i++;
}
```

```c
while true

while (1) {
    // statements to repeat
}
```

### do / while

```c
int i = 10;

do {
  printf("i is %d\n", i);
  i++;
} while (i < 5);
```

### ⚠️ Be careful

The statement is false but do-while will still run once
--> i is 10

### for — countdown

a countdown

```c
int i;

for (i = 5; i > 0; i--) {
  printf("%d\n", i);
}
```

### Nested loops

```c
int i, j;

// Outer loop
for (i = 1; i <= 2; ++i) {
  printf("Outer: %d\n", i);  // Executes 2 times

  // Inner loop
  for (j = 1; j <= 3; ++j) {
    printf(" Inner: %d\n", j);  // Executes 6 times (2 * 3)
  }
}
```

---

[⬆️ Back to contents](#contents)

<a id="section-7"></a>

## 7. 🔤 CHARACTERS & CTYPE FUNCTIONS

### Character codes and quotes

```c
    char a = 67, z = 122;
    printf("%c", a);
    printf("%c", z);
    // ASCII: 'A' = 65, 'Z' = 90, '0' = 48, '9' = 57
```

```c
    // char myText = 'Hello';  // Multicharacter constant: no portable output.
    char myText[] = "Hello";
    
    char m = 'A'; --> single quote for one character
    char word[] = "Hello"; // double quotes for a string
```

```c
#include <ctype.h>
```

### Character functions

```c
Function      Returns True
isalpha()	--> a letter	'a', 'Z'
isdigit()	--> a digit	'0', '7'
isalnum()	--> a letter or a digit	'a', '7'
isupper()	--> an uppercase letter	'A', 'Z'
islower()	--> a lowercase letter	'a', 'z'
isspace()	--> white space, like a space, a tab or a new line	' ', '\n'
```

### Change character

```c
printf("%c\n", toupper('a'));  // A
printf("%c\n", tolower('B'));  // b
printf("%c\n", toupper('7'));  // 7 --> not a letter, remains unchanged
```

### Password case

```c
char password[] = "Secret42";
int hasUpper = 0;
int hasDigit = 0;
int i;

for (i = 0; i < strlen(password); i++) {
  if (isupper(password[i])) {
    hasUpper = 1;
  }
  if (isdigit(password[i])) {
    hasDigit = 1;
  }
}

if (hasUpper && hasDigit) {
  printf("The password is OK\n");
} else {
  printf("The password needs an uppercase letter and a digit\n");
}
```

---

[⬆️ Back to contents](#contents)

<a id="section-8"></a>

## 8. 📦 ARRAYS

### Modification

```c
int myNumbers[] = {25, 50, 75, 100};
myNumbers[0] = 33;

printf("%d", myNumbers[0]);   // Now outputs 33 instead of 25
```

### Length

```c
int myNumbers[] = {10, 25, 50, 75, 100};
int length = sizeof(myNumbers) / sizeof(myNumbers[0]);

printf("%d", length);  // Prints 5
```

### Multidimensional

```c
int matrix[2][3] = { {1, 4, 2}, {3, 6, 8} };
printf("%d", matrix[0][0]);

2D arrays (like int scores[3][4]) are great for storing things like scores, game boards, or spreadsheets
3D arrays (like int cube[2][3][4]) can represent more complex structures like a set of tables or levels in a game
```

---

[⬆️ Back to contents](#contents)

<a id="section-9"></a>

## 9. 🧵 STRINGS & STRING ARRAYS

### Modify

```c
char greetings[] = "Hello World!";
greetings[0] = 'J';
printf("%s", greetings);

// Outputs Jello World! instead of Hello World!
```

### Null Character

```c
char greetings[] = "Hello";
printf("%zu", sizeof(greetings));  // 6 = H-e-l-l-o-\0

--> The Null character (created by C when you use double quotes " " ) helps C know where the string ends
```

### Looping

```c
#include <string.h>

char carName[] = "Volvo";
int length = strlen(carName); // strlen excludes '\0'. sizeof carName counts all 6 array bytes.
int i;

for (i = 0; i < length; ++i) {
  printf("%c\n", carName[i]);
}
```

### Escaping quotes in strings

```c
char txt[] = "We are the so-called \"Vikings\" from the north.";  // use one backlash to escape a special character
char txt[] = "It\'s alright.";
```

### String functions

#### Concatenate — strcat

```c
char str1[20] = "Hello ";
char str2[] = "World!";

// Concatenate str2 to str1 (result is stored in str1)
strcat(str1, str2);  // Overwrites str1's old '\0' with 'W' and appends a new '\0' after '!'.

// Print str1
printf("%s", str1);  // Hello World!
```

#### Length — strlen versus sizeof

```c
char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
printf("%zu\n", strlen(alphabet));   // 26
printf("%zu\n", sizeof(alphabet));   // 27

char alphabet[50] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
printf("%zu\n", strlen(alphabet));   // 26
printf("%zu\n", sizeof(alphabet));   // 50
```

#### Copy — strcpy

```c
char str1[20] = "Hello World!";
char str2[20];

// Copy str1 to str2
strcpy(str2, str1);  // Copies the characters and '\0' into str2. Each array owns its bytes.

printf("%s", str2); // Hello World!
```

#### Compare — strcmp

```c
char str1[] = "Hello";
char str2[] = "Hello";
char str3[] = "Hi";

// Compare str1 and str2, and print the result
printf("%d\n", strcmp(str1, str2));  // Returns 0 (the strings are equal)

// Compare str1 and str3, and print the result
printf("%d\n", strcmp(str1, str3));  // Negative: "Hello" sorts before "Hi". Only the sign is guaranteed.
```

### Character arrays versus strings

```c
char str[5] = "code";     ---->     {'c', 'o', 'd', 'e', '\0'}; // Becomes a valid string = " " adds the null character
char normal_array[4] = {'c', 'o', 'd', 'e'}; // Just a character array, NOT a safe string = printf wont know where to stop, lacking \0
```

#### Looping

```c
char fruits[3][10] = {"Apple", "Banana", "Cherry"};
int count = sizeof(fruits) / sizeof(fruits[0]);   // strlen only helps a single string since it's stopped by null
int i;

printf("Number of strings: %d\n", count);   // Number of strings: 3 --> 30/10

for (i = 0; i < count; i++) {
  printf("%s\n", fruits[i]);
}
//Apple
//Banana
//Cherry
```

#### Change a string

```c
char fruits[3][10] = {"Apple", "Banana", "Cherry"};

strcpy(fruits[0], "Mango");       --> fruits[0] = "Mango";  // Error
printf("%s\n", fruits[0]);   // Mango
```

```c
⚠️This doesn't work:
    char message[];
    message[] = "Hello";

Arrays cannot be reassigned by =

    char message[20]; //specify the size
    strcpy(message, "Hello");
```

### HW6 — why does `strtok` take `NULL` on the second call?

```c
char line[] = "gcd 12 18\n";
const char *separators = " \t\n";
char *tokarr[8];  // Eight slots for addresses. The token characters stay in line.
size_t count = 0;  // Slot 0 is the next free slot.
char *token = strtok(line, separators);  // token points at 'g' in line. The space after gcd becomes '\0'.
while (token != NULL && count < sizeof tokarr / sizeof tokarr[0]) {
    tokarr[count++] = token;  // Save this address in the current slot, then advance count.
    token = strtok(NULL, separators);  // Resume in line. Get the next token address, or NULL at the end.
}
```

The first call starts scanning the writable array. Later calls resume the same scan. Repeated separators are skipped. Here `count == 3`, the command is `tokarr[0]`, and the last operand is `tokarr[count - 1]`. Each token points into `line`, where delimiters were replaced by `'\0'`. Use the tokens before reading the next line into that buffer.

In the REPL, check `token != NULL` after the loop for excess tokens. A blank line gives `count == 0`, so `continue` before accessing `tokarr[0]`. Compare the command with `strcmp(tokarr[0], "exit") == 0`. Use `break` to leave the loop, or `return` to leave the current function. End the read loop when `fgets` returns `NULL`.

---

[⬆️ Back to contents](#contents)

<a id="section-10"></a>

## 10. 📥 INPUT — SCANF & FGETS

```c
int myNum;
char myChar;

// Ask the user to type a number AND a character
printf("Type a number AND a character and press enter: \n");

// Get and save the number AND character the user types
scanf("%d %c", &myNum, &myChar);

printf("Your number is: %d\n", myNum);
printf("Your character is: %c\n", myChar);
```

```c
⚠️ --> Array name = address
char firstName[30];

// Ask the user to input some text
printf("Enter your first name: \n");

// Get and save the text
scanf("%29s", firstName);

printf("Hello %s", firstName);
```

```c
char fullName[30];

printf("Type your full name: \n");
scanf("%29s", fullName);
printf("Hello %s", fullName);

// Type your full name: John Doe
// Hello John

💡
printf("Type your full name: \n");
fgets(fullName, sizeof(fullName), stdin);  // On success, fullName holds the characters read and a terminating '\0'.
printf("Hello %s", fullName);

// Type your full name: John Doe
// Hello John Doe
```

### What do I check after reading?

| Call | Success | When the read fails |
| --- | --- | --- |
| `scanf("%d", &space)` | Returns 1 after assigning one integer. | Returns 0 on a matching failure (e.g. `abc`), or `EOF` on input failure before assignment. |
| `fgets(line, sizeof line, stdin)` for a local `char line[128]` | Returns `line`, reads up to 127 characters, and adds `'\0'`. | Returns `NULL` on EOF before any character or on a read error. Check the call before using the buffer. |

Pass `&space` so `scanf` can write into the integer. Pass `line` to `fgets` because the array expression already supplies a pointer to its first character. In a function parameter declared `char line[]`, pass the buffer capacity separately. There, `sizeof line` measures a pointer.

If a newline fits, `fgets` keeps it. A blank line gives `"\n"`. A long line can take several reads. For a file, pass its opened `FILE *` in place of `stdin`.

### fgets versus scanf — comparison

| Scenario | `fgets()` (Recommended) | `scanf()` | Key Difference |
| :--- | :--- | :--- | :--- |
| **Read a Single Word** | `char word[20];`<br>`fgets(word, sizeof(word), stdin);`<br>`word[strcspn(word, "\n")] = '\0';` | `char word[20];`<br>`scanf("%19s", word);` | `fgets()` reads spaces too. Strip a captured newline if needed, after a successful read. `scanf()` stops at whitespace and needs `%19s` to avoid overflow. |
| **Read a Full Line** | `char line[100];`<br>`fgets(line, sizeof(line), stdin);`<br>`line[strcspn(line, "\n")] = '\0';` | `char line[100];`<br>`scanf(" %99[^\n]", line);` | `fgets()` reads spaces natively. `scanf()` requires a leading space and scanset (`%[^\n]`). |
| **Read an Integer** | `char buf[32], *end;`<br>`if (fgets(buf, sizeof(buf), stdin))`<br>`  { long n = strtol(buf, &end, 10); /* validate end and range */ }` | `int n;`<br>`if (scanf("%d", &n) != 1)`<br>`  /* invalid input */` | `fgets()` reads a chunk. `strtol()` stops at the first unconverted character. `scanf()` leaves bad characters stuck in `stdin`. |
| **Mix Numbers & Strings** | `fgets(buf, sizeof(buf), stdin);`<br>`int age = atoi(buf);`<br>`fgets(name, sizeof(name), stdin);` | `scanf("%d", &age);`<br>`getchar(); /* clear \n */`<br>`fgets(name, sizeof(name), stdin);` | After a number, `getchar()` consumes exactly one character. If trailing spaces are possible, drain through newline or EOF before reading the next line. `atoi` cannot distinguish invalid input from zero. |
| **Read from a File** | `FILE *fp = fopen("data.txt", "r");`<br>`while (fgets(buf, sizeof(buf), fp))` | `FILE *fp = fopen("data.txt", "r");`<br>`while (fscanf(fp, "%d", &val) == 1)` | `fgets()` takes any `FILE*` stream directly. `scanf()` only reads `stdin` (must use `fscanf()`). |
| **Error & EOF Check** | `if (fgets(buf, sizeof(buf), stdin) == NULL)` | `int rc = scanf("%d", &n);`<br>`if (rc != 1)` | `fgets()` returns `NULL` on EOF/error. `scanf()` returns `EOF` or the count of assignments. |

---

[⬆️ Back to contents](#contents)

<a id="section-11"></a>

## 11. 📍 POINTERS

```c
int myAge = 43;
int* ptr = &myAge;  // ptr holds myAge's address. *ptr reads the integer stored there.

printf("%p", (void *)&myAge); // Outputs 0x7ffe5367e044
printf("%p\n", (void *)ptr);  // Outputs 0x7ffe5367e044
printf("%d\n", *ptr); // Outputs 43     --> "*" Dereference

// pointers store address
```

### Change Value

```c
int myAge = 43;     // Variable declaration
int* ptr = &myAge;  // ptr holds myAge's address. *ptr reads the integer stored there.

// Change the value of myAge with the pointer
*ptr = 50;  // myAge changes from 43 to 50. ptr still points to myAge.

// Output the new value of myAge (50)
printf("%d\n", myAge);
```

```c
int myNumbers[4] = {25, 50, 75, 100};
// Change the value of the first element to 13
*myNumbers = 13;

// Change the value of the second element to 17
*(myNumbers + 1) = 17;
```

### ⚠️ Declaring multiple pointers

```c
int *a, b;🚫
int *a, *b; ✅
```

### Pointers and Arrays

```c
int myNumbers[4] = {25, 50, 75, 100};

// it's like int *myNumbers = &myNumbers[0]

printf("%p\n", (void *)myNumbers);  // Get the memory address of the myNumbers array
printf("%p\n", (void *)&myNumbers[0]); // Get the memory address of the first array element

printf("%d", *myNumbers); // Get the value of the first element in myNumbers

Results:
0x7ffe70f9d8f0
0x7ffe70f9d8f0
25

myNumbers[1] 🟰 *(myNumbers + 1)

```

### Looping in array

```c
int myNumbers[4] = {25, 50, 75, 100};
int *ptr = myNumbers;
int i;

for (i = 0; i < 4; i++) {
  printf("%d\n", *(ptr + i));
}
```

### Access array elements with pointer arithmetic

```c
printf("%d\n", *(myNumbers + 1)); // Second element
printf("%d", *(myNumbers + 2)); // Third element in myNumbers
```

### Case study: Distance

```c
int myNumbers[5] = {10, 20, 30, 40, 50};
int *start = &myNumbers[1]; // points to 20
int *end = &myNumbers[4];   // points to 50

int distance = end - start;
printf("%d\n", distance); // 3 elements apart
```

### Pointer to pointer — functions and complex data structures

```c
int myNum = 10;       // normal variable
int *ptr = &myNum;    // pointer to int
int **pptr = &ptr;  // pptr points to the variable ptr, which points to myNum.

printf("myNum = %d\n", myNum);    // myNum = 10
printf("*ptr = %d\n", *ptr);      // *ptr = 10
printf("**pptr = %d\n", **pptr);  // **pptr = 10

💡
**pptr = 20;  // Follow pptr to ptr, then ptr to myNum. Write 20 into myNum.
printf("myNum = %d\n", myNum); // prints 20
```

### Is this a character or an address?

With `char line[] = "open";` and `char *end = &line[2];`:

| Expression | What am I comparing? | Result |
| --- | --- | --- |
| `line[0] == 'o'` or `*line == 'o'` | First character with a character | True |
| `&line[2] == end` | Two addresses | True |
| `line[2] == *end` | Two characters | True |
| `line[2] == end` | A character with a pointer | Wrong types |

Swapping two local pointer parameters only exchanges the addresses in those local variables. To swap the caller’s two integers, call `swap(&a, &b)` and exchange the values through the pointers.

```c
void swap(int *a, int *b) {
    int temp = *a;  // Save the first integer before overwriting it.
    *a = *b;  // The caller's first integer now holds the second integer's value.
    *b = temp;  // The caller's second integer receives the saved first value.
}
```

---

[⬆️ Back to contents](#contents)

<a id="section-12"></a>

## 12. 🧩 FUNCTIONS, ARGUMENTS & RECURSION

### Putting main first — declare the helper before calling it

When a helper’s definition comes after `main`, put its prototype before `main` so the compiler knows the return type and parameter types when it reaches the call. An included header can supply the same prototype.

```c
#include <stdio.h>

int addTen(int x);             // Declare the helper. The prototype ends with a semicolon.

int main(void) {
    int result = addTen(5);    // Call the helper. Its return value goes into result.
    printf("%d\n", result);    // Prints 15.
    return 0;
}

int addTen(int x) {            // Define the helper. Its types match the prototype.
    return x + 10;
}
```

### When returnType is void

```c
void myFunction(char name[], int age) {
  printf("Hello %s. You are %d years old.\n", name, age);
}

int main() {
  myFunction("Liam", 3);
  return 0;
}

// Hello Liam. You are 3 years old.
```

### Other returnTypes

```c
int myFunction(int x) {
  return 5 + x;
}

int main() {
  printf("Result is: %d", myFunction(3));
  return 0;
}

// Outputs 8 (5 + 3)
```

### ⚠️ Why we need pointers

C passes every argument by value. An `int` parameter holds a copy of the caller’s integer. Assigning to the parameter updates that local copy. A pointer parameter holds a copy of an address, so writing through it updates the object at that address.

```c
void addTen(int x) {
  x = x + 10;
}

int main() {
  int myNum = 5;
  addTen(myNum);
  printf("%d\n", myNum); // 5
  return 0;
}
```

To keep the result in `myNum`, return the sum and assign it in the caller.

```c
#include <stdio.h>

int addTen(int x) {
  return x + 10;
}

int main() {
  int myNum = 5;
  myNum = addTen(myNum);
  printf("%d\n", myNum);  // 15
  return 0;
}
```

### Modify the original through a pointer

Here the caller supplies `&myNum`. Inside `addTen`, `*x` names that same integer.

```c
void addTen(int *x) {
  *x = *x + 10;
}

int main() {
  int myNum = 5;
  addTen(&myNum);
  printf("%d\n", myNum); // 15
  return 0;
}
```

💡 This is how `scanf("%d", &myNum)` manages to edit value of something by taking memory address

### Worked algorithm — pop the last item from a stack

Think of the count in your ring buffer. A caller wants to know three things after a pop: **did it work, which item came out, and how many remain?** Here the stack is a small array. Return success with a `bool`, and use two pointers for the caller’s variables that need new values.

```c
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

bool pop(const int items[], size_t *count, int *out) {
    if (*count == 0) return false;  // Empty stack. Leave count and out alone.

    *out = items[*count - 1];      // Copy the last active item into the caller's variable.
    *count = *count - 1;           // Shrink the active range by one. The array bytes stay put.
    return true;                   // Tell the caller it received an item.
}

int main(void) {
    int items[] = {10, 20, 30};
    size_t count = 3;
    int last = 0;

    if (pop(items, &count, &last)) {
        printf("last = %d, count = %zu\n", last, count);  // last = 30, count = 2
    }
    return 0;
}
```

**Trace it once.** With `count == 3`, the last active index is 2. The first assignment writes `items[2]` (30) into `last`. The second writes 2 into `count`. The 30 still occupies slot 2, but the active stack now contains only 10 and 20. The next pop would read slot 1.

**Where does the write land?** If the function took `int out`, then `out = 30` would write 30 into its local parameter and `last` would stay 0. With `int *out` and the call argument `&last`, the expression `*out` names `last` itself. The assignment operator works in both cases. Its left-hand side tells you which object receives the value.

**Connection to your swap and sum/difference exercises.** Even in the same function, `a = b;` followed by `b = a;` loses the old value of `a` at the first assignment. A temporary preserves an old value you still need. A pointer solves a different problem: it lets a helper write into the caller’s variable. A helper computing both sum and difference can need both ideas: read the original values before writing either result through its pointer.

### Recursion in C

```c
int sum(int k) {
  if (k > 0) {
    return k + sum(k - 1);
  } else {
    return 0;
  }
}

int main() {
  int result = sum(3);
  printf("%d", result);
  return 0;
}

sum(3) = 3 + sum(2)
sum(2) = 2 + sum(1)
sum(1) = 1 + sum(0)
sum(0) = 0

sum(3) = 3 + sum(2) --> 3 + 3 = 6
sum(2) = 2 + sum(1) --> 2 + 1 = 3
sum(1) = 1 + 0 = 1
sum(0) = 0

```

### HW5 to HW6 — where do the command and operands start?

| Invocation | Command | First operand | Last operand |
| --- | --- | --- | --- |
| Shell runs `./minicalc gcd 12 18` | `argv[1]` | `argv[2]` | `argv[argc - 1]` |
| REPL tokenizes `gcd 12 18` | `tokarr[0]` | `tokarr[1]` | `tokarr[count - 1]` |

If a handler receives `argc - 1, argv + 1` from `main`, its own index 0 is already the command. Check operand counts using the handler’s view. A loop over every remaining operand uses `i < count`; `i < count - 1` skips the last one.

---

[⬆️ Back to contents](#contents)

<a id="section-13"></a>

## 13. 🔀 FUNCTION POINTERS & CALLBACKS

### Rules:

```c
returnType (*pointerName)(parameterType1, parameterType2, ...); // declaring a function pointer
int (*ptr)(int, int);   // a pointer to a function that takes two int values and returns an int

ptr = add; // Both Assignment work
ptr = &add;

ptr(5, 3);
(*ptr)(5, 3); // Both Calling work

```

```c
void greet(void (*func)(void)) {
  func();  }
// function greet takes a pointer function (with no parameter) and calls it, returning void
// Function (void (*func)()) is called a "Callback function" --> called from elsewhere

```

```c
// Calling back something that has parameters

void calculate(void (*callback)(int, int), int x, int y) {
  callback(x, y);
}

int main() {
  calculate(addNumbers, 5, 3);
  return 0;
}

```

```c
int main() {
  void (*operations[3])() = { add, subtract, multiply };   // Function pointer array --> pointing to several functions
  for (int i = 0; i < 3; i++) {
    operations[i]();
  }
  return 0;
}
```

### A calculator with an array of function pointers

```c
#include <stdio.h>

void add(int a, int b) { printf("Result: %d\n", a + b); }
void subtract(int a, int b) { printf("Result: %d\n", a - b); }
void multiply(int a, int b) { printf("Result: %d\n", a * b); }

int main() {
  int choice, x = 10, y = 5;

  void (*operations[3])(int, int) = { add, subtract, multiply };

  printf("x = %d, y = %d\n\n", x, y);
  printf("Choose an operation:\n");
  printf("0: Add\n1: Subtract\n2: Multiply\n");
  if (scanf("%d", &choice) != 1) return 1;

  if (choice >= 0 && choice < 3) {
    operations[choice](x, y);
  } else {
    printf("Invalid choice!\n");
  }

  return 0;
}
```

---

[⬆️ Back to contents](#contents)

<a id="section-14"></a>

## 14. 🧮 MATH FUNCTIONS

```c
#include <math.h>

printf("%f", sqrt(16));  // 4.000000

printf("%f\n", ceil(1.4));   // 2.000000
printf("%f\n", floor(1.4));  // 1.000000

printf("%f", pow(4, 3));  // 64.000000 --> x power y in (x,y)
```

---

[⬆️ Back to contents](#contents)

<a id="section-15"></a>

## 15. 🏗️ STRUCTURES, UNIONS & TYPEDEF

### Structures

```c
// Create a structure called myStructure
struct myStructure {
  int myNum;
  char myLetter;
  char myString[30]; // String
};

int main() {
  // Create a structure variable of myStructure called s1
  struct myStructure s1;

  // Assign values to members of s1
  s1.myNum = 13;
  s1.myLetter = 'B';
  strcpy(s1.myString, "Some text");   // Instead of s1.myString = "Some text"; ⚠️

  // Print values
  printf("My number: %d\n", s1.myNum);
  printf("My letter: %c\n", s1.myLetter);
  printf("My string: %s", s1.myString);

  return 0;
}
```

### Initialize a structure directly 💡

```c
int main() {
  // Create a structure variable and assign values to it
  struct myStructure s1 = {13, 'B', "Some text"};

  // Print values
  printf("%d %c %s", s1.myNum, s1.myLetter, s1.myString);

  return 0;
}
```

### A Car Template

```c
struct Car {
  char brand[30];
  char model[30];
  int year;
};

int main() {
  struct Car car1 = {"BMW", "X5", 1999};
  struct Car car2 = {"Ford", "Mustang", 1969};
  struct Car car3 = {"Toyota", "Corolla", 2011};

  printf("%s %s %d\n", car1.brand, car1.model, car1.year);
  printf("%s %s %d\n", car2.brand, car2.model, car2.year);
  printf("%s %s %d\n", car3.brand, car3.model, car3.year);

  return 0;
}
```

struct can be copied to another member and also modified

A Struct ends with ";" ⚠️⛔️❗️❗️... unlike a function: End struct with "};"

### Unions — all members share the same storage

```c
union myUnion {
  int myNum;
  char myLetter;
  char myString[30];
};

int main() {
  union myUnion u1;

  u1.myNum = 1000;

  // Since this is the last value written to the union, myNum no longer holds 1000 - its value is now invalid
  u1.myLetter = 'A';

  printf("myNum: %d\n", u1.myNum); // This value is no longer reliable
  printf("myLetter: %c\n", u1.myLetter); // Prints 'A'

  return 0;
}
```

### Typedef

```c
struct Car {
  char brand[30];
  int year;
};

// With typedef:
typedef struct {
  char brand[30];
  int year;
} Car;

int main() {
  struct Car car1 = {"BMW", 1999}; // needs "struct" -<-----
  Car car2 = {"Ford", 1969}; // shorter with typedef -<-----
}
```

---

[⬆️ Back to contents](#contents)

<a id="section-16"></a>

## 16. 💾 MEMORY ALLOCATION

### ⚠️ calloc returns an address

```c
You cannot use the [] array bracket syntax when assigning the result of calloc.
char sort1[]=(char)calloc(strlen(s1)+1,sizeof(s1[0]));🚫

• char sort1[] tells the compiler to allocate fixed stack space right now.
• calloc allocates dynamic heap space and gives you back a memory address.
• To hold a memory address, the variable must be a pointer (char *sort1).

char *sort1 = (char*) calloc(strlen(s1) + 1, sizeof(s1[0])); ✅

```

### Nested struct pointers (my “3D file search” example)
```c
#include <stdio.h>
#include <stdlib.h> // Required for malloc and free

struct Inner {
    int number;
    char letter;
    int *valuePtr;
};

struct Outer {
    struct Inner *innerPtr;
};

int main() {
    // 1. ALLOCATE (Outside -> In)
    struct Outer *outPtr = malloc(sizeof(struct Outer));  // On success, outPtr points to an Outer with uninitialized fields.
    if (outPtr == NULL) return 1;
    outPtr->innerPtr = malloc(sizeof(struct Inner));  // Store the allocation result in the Outer object's pointer field.
    if (outPtr->innerPtr == NULL) {
        free(outPtr);
        return 1;
    }
    outPtr->innerPtr->valuePtr = malloc(sizeof(int));  // Store the result in Inner. On success it points to space for one int.

    if (outPtr->innerPtr->valuePtr == NULL) {
        free(outPtr->innerPtr);
        free(outPtr);
        return 1;
    }

    // 2. ASSIGN VALUES
    outPtr->innerPtr->number = 10;  // Write 10 into the number field inside Inner.
    outPtr->innerPtr->letter = 'A';  // Write 'A' into a separate field of the same Inner.
    *(outPtr->innerPtr->valuePtr) = 42;  // Follow valuePtr and write 42 into the separately allocated int.

    // 3. ACCESS & PRINT
    printf("%d %c %d\n", 
           outPtr->innerPtr->number, 
           outPtr->innerPtr->letter, 
           *(outPtr->innerPtr->valuePtr)); // Output: 10 A 42

    // 4. FREE MEMORY (Inside -> Out: reverse of allocation)
    free(outPtr->innerPtr->valuePtr); // Free deepest pointer first
    free(outPtr->innerPtr);           // Free middle struct second
    free(outPtr);                     // Free outer struct last

    return 0;
}

```

### Dynamic list example

```c
struct list {
  int *data; // Points to the memory where the list items are stored
  int numItems; // Indicates how many items are currently in the list
  int size; // Indicates how many items fit in the allocated memory
};

void addToList(struct list *myList, int item);

int main() {
  struct list myList;
  int amount;
  int i, j;

 // Create a list and start with enough space for 10 items
  myList.numItems = 0;
  myList.size = 10;
  myList.data = malloc(myList.size * sizeof(int));  // On success, data points to space for size integers with unspecified values.

  // Find out if memory allocation was successful
  if (myList.data == NULL) {
    printf("Memory allocation failed");
    return 1; // Exit the program with an error code
  }

// Add any number of items to the list specified by the amount variable
  amount = 44;
  for (i = 0; i < amount; i++) {
    addToList(&myList, i + 1);
  }

  // Display the contents of the list
  for (j = 0; j < myList.numItems; j++) {
    printf("%d ", myList.data[j]);
  }

// Free the memory when it is no longer needed
  free(myList.data);  // Release the integer array. The struct itself is still alive.
  myList.data = NULL;  // Clear the pointer field explicitly after freeing its array.

  return 0;
}
```

```c
// Choose one allocation for data. These are alternative examples.
myList.data = malloc(myList.size * sizeof(int));  // On success, the elements are uninitialized.
// Or use the following line in its place:
// myList.data = calloc(myList.size, sizeof(int));  // On success, every integer starts at 0.

int *ptr1 = malloc(calculated total size);
int *ptr2 = calloc(amount, size);
```

### HW7 — string builder size, capacity and ownership

- `sb_init` returns a struct by value. Access its buffer as `builder.buf`. Pass `&builder` to a function that must update its fields. Inside that function, `p->buf` means `(*p).buf`.
- For a builder that stores a terminated string, appending `n` characters to `size` existing characters needs `size + n + 1` bytes. Example: `"cat"` has size 3. Appending `"s"` needs capacity 5 for `"cats\0"`. Check that the required size and any doubling fit in `size_t`.
- `malloc` gives uninitialized storage. `calloc` zeroes the allocated bytes. Check the returned pointer before writing. When growing to a positive capacity, keep the original pointer until `realloc` succeeds:

```c
char *grown = realloc(builder.buf, new_capacity);  // On success, grown holds the resized block, possibly at a new address.
if (grown == NULL) {
    /* Original buffer is still owned by builder. Handle failure here. */
} else {
    builder.buf = grown;  // Record the valid address so future writes use the resized buffer.
    builder.capacity = new_capacity;  // Update the available byte count. The string length stays the same.
}
```

- In `sb_appendn`, copy the requested bytes starting at the old size, update the size, then write `'\0'` at the new end if maintaining a C string. `sb_append` can use `strlen(src)` for the count.
- `sb_copy_to` writes into caller-provided space. Reserve a byte for the terminator. `sb_build` returns a separately allocated string that the caller frees. Destroy the builder once when finished. Copying a struct with a pointer field copies the address, so two struct copies can still point at the same allocation.

---

[⬆️ Back to contents](#contents)

<a id="section-17"></a>

## 17. 📁 FILES

### Creating a file (w: new or overwrite)

```c
FILE *fptr;

// Create a file
fptr = fopen("filename.txt", "w");  // "C:\\directoryname\\filename.txt", "w"

if (fptr == NULL) return 1;

// Writing
fprintf(fptr, "Hello World!");

// Close the file
fclose(fptr);  // Close the stream. Further I/O needs an open stream.
```

### Appending

```c
FILE *fptr;

// Open a file in append mode
fptr = fopen("filename.txt", "a");

if (fptr == NULL) return 1;

// Append some text to the file
fprintf(fptr, "\nHi everybody!");

// Close the file
fclose(fptr);  // Close the stream. Further I/O needs an open stream.

```

Hello World

Hi everybody

### Reading a file

```c
FILE *fptr;

// Open a file in read mode
fptr = fopen("filename.txt", "r");

// Store the content of the file
char myString[100];

// If the file exists
if (fptr != NULL) {
  // Read the content and print it
  while (fgets(myString, 100, fptr)) {
    printf("%s", myString);
  }

  // Close the file
  fclose(fptr);  // Close the stream. Further I/O needs an open stream.
} else {
  // If the file does not exist
  printf("Not able to open the file.");
}
```

### HW8 — reading the last N lines

1. Parse the count. For `N == 0`, the result has zero lines. Handle this before any wraparound calculation such as `(index + 1) % N`. Remainder by zero is undefined and caused the “floating point exception” in HW8.
2. Check the result of `fopen` before using it. Initialize the ring, then read with `while (fgets(line, sizeof line, fp) != NULL)`. Push each successful read. The ring must keep its own copy because the next read reuses `line`.
3. After the loop, `ferror(fp)` distinguishes a read error from normal EOF. On success, pop from oldest to newest and use `fputs(line, stdout)` to preserve existing newlines. Destroy the ring and close the file on both paths.

Trace: with capacity 2 and input lines A, B, C, pushing C evicts A. Pop order is B, then C. With `char line[128]`, a read holds up to 127 characters. Longer physical lines span multiple reads.

---

[⬆️ Back to contents](#contents)

<a id="section-18"></a>

## 18. 🔗 LINKED LISTS

### Insert in front
```c
#include <stdio.h>
#include <stdlib.h>

struct Node {
  int data;
  struct Node *next;
};

struct Node *createNode(int value) {
  struct Node *newNode = malloc(sizeof(struct Node));  // On success, newNode points to fresh storage for one node.
  if (newNode == NULL) {
    printf("Memory allocation failed\n");
    exit(1);
  }
  newNode->data = value;  // Copy the integer into the new node.
  newNode->next = NULL;  // The new node has no successor yet.
  return newNode;  // Give the caller the new node's address. The node stays allocated.
}

// Adds a node at the front, and returns the new head
struct Node *insertAtFront(struct Node *head, int value) {
  struct Node *newNode = createNode(value);
  newNode->next = head;  // The new node links to the old first node, or NULL for an empty list.
  return newNode;  // Give the caller the new node's address. The node stays allocated.
}

void printList(struct Node *head) {
  struct Node *current = head;  // Copy the first node's address. current can walk while head stays put.
  while (current != NULL) {
    printf("%d -> ", current->data);
    current = current->next;  // Move current one link forward. The list links stay the same.
  }
  printf("NULL\n");
}

void freeList(struct Node *head) {
  while (head != NULL) {
    struct Node *next = head->next;  // Save the successor's address while head still points to a live node.
    free(head);  // Release this node. Its successor is still alive if there is one.
    head = next;  // Use the saved address as head. NULL ends the loop.
  }
}

int main() {
  struct Node *head = NULL;  // The list is empty. head points to no node.

  head = insertAtFront(head, 30);
  printList(head);

  head = insertAtFront(head, 20);
  printList(head);

  head = insertAtFront(head, 10);
  printList(head);

  freeList(head);
  return 0;
}
```

Result

```text
30 -> NULL
20 -> 30 -> NULL
10 -> 20 -> 30 -> NULL
```
### Delete Node
```c
#include <stdio.h>
#include <stdlib.h>

struct Node {
  int data;
  struct Node *next;
};

struct Node *createNode(int value) {
  struct Node *newNode = malloc(sizeof(struct Node));  // On success, newNode points to fresh storage for one node.
  if (newNode == NULL) {
    printf("Memory allocation failed\n");
    exit(1);
  }
  newNode->data = value;  // Copy the integer into the new node.
  newNode->next = NULL;  // The new node has no successor yet.
  return newNode;  // Give the caller the new node's address. The node stays allocated.
}

struct Node *insertAtFront(struct Node *head, int value) {
  struct Node *newNode = createNode(value);
  newNode->next = head;  // The new node links to the old first node, or NULL for an empty list.
  return newNode;  // Give the caller the new node's address. The node stays allocated.
}

// Deletes the first node with this value, and returns the head
struct Node *deleteValue(struct Node *head, int value) {
  // The list is empty
  if (head == NULL) {
    return NULL;
  }

  // Special case: delete the first node
  if (head->data == value) {
    struct Node *newHead = head->next;  // Save the second node's address, or NULL if head is the only node.
    free(head);  // Release this node. Its successor is still alive if there is one.
    return newHead;  // Give the caller its replacement head.
  }

  // Find the node before the one to delete
  struct Node *current = head;  // Copy the first node's address. current can walk while head stays put.
  while (current->next != NULL && current->next->data != value) {
    current = current->next;  // Move current one link forward. The list links stay the same.
  }

  // Skip over the node, then free it
  if (current->next != NULL) {
    struct Node *toDelete = current->next;  // Keep the target's address so it can be freed after unlinking.
    current->next = toDelete->next;  // Link the predecessor directly to the target's successor.
    free(toDelete);  // Release the unlinked node. The rest of the chain stays reachable.
  }

  return head;
}

void printList(struct Node *head) {
  struct Node *current = head;  // Copy the first node's address. current can walk while head stays put.
  while (current != NULL) {
    printf("%d -> ", current->data);
    current = current->next;  // Move current one link forward. The list links stay the same.
  }
  printf("NULL\n");
}

void freeList(struct Node *head) {
  while (head != NULL) {
    struct Node *next = head->next;  // Save the successor's address while head still points to a live node.
    free(head);  // Release this node. Its successor is still alive if there is one.
    head = next;  // Use the saved address as head. NULL ends the loop.
  }
}

int main() {
  struct Node *head = NULL;  // The list is empty. head points to no node.
  head = insertAtFront(head, 40);
  head = insertAtFront(head, 30);
  head = insertAtFront(head, 20);
  head = insertAtFront(head, 10);
  printList(head);

  head = deleteValue(head, 20);  // Remove the middle node. head still points to 10.
  printList(head);

  head = deleteValue(head, 10);  // Remove the first node. head now points to 30.
  printList(head);

  freeList(head);
  return 0;
}
```

Result

```text
10 -> 20 -> 30 -> 40 -> NULL
10 -> 30 -> 40 -> NULL
30 -> 40 -> NULL
```
---

[⬆️ Back to contents](#contents)
