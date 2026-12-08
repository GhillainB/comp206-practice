# 🧵 C mistakes & solutions — strings and storage

[Back to the C quick reference](summary.md)

## 📑 Contents

- [1. Where can temp write?](#storage)
- [2. What does strcpy overwrite?](#copy)
- [3. What does each index of char ** give me?](#words)
- [4. How much space does a function parameter need?](#length)
- [5. Can I use the result after the function returns?](#lifetime)
- [6. What if the next character won't fit?](#growth)
- [7. How do I zero slots with memset?](#zero-slots)
- [8. Do I need a VLA for half a line?](#half-line)

The short examples go inside `main` with `<stdio.h>`, `<string.h>`, and `<stdlib.h>` included. Sections 5 and 6 are complete programs. Lines marked “Mistake” stay commented out.

<a id="storage"></a>

## 1. Where can temp write?

`char *temp;` inside a function declares a pointer. Before writing `temp[i]`, give it the address of a writable slot.

```c
char str[20] = "";         // All 20 slots start at zero.
char *temp;                // No character storage has been selected yet.
// temp[0] = 'a';         // Mistake: temp has no initialized address.
temp = str;                // Copy the address of str[0] into temp.
temp[0] = 'a';             // Changes str[0]. str[1] is already '\0'.
puts(str);                 // a

char small[] = "ab";       // Three slots: 'a', 'b', '\0'.
char roomy[20] = "ab";     // Same starting text, with room to grow.
printf("%zu %zu\n", sizeof small, sizeof roomy); // 3 20
// roomy = "aba";          // Mistake: an array only accepts this syntax at initialization.
strcpy(roomy, "aba");      // Copy four bytes into the existing array.
puts(roomy);               // aba
```

### How do I start with five '\0' slots?

```c
{
    char str[5] = {'\0'};  // Slot 0 is explicit. C fills the four remaining slots with zero.
    str[0] = 'A';          // Slots now hold 'A', '\0', '\0', '\0', '\0'.
    str[1] = 'B';          // Slots now hold 'A', 'B', '\0', '\0', '\0'.
    printf("%s %zu %zu\n", str, strlen(str), sizeof str);  // Prints AB 2 5.
}
```

The array declaration provides all five slots without calling `calloc`. Both `%s` and `strlen` stop at the **first** `'\0'`, now in slot 2. To store four letters as a C string, use slots 0–3 for the letters and keep slot 4 for `'\0'`. The `char str[20] = "";` example above uses the same zero-initialization rule for a larger writable buffer.

With `char *temp = "";`, the pointer points to a literal containing one zero byte. Writing through that pointer has undefined behavior. Use `const char *temp = "";` for read-only text, or `char temp[20] = "";` for writable space.

<a id="copy"></a>

## 2. What does strcpy overwrite?

```c
char result[20] = "abcdefgh";
strcpy(result, "aba");            // Writes 'a', 'b', 'a', '\0' to slots 0–3.
printf("%s %zu %c\n", result, strlen(result), result[4]); // aba 3 e
strcat(result, "!");              // Appends '!' and a new terminator. Both fit.
puts(result);                     // aba!

// strcpy(result[1], "");         // Mistake: result[1] supplies a character.
strcpy(&result[1], "");           // Its address selects slot 1. "" copies one zero.
puts(result);                     // a
result[0] = '\0';                 // Ends the string immediately.
printf("[%s] %c\n", result, result[2]); // [] a
```

Writing `result[i] = '\0';` has the same effect on the bytes as `strcpy(&result[i], "");`. One terminator is enough to end a string. To zero every slot in this array, use `memset(result, 0, sizeof result);`.

<a id="words"></a>

## 3. What does each index of char ** give me?

```c
char first[] = "cat";
char second[] = "hello";
char *words[] = {first, second, NULL}; // Two word pointers and an end marker.
char **strs = words;                  // Points to the first pointer slot.
// strlen(strs);                      // Mistake: strlen expects a string.
for (size_t i = 0; strs[i] != NULL; i++) {
    printf("%s %zu\n", strs[i], strlen(strs[i])); // cat 3, then hello 5
}
strs[1][0] = 'H';                     // Changes the first character of second.
strs[0] = second;                     // Redirects the first pointer slot.
printf("%s %s\n", first, strs[0]);    // cat Hello
```

The outer loop can check for `NULL` because we explicitly added a final pointer. If the caller supplies a count instead, loop while `i < count`. Within each word, `strlen` stops at the first `'\0'`.

<a id="length"></a>

## 4. How much space does a function parameter need?

| What I have | What I can measure or track |
|---|---|
| A valid string parameter `const char *s` | `strlen(s)` counts bytes before the first terminator. |
| A local array `char buf[20]` | `sizeof buf` gives its capacity of 20 bytes, even when the string is empty. |
| A parameter declared `char buf[20]` | Inside the function, `sizeof buf` is the size of a pointer. Pass the capacity separately if the function writes into the array. |
| Raw characters with a known count | Loop up to the supplied count. Calling `strlen` requires a terminator within accessible storage. |
| A string I am building | Track `used` after each write. This avoids rescanning the string on every append. |

```c
const char *s = "aba";            // Same calculation for a valid string parameter.
size_t length = strlen(s);        // 3 characters precede the terminator.
// char copy[length];             // Mistake: strcpy needs a fourth slot.
char *copy = malloc(length + 1);  // Reserve space for the text and its terminator.
if (copy == NULL) return 1;       // Allocation failed. No writable buffer.
// copy = "aba";                  // Mistake: redirects the pointer and loses the allocation.
strcpy(copy, s);                  // Copies four bytes into the allocation.
copy[0] = 'A';                    // Only the copy changes.
printf("%s %s\n", s, copy);       // aba Aba
free(copy);                       // Release the allocation using its address.
```

A possible reason for the classroom warning about `char copy[strlen(s)];` is the missing terminator slot. Another is that even with `+ 1`, the input controls the size of a variable-length local array. A very large input can exhaust the stack on typical systems. If the task only reads the string, process it directly with `for (size_t i = 0; s[i] != '\0'; i++)`.

<a id="lifetime"></a>

## 5. Can I use the result after the function returns?

Returning the address of an ordinary local `char temp[200]` leaves the caller with an address whose storage lifetime has ended. One way to avoid allocation is to let the caller provide the array.

```c
#include <stdio.h>
#include <string.h>

static int fill(char *out, size_t capacity) {
    if (capacity < sizeof "aba") return 0; // Need four slots including '\0'.
    strcpy(out, "aba");                    // Write into the caller's array.
    return 1;                              // Report success.
}

int main(void) {
    char result[20];                       // Its lifetime continues after fill returns.
    if (fill(result, sizeof result)) puts(result); // aba
    return 0;
}
```

A function can also return the pointer from a successful `malloc`. The allocation stays valid after return, and the caller then takes responsibility for calling `free`.

<a id="growth"></a>

## 6. What if the next character won't fit?

With capacity 4, `"abc"` occupies every slot. Appending `'d'` needs slot 3 for the letter and slot 4 for the new terminator. Grow before either write.

```c
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    size_t capacity = 4;                   // Total writable slots.
    size_t used = 0;                       // Letters before the terminator.
    char *temp = malloc(capacity);
    if (temp == NULL) return 1;
    temp[0] = '\0';                        // Establish an empty string.

    int ch;                                // getchar returns a byte or EOF.
    while ((ch = getchar()) != EOF && ch != '\n') {
        if (used == capacity - 1) {        // Only the terminator slot remains.
            if (capacity > SIZE_MAX / 2) { // Doubling would overflow size_t.
                free(temp);
                return 1;
            }
            size_t next = capacity * 2;
            char *grown = realloc(temp, next); // May move the allocation.
            if (grown == NULL) {           // temp still owns the original buffer.
                free(temp);
                return 1;
            }
            temp = grown;                  // Use the returned address from here on.
            capacity = next;               // Update capacity after success.
        }
        temp[used] = (char)ch;             // Replaces the previous terminator.
        used++;                            // Index of the next terminator slot.
        temp[used] = '\0';                 // Finish the string at its new length.
    }
    printf("[%s] used=%zu capacity=%zu\n", temp, used, capacity);
    free(temp);
    return 0;
}
```

| Input line | Output |
|---|---|
| Empty line | `[] used=0 capacity=4` |
| `abc` | `[abc] used=3 capacity=4` |
| `abcd` | `[abcd] used=4 capacity=8` |

**Common mistake.** Assigning `temp = realloc(temp, next);` immediately can lose the only pointer to the old allocation on failure. Keep the result in `grown` until the check succeeds. Supply a pointer obtained from dynamic allocation (or `NULL`) to `realloc`. A local array such as `char temp[4]` has fixed capacity.

<a id="zero-slots"></a>

## 7. How do I zero slots with memset?

Include `<string.h>`. Read `memset(start, value, count)` as “start at this address and write this byte value into the next `count` bytes.” For a `char` array, one byte is one slot. The value `0` writes the character `'\0'`.

```c
char word[] = "abcd";            // Slots: 'a', 'b', 'c', 'd', '\0'.
memset(word + 2, 0, 2);          // Start at slot 2. Zero slots 2 and 3.
puts(word);                      // Prints ab. The first '\0' is now at slot 2.
memset(word, 0, sizeof word);    // Start at slot 0. Zero all five slots.
```

### When the size comes from input

For a positive runtime length `n`, declare the local array first:

```c
char str[n];                     // The array now has n writable slots.
memset(str, 0, sizeof str);      // Every slot now holds '\0'.
```

### After realloc, do I need memset?

The append loop in section 6 already writes `temp[used] = '\0'` after every character. That is enough for printing the string. Use `memset` after growing only when you want **every newly added slot** to start at zero. After the successful allocation check, the update would look like this:

```c
temp = grown;                              // With capacity 4 and next 8, slots 0–3 keep their bytes.
memset(temp + capacity, 0, next - capacity); // Start at slot 4 and zero four bytes: slots 4–7.
capacity = next;                           // Record 8 after using the old capacity to find slot 4.
```

Here `sizeof temp` measures the pointer. Use the tracked capacities to calculate the byte count. Starting at `temp` with a count of `next` would erase the existing text too.

<a id="half-line"></a>

## 8. Do I need a VLA for half a line?

**Flag this when reviewing code:** “What sets the number inside `[]`?” In this declaration, `size` comes from `strlen(buffer)` after a read, so the array length is known only at runtime. C does not allow this VLA to have a nonempty initializer.

```c
// Mistake: char tempA[(size/2)+1]={'\0'};
```

**Next question:** “Do I already know the largest input?” Here `buffer[100]` holds at most 99 characters plus its terminator. If the goal is to copy the first half, rounded down, the most you can copy is 49 characters. A fixed 50-slot destination covers every successful read.

```c
char buffer[100];
if (fgets(buffer, sizeof buffer, ptr) == NULL) return 1; // ptr is an open input stream.
buffer[strcspn(buffer, "\n")] = '\0';  // Exclude the newline from the length if present.
size_t half = strlen(buffer) / 2;       // For "abcde", half is 2.
char tempA[(sizeof buffer - 1) / 2 + 1]; // Fixed 50 slots, derived from buffer's capacity.
memcpy(tempA, buffer, half);            // Copy 'a' and 'b' into slots 0 and 1.
tempA[half] = '\0';                     // Slot 2 ends the string, even if later slots contain other bytes.
puts(tempA);                            // Prints ab for input abcde.
```

Use `sizeof buffer` here because `buffer` is the actual local array. Passing 99 to `fgets` would allow only 98 input characters. If you want all 50 destination slots to start at zero, the fixed declaration above can take `= {'\0'}`.

**When the input has no small fixed bound:** once you know `half`, you can request exactly enough storage. Use this in place of the fixed destination and copy above:

```c
char *tempA = malloc(half + 1);    // Reserve half the line plus one terminator slot.
if (tempA == NULL) return 1;       // Check before writing.
memcpy(tempA, buffer, half);
tempA[half] = '\0';
puts(tempA);
free(tempA);                      // Release the allocation after its last use.
```

Both versions write every character they use and then the terminator. If you need to clear every byte of the allocated block, `memset(tempA, 0, half + 1)` after the allocation check does that. `memset` writes into storage you already have. Adding it after `char tempA[n];` still leaves you with a VLA.

**Compiler reminder:** add `-Wvla` to your usual GCC command to flag VLA declarations as you practise, e.g. `gcc -Wall -Wextra -Wvla main.c -o main`.
