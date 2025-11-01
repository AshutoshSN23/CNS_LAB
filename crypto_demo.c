#include <stdio.h>
#include <string.h>
#include <openssl/evp.h>
#include <openssl/err.h>

// Helper function to handle OpenSSL errors
void handleErrors(void) {
    ERR_print_errors_fp(stderr);
    abort();
}

// AES-256-CBC encryption function
int encrypt(unsigned char *plaintext, int plaintext_len, unsigned char *key,
            unsigned char *iv, unsigned char *ciphertext) {
    EVP_CIPHER_CTX *ctx;
    int len;
    int ciphertext_len;

    // Create and initialize the context
    if(!(ctx = EVP_CIPHER_CTX_new())) handleErrors();

    // Initialize the encryption operation
    if(1 != EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv))
        handleErrors();

    // Provide the message to be encrypted, and obtain the encrypted output
    if(1 != EVP_EncryptUpdate(ctx, ciphertext, &len, plaintext, plaintext_len))
        handleErrors();
    ciphertext_len = len;

    // Finalize the encryption
    if(1 != EVP_EncryptFinal_ex(ctx, ciphertext + len, &len)) handleErrors();
    ciphertext_len += len;

    // Clean up
    EVP_CIPHER_CTX_free(ctx);
    return ciphertext_len;
}

// AES-256-CBC decryption function
int decrypt(unsigned char *ciphertext, int ciphertext_len, unsigned char *key,
            unsigned char *iv, unsigned char *plaintext) {
    EVP_CIPHER_CTX *ctx;
    int len;
    int plaintext_len;

    if(!(ctx = EVP_CIPHER_CTX_new())) handleErrors();

    if(1 != EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv))
        handleErrors();

    if(1 != EVP_DecryptUpdate(ctx, plaintext, &len, ciphertext, ciphertext_len))
        handleErrors();
    plaintext_len = len;

    if(1 != EVP_DecryptFinal_ex(ctx, plaintext + len, &len)) handleErrors();
    plaintext_len += len;

    EVP_CIPHER_CTX_free(ctx);
    return plaintext_len;
}

int main(void) {
    // 32-byte (256-bit) key
    unsigned char *key = (unsigned char *)"01234567890123456789012345678901";
    // 16-byte (128-bit) IV (Initialization Vector)
    unsigned char *iv = (unsigned char *)"0123456789012345";

    unsigned char *plaintext =
        (unsigned char *)"This is a top-secret message for the crypto lab.";
        
    unsigned char ciphertext[128];
    unsigned char decryptedtext[128];

    int ciphertext_len, decryptedtext_len;

    printf("Plaintext: %s\n", plaintext);

    // --- Encrypt ---
    ciphertext_len = encrypt(plaintext, strlen((char *)plaintext), key, iv, ciphertext);
    printf("Ciphertext is %d bytes long.\n", ciphertext_len);

    // --- Decrypt ---
    decryptedtext_len = decrypt(ciphertext, ciphertext_len, key, iv, decryptedtext);
    
    // Add a null terminator to the decrypted string
    decryptedtext[decryptedtext_len] = '\0';
    
    printf("Decrypted text: %s\n", decryptedtext);

    return 0;
}
