#include <stdio.h>
#include <string.h>

int main() {
    char input[256];          // To hold the input string
    char *word;               // Pointer for tokens
    char result[256] = "";    // To hold the joined string
    char separator = '-';     // Separator for joining

    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove trailing newline

    printf("Split words:\n");
    word = strtok(input, " ");
    while (word != NULL) {
        printf("%s\n", word);
        if (result[0] != '\0') {
            strncat(result, &separator, 1); // Add separator
        }
        strcat(result, word);
        word = strtok(NULL, " ");
    }

    printf("Joined string: %s\n", result);
    return 0;
}
