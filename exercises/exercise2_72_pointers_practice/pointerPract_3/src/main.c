#include <stdio.h>
#include <string.h>

#define MAX 7

char names[MAX][10] = {
    "Moe", "Larry", "Curly", "Ben", "Zack", "John", "Adam"
};

// Function to print first letters of all names
void printFirstLetters(char names[][10]) {
    printf("First letters: ");
    for (int i = 0; i < MAX; i++) {
        printf("%c", names[i][0]);
    }
    printf("\n");
}

// Function to print last letters of all names
void printLastLetters(char names[][10]) {
    printf("Last letters: ");
    for (int i = 0; i < MAX; i++) {
        int len = strlen(names[i]);
        printf("%c", names[i][len - 1]);
    }
    printf("\n");
}

// Function to find alphabetically smallest name
char* searchShortestName(char names[][10]) {
    char* smallest = names[0];
    for (int i = 1; i < MAX; i++) {
        if (strcmp(names[i], smallest) < 0) {
            smallest = names[i];
        }
    }
    return smallest;
}

int main() {
    printFirstLetters(names);
    printLastLetters(names);
    char* smallest = searchShortestName(names);
    printf("Shortest = %s\n", smallest);
    return 0;
}