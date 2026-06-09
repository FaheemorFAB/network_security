/*
 * Hill Cipher (2x2 key matrix)
 * Encrypts pairs of letters using matrix multiplication modulo 26.
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MOD 26

/* Modular inverse of a mod m (using extended Euclidean) */
int modInverse(int a, int m) {
    a = ((a % m) + m) % m;
    for (int x = 1; x < m; x++)
        if ((a * x) % m == 1) return x;
    return -1;
}

/* Determinant of 2x2 matrix mod 26 */
int determinant(int key[2][2]) {
    return ((key[0][0] * key[1][1] - key[0][1] * key[1][0]) % MOD + MOD) % MOD;
}

/* Inverse of 2x2 matrix mod 26 */
int matrixInverse(int key[2][2], int inv[2][2]) {
    int det = determinant(key);
    int detInv = modInverse(det, MOD);
    if (detInv == -1) { printf("Key matrix is not invertible!\n"); return 0; }

    inv[0][0] = (key[1][1] * detInv) % MOD;
    inv[0][1] = ((-key[0][1] * detInv) % MOD + MOD) % MOD;
    inv[1][0] = ((-key[1][0] * detInv) % MOD + MOD) % MOD;
    inv[1][1] = (key[0][0] * detInv) % MOD;
    return 1;
}

void hillTransform(int key[2][2], char *text, int len, char *result) {
    for (int i = 0; i < len; i += 2) {
        int p1 = toupper(text[i]) - 'A';
        int p2 = toupper(text[i + 1]) - 'A';
        result[i]     = (char)((key[0][0] * p1 + key[0][1] * p2) % MOD + 'A');
        result[i + 1] = (char)((key[1][0] * p1 + key[1][1] * p2) % MOD + 'A');
    }
    result[len] = '\0';
}

int main() {
    int key[2][2], invKey[2][2];
    char plaintext[200], filtered[200], ciphertext[200], decrypted[200];

    printf("=== Hill Cipher (2x2) ===\n");
    printf("Enter 2x2 key matrix (row by row):\n");
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++) {
            printf("key[%d][%d]: ", i, j);
            scanf("%d", &key[i][j]);
        }
    getchar();

    printf("Enter plaintext: ");
    fgets(plaintext, sizeof(plaintext), stdin);
    plaintext[strcspn(plaintext, "\n")] = '\0';

    /* Filter and uppercase */
    int fi = 0;
    for (int i = 0; plaintext[i]; i++)
        if (isalpha(plaintext[i])) filtered[fi++] = toupper(plaintext[i]);
    if (fi % 2 != 0) filtered[fi++] = 'X'; /* Padding */
    filtered[fi] = '\0';

    printf("\nFiltered text: %s\n", filtered);

    if (!matrixInverse(key, invKey)) return 1;

    hillTransform(key, filtered, fi, ciphertext);
    hillTransform(invKey, ciphertext, fi, decrypted);

    printf("Key matrix  : [%d %d; %d %d]\n", key[0][0], key[0][1], key[1][0], key[1][1]);
    printf("Ciphertext  : %s\n", ciphertext);
    printf("Decrypted   : %s\n", decrypted);

    return 0;
}
