/*
 * RC4 (Rivest Cipher 4) - Stream Cipher
 * Uses a variable-length key (1-256 bytes) to generate a keystream
 * that is XORed with plaintext to produce ciphertext (and vice versa).
 *
 * NOTE: For educational/lab use only. RC4 is deprecated for production use.
 */

#include <stdio.h>
#include <string.h>
#include <stdint.h>

typedef unsigned char u8;

typedef struct {
    u8 S[256];
    int i, j;
} RC4_CTX;

/* Key Scheduling Algorithm (KSA) */
void rc4_init(RC4_CTX *ctx, const u8 *key, int keylen) {
    int i, j = 0;
    for (i = 0; i < 256; i++) ctx->S[i] = (u8)i;

    printf("KSA - Initial S-Box (first 16 bytes): ");
    for (i = 0; i < 16; i++) printf("%02X ", ctx->S[i]);
    printf("...\n");

    for (i = 0; i < 256; i++) {
        j = (j + ctx->S[i] + key[i % keylen]) % 256;
        u8 tmp = ctx->S[i]; ctx->S[i] = ctx->S[j]; ctx->S[j] = tmp;
    }
    ctx->i = 0; ctx->j = 0;

    printf("KSA - Permuted S-Box (first 16 bytes): ");
    for (i = 0; i < 16; i++) printf("%02X ", ctx->S[i]);
    printf("...\n\n");
}

/* Pseudo-Random Generation Algorithm (PRGA) - generates one keystream byte */
u8 rc4_byte(RC4_CTX *ctx) {
    ctx->i = (ctx->i + 1) % 256;
    ctx->j = (ctx->j + ctx->S[ctx->i]) % 256;
    u8 tmp = ctx->S[ctx->i];
    ctx->S[ctx->i] = ctx->S[ctx->j];
    ctx->S[ctx->j] = tmp;
    return ctx->S[(ctx->S[ctx->i] + ctx->S[ctx->j]) % 256];
}

/* Encrypt or decrypt (XOR is symmetric) */
void rc4_process(RC4_CTX *ctx, const u8 *input, u8 *output, int len) {
    for (int k = 0; k < len; k++)
        output[k] = input[k] ^ rc4_byte(ctx);
}

void printHex(const char *label, const u8 *data, int len) {
    printf("%-14s: ", label);
    for (int i = 0; i < len; i++) printf("%02X ", data[i]);
    printf("\n");
}

void printStr(const char *label, const u8 *data, int len) {
    printf("%-14s: ", label);
    for (int i = 0; i < len; i++) printf("%c", data[i]);
    printf("\n");
}

int main() {
    u8 key[256], plaintext[500], ciphertext[500], decrypted[500];
    int keylen, textlen;
    char kbuf[256], tbuf[500];

    printf("=== RC4 Stream Cipher ===\n\n");
    printf("Enter key      : ");
    fgets(kbuf, sizeof(kbuf), stdin);
    kbuf[strcspn(kbuf, "\n")] = '\0';
    keylen = strlen(kbuf);
    memcpy(key, kbuf, keylen);

    printf("Enter plaintext: ");
    fgets(tbuf, sizeof(tbuf), stdin);
    tbuf[strcspn(tbuf, "\n")] = '\0';
    textlen = strlen(tbuf);
    memcpy(plaintext, tbuf, textlen);

    /* Encryption */
    RC4_CTX enc_ctx;
    rc4_init(&enc_ctx, key, keylen);
    rc4_process(&enc_ctx, plaintext, ciphertext, textlen);

    /* Decryption (reinitialize with same key) */
    RC4_CTX dec_ctx;
    rc4_init(&dec_ctx, key, keylen);
    rc4_process(&dec_ctx, ciphertext, decrypted, textlen);
    decrypted[textlen] = '\0';

    printStr("Plaintext",  plaintext,  textlen);
    printHex("Key (hex)",  key,        keylen);
    printHex("Ciphertext", ciphertext, textlen);
    printHex("Decrypted",  decrypted,  textlen);
    printStr("Decrypted",  decrypted,  textlen);

    return 0;
}
