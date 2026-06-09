/*
 * Extended Euclidean Algorithm
 * Finds gcd(a, b) and coefficients x, y such that: a*x + b*y = gcd(a, b)
 * Essential for computing modular inverses used in RSA, Hill cipher, etc.
 */

#include <stdio.h>

/* Returns gcd; sets *x and *y such that a*x + b*y = gcd */
int extGCD(int a, int b, int *x, int *y) {
    if (b == 0) {
        *x = 1; *y = 0;
        return a;
    }
    int x1, y1;
    int g = extGCD(b, a % b, &x1, &y1);
    *x = y1;
    *y = x1 - (a / b) * y1;
    return g;
}

/* Iterative version with trace table */
int extGCD_iterative(int a, int b, int *x, int *y) {
    int old_r = a, r = b;
    int old_s = 1, s = 0;
    int old_t = 0, t = 1;

    printf("\nIterative trace:\n");
    printf("%-6s %-6s %-6s %-6s %-6s %-6s\n", "r", "s", "t", "r'", "s'", "t'");
    printf("-------------------------------------------\n");

    while (r != 0) {
        int q = old_r / r;
        int tmp;

        printf("%-6d %-6d %-6d %-6d %-6d %-6d  (q=%d)\n",
               old_r, old_s, old_t, r, s, t, q);

        tmp = r;   r   = old_r - q * r;   old_r = tmp;
        tmp = s;   s   = old_s - q * s;   old_s = tmp;
        tmp = t;   t   = old_t - q * t;   old_t = tmp;
    }
    *x = old_s;
    *y = old_t;
    return old_r;
}

int modInverse(int a, int m) {
    int x, y;
    int g = extGCD(a, m, &x, &y);
    if (g != 1) return -1; /* Inverse doesn't exist */
    return ((x % m) + m) % m;
}

int main() {
    int a, b;

    printf("=== Extended Euclidean Algorithm ===\n");
    printf("Enter a: "); scanf("%d", &a);
    printf("Enter b: "); scanf("%d", &b);

    int x, y;
    int g = extGCD_iterative(a, b, &x, &y);

    printf("\ngcd(%d, %d) = %d\n", a, b, g);
    printf("Bezout coefficients: x = %d, y = %d\n", x, y);
    printf("Verification: %d*%d + %d*%d = %d\n", a, x, b, y, a * x + b * y);

    /* Modular inverse */
    printf("\n--- Modular Inverse ---\n");
    int inv = modInverse(a, b);
    if (inv != -1)
        printf("Inverse of %d mod %d = %d  (check: %d*%d mod %d = %d)\n",
               a, b, inv, a, inv, b, (a * inv) % b);
    else
        printf("Modular inverse of %d mod %d does not exist (gcd != 1)\n", a, b);

    return 0;
}
