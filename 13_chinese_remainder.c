/*
 * Chinese Remainder Theorem (CRT)
 * Solves a system of simultaneous congruences:
 *   x ≡ a1 (mod m1)
 *   x ≡ a2 (mod m2)
 *   ...
 *   x ≡ ak (mod mk)
 *
 * Conditions: m1, m2, ..., mk must be pairwise coprime (gcd(mi, mj) = 1 for i≠j)
 *
 * Solution:
 *   M  = m1 * m2 * ... * mk
 *   Mi = M / mi
 *   yi = Mi^(-1) mod mi  (modular inverse)
 *   x  = (Σ ai * Mi * yi) mod M
 *
 * Application: Used in RSA to speed up decryption.
 */

#include <stdio.h>

typedef long long ll;

ll gcd(ll a, ll b) { return b == 0 ? a : gcd(b, a % b); }

/* Extended GCD: returns gcd, sets *x, *y */
ll extGCD(ll a, ll b, ll *x, ll *y) {
    if (b == 0) { *x = 1; *y = 0; return a; }
    ll x1, y1;
    ll g = extGCD(b, a % b, &x1, &y1);
    *x = y1;
    *y = x1 - (a / b) * y1;
    return g;
}

/* Modular inverse of a mod m */
ll modInverse(ll a, ll m) {
    ll x, y;
    ll g = extGCD(a, m, &x, &y);
    if (g != 1) return -1;
    return ((x % m) + m) % m;
}

/* Solve system of congruences using CRT */
ll crt(ll *a, ll *m, int n) {
    ll M = 1;
    for (int i = 0; i < n; i++) M *= m[i];

    printf("\nCRT Solution Steps:\n");
    printf("  M = ");
    for (int i = 0; i < n; i++) { if (i) printf(" * "); printf("%lld", m[i]); }
    printf(" = %lld\n\n", M);

    ll x = 0;
    for (int i = 0; i < n; i++) {
        ll Mi = M / m[i];
        ll yi = modInverse(Mi, m[i]);
        ll term = a[i] * Mi * yi;

        printf("  i=%d: a=%lld, m=%lld, Mi=M/m=%lld, yi=Mi^-1 mod m=%lld\n",
               i+1, a[i], m[i], Mi, yi);
        printf("        term = a*Mi*yi = %lld * %lld * %lld = %lld\n",
               a[i], Mi, yi, term);

        x = (x + term) % M;
    }

    printf("\n  x = (%lld) mod %lld\n", x, M);
    return (x % M + M) % M;
}

/* Verify solution */
void verify(ll x, ll *a, ll *m, int n) {
    printf("\nVerification:\n");
    int ok = 1;
    for (int i = 0; i < n; i++) {
        ll rem = x % m[i];
        printf("  x mod %lld = %lld  (expected %lld)  %s\n",
               m[i], rem, a[i], rem == a[i] ? "✓" : "✗");
        if (rem != a[i]) ok = 0;
    }
    printf("\n%s\n", ok ? "All congruences satisfied!" : "VERIFICATION FAILED");
}

int main() {
    int n;

    printf("=== Chinese Remainder Theorem ===\n\n");
    printf("Enter number of congruences: ");
    scanf("%d", &n);
    if (n < 2 || n > 10) { printf("n must be 2-10\n"); return 1; }

    ll a[10], m[10];
    for (int i = 0; i < n; i++) {
        printf("Enter a%d and m%d for x ≡ a (mod m): ", i+1, i+1);
        scanf("%lld %lld", &a[i], &m[i]);
        if (m[i] <= 0) { printf("Moduli must be positive\n"); return 1; }
    }

    /* Check pairwise coprimality */
    printf("\nChecking pairwise coprimality:\n");
    int valid = 1;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            ll g = gcd(m[i], m[j]);
            printf("  gcd(m%d=%lld, m%d=%lld) = %lld %s\n",
                   i+1, m[i], j+1, m[j], g, g == 1 ? "✓" : "✗ (NOT COPRIME!)");
            if (g != 1) valid = 0;
        }
    }
    if (!valid) { printf("Error: Moduli must be pairwise coprime!\n"); return 1; }

    printf("\nSystem of congruences:\n");
    for (int i = 0; i < n; i++)
        printf("  x ≡ %lld (mod %lld)\n", a[i], m[i]);

    ll x = crt(a, m, n);
    printf("\nSmallest positive solution: x = %lld\n", x);

    verify(x, a, m, n);

    /* Example demonstrating RSA-CRT speedup */
    printf("\n--- RSA-CRT Example ---\n");
    printf("In RSA: to compute M = C^d mod n where n=p*q:\n");
    printf("  Instead of one big modular exp, use CRT with p and q separately.\n");
    printf("  dp = d mod (p-1),  dq = d mod (q-1)\n");
    printf("  Mp = C^dp mod p,   Mq = C^dq mod q\n");
    printf("  Then combine with CRT → ~4x speedup!\n");

    return 0;
}
