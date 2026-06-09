/*
 * Playfair Cipher
 * Encrypts plaintext using a 5x5 key matrix.
 * Rules: same row -> shift right, same col -> shift down, otherwise swap cols.
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define SIZE 5

char matrix[SIZE][SIZE];
int used[26];

void buildMatrix(const char *key) {
    int k = 0;
    char temp[100];
    int ti = 0;

    memset(used, 0, sizeof(used));
    used['J' - 'A'] = 1; /* Treat J as I */

    for (int i = 0; key[i]; i++) {
        char c = toupper(key[i]);
        if (!isalpha(c)) continue;
        if (c == 'J') c = 'I';
        if (!used[c - 'A']) {
            used[c - 'A'] = 1;
            temp[ti++] = c;
        }
    }
    for (char c = 'A'; c <= 'Z'; c++) {
        if (!used[c - 'A']) temp[ti++] = c;
    }
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            matrix[i][j] = temp[k++];
}

void printMatrix() {
    printf("Key Matrix:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++)
            printf("%c ", matrix[i][j]);
        printf("\n");
    }
}

void findPos(char c, int *row, int *col) {
    if (c == 'J') c = 'I';
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (matrix[i][j] == c) { *row = i; *col = j; return; }
}

int prepareText(const char *input, char *output) {
    int len = 0;
    char buf[400];
    int bi = 0;

    for (int i = 0; input[i]; i++) {
        if (isalpha(input[i])) {
            char c = toupper(input[i]);
            if (c == 'J') c = 'I';
            buf[bi++] = c;
        }
    }
    buf[bi] = '\0';

    for (int i = 0; i < bi; ) {
        output[len++] = buf[i];
        if (i + 1 < bi && buf[i] == buf[i + 1]) {
            output[len++] = 'X';
            i++;
        } else if (i + 1 < bi) {
            output[len++] = buf[i + 1];
            i += 2;
        } else {
            output[len++] = 'X';
            i++;
        }
    }
    output[len] = '\0';
    return len;
}

void encryptPair(char a, char b, char *ea, char *eb) {
    int r1, c1, r2, c2;
    findPos(a, &r1, &c1);
    findPos(b, &r2, &c2);

    if (r1 == r2) {
        *ea = matrix[r1][(c1 + 1) % SIZE];
        *eb = matrix[r2][(c2 + 1) % SIZE];
    } else if (c1 == c2) {
        *ea = matrix[(r1 + 1) % SIZE][c1];
        *eb = matrix[(r2 + 1) % SIZE][c2];
    } else {
        *ea = matrix[r1][c2];
        *eb = matrix[r2][c1];
    }
}

void decryptPair(char a, char b, char *da, char *db) {
    int r1, c1, r2, c2;
    findPos(a, &r1, &c1);
    findPos(b, &r2, &c2);

    if (r1 == r2) {
        *da = matrix[r1][(c1 + SIZE - 1) % SIZE];
        *db = matrix[r2][(c2 + SIZE - 1) % SIZE];
    } else if (c1 == c2) {
        *da = matrix[(r1 + SIZE - 1) % SIZE][c1];
        *db = matrix[(r2 + SIZE - 1) % SIZE][c2];
    } else {
        *da = matrix[r1][c2];
        *db = matrix[r2][c1];
    }
}

int main() {
    char key[100], plaintext[200], prepared[400], cipher[400], decrypted[400];

    printf("=== Playfair Cipher ===\n");
    printf("Enter key     : ");
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = '\0';

    printf("Enter message : ");
    fgets(plaintext, sizeof(plaintext), stdin);
    plaintext[strcspn(plaintext, "\n")] = '\0';

    buildMatrix(key);
    printMatrix();

    int len = prepareText(plaintext, prepared);
    printf("\nPrepared text : %s\n", prepared);

    for (int i = 0; i < len; i += 2) {
        char ea, eb;
        encryptPair(prepared[i], prepared[i + 1], &ea, &eb);
        cipher[i] = ea;
        cipher[i + 1] = eb;
    }
    cipher[len] = '\0';
    printf("Ciphertext    : %s\n", cipher);

    for (int i = 0; i < len; i += 2) {
        char da, db;
        decryptPair(cipher[i], cipher[i + 1], &da, &db);
        decrypted[i] = da;
        decrypted[i + 1] = db;
    }
    decrypted[len] = '\0';
    printf("Decrypted     : %s\n", decrypted);

    return 0;
}
