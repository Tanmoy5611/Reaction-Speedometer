#include <stdio.h>

char arr[] = { 'H', 'e', 'l', 'l', 'o', ' ', 'W', 'o', 'r', 'l', 'd', '!', '\0' };

// Using array indexing
void arrchar1(char *arr, int pos) {
    printf("[%d]: %c\n", pos, arr[pos]);
}

// Using pointer arithmetic
void arrchar2(char *arr, int pos) {
    printf("[%d]: %c\n", pos, *(arr + pos));
}

int main() {
    printf("Size of arr: %d\n", (int) sizeof(arr));
    arrchar1(arr, 6);  // Should print 'W'
    arrchar2(arr, 6);  // Should also print 'W'
    return 0;
}