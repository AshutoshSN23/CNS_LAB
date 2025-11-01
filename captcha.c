#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

// Generates a random alphanumeric string of a given length
void generate_captcha(char* str, int length) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for (int i = 0; i < length; ++i) {
        int key = rand() % (sizeof(charset) - 1);
        str[i] = charset[key];
    }
    str[length] = '\0';
}

// Helper to convert string to uppercase
void str_to_upper(char* str) {
    for(int i = 0; str[i]; i++){
        str[i] = toupper(str[i]);
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL)); 
    
    char captcha_text[7];
    char user_input[100];
    
    // 1. Generate the CAPTCHA text
    generate_captcha(captcha_text, 6);
    
    printf("--- CAPTCHA Verification ---\n");
    printf("Please enter the following text to verify you are human:\n");
    
    // 2. Print the text with some "noise"
    printf("\n    ");
    for(int i = 0; i < 6; i++) {
        printf("%c ", captcha_text[i]);
    }
    printf("\n\n");
    
    // 3. Get user input
    printf("Enter text: ");
    fgets(user_input, sizeof(user_input), stdin);
    
    // Remove newline character from fgets
    user_input[strcspn(user_input, "\n")] = 0;
    
    // 4. Verify (case-insensitive)
    str_to_upper(user_input);
    
    if (strcmp(captcha_text, user_input) == 0) {
        printf("\nSUCCESS: Verification complete!\n");
    } else {
        printf("\nFAILURE: Incorrect text.\n");
        printf("Correct text was: %s\n", captcha_text);
    }
    
    return 0;
}
