/*
 * Caesar Cipher
 * Encrypts and decrypts text by shifting each letter by a fixed key.
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

void encrypt(char *text, int key, char *result) {
    int i;
    for (i = 0; text[i] != '\0'; i++) {
        if (isalpha(text[i])) {
            char base = isupper(text[i]) ? 'A' : 'a';
            result[i] = (char)((text[i] - base + key) % 26 + base);
        } else {
            result[i] = text[i];
        }
    }
    result[i] = '\0';
}

void decrypt(char *text, int key, char *result) {
    encrypt(text, 26 - key, result);
}

int main() {
    char plaintext[200], ciphertext[200], decrypted[200];
    int key;

    printf("=== Caesar Cipher ===\n");
    printf("Enter plaintext : ");
    fgets(plaintext, sizeof(plaintext), stdin);
    plaintext[strcspn(plaintext, "\n")] = '\0';

    printf("Enter key (1-25): ");
    scanf("%d", &key);
    key = ((key % 26) + 26) % 26;

    encrypt(plaintext, key, ciphertext);
    decrypt(ciphertext, key, decrypted);

    printf("\nPlaintext  : %s\n", plaintext);
    printf("Key        : %d\n", key);
    printf("Ciphertext : %s\n", ciphertext);
    printf("Decrypted  : %s\n", decrypted);

    return 0;
}
