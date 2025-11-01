#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to perform Caesar cipher encryption
void caesar_encrypt(char* text, int shift) {
    for (int i = 0; text[i] != '\0'; ++i) {
        char ch = text[i];

        if (ch >= 'A' && ch <= 'Z') {
            // Uppercase letters
            text[i] = (ch - 'A' + shift) % 26 + 'A';
        } else if (ch >= 'a' && ch <= 'z') {
            // Lowercase letters
            text[i] = (ch - 'a' + shift) % 26 + 'a';
        }
        // Non-alphabetic characters are left unchanged
    }
}

// Function to perform Caesar cipher decryption
void caesar_decrypt(char* text, int shift) {
    // Decryption is just encryption with a negative shift
    // We add 26 to handle negative modulo correctly
    int decrypt_shift = (26 - (shift % 26)) % 26;
    caesar_encrypt(text, decrypt_shift);
}

int main() {
    char message[100];
    int key = 3;

    // --- Encryption ---
    strcpy(message, "Hello World! This is a secret.");
    printf("Plaintext:  %s\n", message);
    
    caesar_encrypt(message, key);
    printf("Encrypted:  %s\n", message);

    // --- Decryption ---
    caesar_decrypt(message, key);
    printf("Decrypted:  %s\n", message);

    return 0;
}
