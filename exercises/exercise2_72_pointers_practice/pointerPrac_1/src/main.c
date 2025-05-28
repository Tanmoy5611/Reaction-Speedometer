#include <stdio.h>

// Macro to define array size
#define MAX 5

// Macro to get 7 times a number
#define SEVENFOLD(x) ((x) * 7)

// Function to print content and address of each element
void printArray(int *arr) {
    printf("Content of array:\n");
    for (int i = 0; i < MAX; i++) {
        printf("  Address: %p has value: %d\n", (void*)&arr[i], arr[i]);
    }
}

// Function to modify array values with 7x index
void makeArray(int *arr) {
    for (int i = 0; i < MAX; i++) {
        arr[i] = SEVENFOLD(i);
    }
}

int main() {
    int numbers[MAX] = {0};  // Initialize array with 0
    printArray(numbers);     // Print before changing
    makeArray(numbers);      // Update with 7-fold
    printArray(numbers);     // Print after changes
    return 0;
}