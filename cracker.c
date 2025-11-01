#include <stdio.h>
#include <string.h>
#include <openssl/sha.h>

// Helper function to print a hash
void print_hash(unsigned char hash[]) {
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main() {
    // This is the hash for "password"
    // 5e884898da28047151d0e56f8dc6292773603d0d6aabbdd62a11ef721d1542d8
    unsigned char target_hash[SHA256_DIGEST_LENGTH];
    
    // Let's generate the target hash in the program
    char* target_password = "password";
    SHA256((unsigned char*)target_password, strlen(target_password), target_hash);
    
    printf("Target Password: %s\n", target_password);
    printf("Target Hash (SHA-256): ");
    print_hash(target_hash);
    printf("\n--- Starting Dictionary Attack ---\n");
    
    FILE* file = fopen("passwords.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open 'passwords.txt'\n");
        return 1;
    }

    char guess[100];
    unsigned char guess_hash[SHA256_DIGEST_LENGTH];
    int found = 0;

    while (fgets(guess, sizeof(guess), file)) {
        // Remove the newline character from fgets
        guess[strcspn(guess, "\n")] = 0;

        // Hash the guess
        SHA256((unsigned char*)guess, strlen(guess), guess_hash);

        printf("Trying: %-10s -> Hash: ", guess);
        
        // Compare the hashes
        if (memcmp(target_hash, guess_hash, SHA256_DIGEST_LENGTH) == 0) {
            print_hash(guess_hash);
            printf("\nSUCCESS! Password found: %s\n", guess);
            found = 1;
            break;
        } else {
            // Print partial hash for demo
            for(int i=0; i<5; i++) printf("%02x", guess_hash[i]);
            printf("...\n");
        }
    }

    if (!found) {
        printf("\nFAILURE: Password not found in the dictionary.\n");
    }

    fclose(file);
    return 0;
}
