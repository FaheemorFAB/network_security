/*
 * Fermat's Little Theorem & Fermat's Primality Test
 *
 * Fermat's Little Theorem:
 *   If p is prime and gcd(a, p) = 1, then:
 *       a^(p-1) ≡ 1 (mod p)
 *   Equivalently:
 *       a^p ≡ a (mod p)
 *
 * Applications:
 *   1. Fermat Primality Test: if a^(n-1) ≢ 1 (mod n) for some a,
 *      then n is definitely composite.
 *   2. Computing modular inverses: a^(-1) ≡ a^(p-2) (mod p)
 *   3. Foundation for RSA, Diffie-Hellman, and other crypto systems.
 *
 * NOTE: Carmichael numbers (e.g. 561, 1105) pass Fermat test but are
 *       composite — the Miller-Rabin test handles these.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef long long ll;
typedef unsigned long long ull;

/* Fast modular exponentiation */
ll modPow(ll base, ll exp, ll mod) {
    ll result = 1;
    base %= mod;
    if (base < 0) base += mod;
    while (exp > 0) {
        if (exp & 1) result = (__int128)result * base % mod;
        base = (__int128)base * base % mod;
        exp >>= 1;
    }
    return result;
}

ll gcd(ll a, ll b) { return b == 0 ? a : gcd(b, a % b); }

/* Deterministic primality (trial division) for reference */
int isPrime_trial(ll n) {
    if (n < 2) return 0;
    if (n == 2) return 1;
    if (n % 2 == 0) return 0;
    for (ll i = 3; i * i <= n; i += 2)
        if (n % i == 0) return 0;
    return 1;
}

/* Single Fermat test with base a */
int fermatTest_single(ll n, ll a) {
    if (gcd(a, n) != 1) return 0; /* a is a factor of n */
    return modPow(a, n - 1, n) == 1;
}

/* Fermat primality test with k random bases */
int fermatPrimality(ll n, int k) {
    if (n < 2) return 0;
    if (n == 2 || n == 3) return 1;
    if (n % 2 == 0) return 0;

    srand((unsigned int)time(NULL));
    for (int i = 0; i < k; i++) {
        ll a = 2 + rand() % (n - 3);
        if (!fermatTest_single(n, a)) return 0; /* definitely composite */
    }
    return 1; /* probably prime */
}

/* Modular inverse via Fermat (only for prime p) */
ll fermatInverse(ll a, ll p) {
    /* a^(-1) mod p = a^(p-2) mod p, valid when p is prime */
    return modPow(a, p - 2, p);
}

/* Show theorem verification for a range of bases */
void demonstrateTheorem(ll p) {
    printf("\nFermat's Little Theorem verification for p = %lld:\n", p);
    printf("  (checking a^(p-1) mod p for various a)\n");
    printf("  %-6s %-20s %-10s\n", "a", "a^(p-1) mod p", "= 1?");
    printf("  ----------------------------------------\n");
    for (ll a = 2; a <= 10 && a < p; a++) {
        if (gcd(a, p) != 1) continue;
        ll result = modPow(a, p - 1, p);
        printf("  %-6lld %-20lld %-10s\n", a, result, result == 1 ? "YES ✓" : "NO ✗");
    }
}

int main() {
    ll n;

    printf("=== Fermat's Little Theorem & Primality Test ===\n\n");

    /* Part 1: Theorem demonstration */
    printf("--- Part 1: Theorem Demonstration ---\n");
    printf("Fermat's Little Theorem: If p is prime and gcd(a,p)=1, then a^(p-1) ≡ 1 (mod p)\n");

    demonstrateTheorem(7);
    demonstrateTheorem(13);

    /* Composite example */
    printf("\nFor composite n=9 (NOT prime):\n");
    printf("  %-6s %-20s %-10s\n", "a", "a^(n-1) mod n", "= 1?");
    printf("  ----------------------------------------\n");
    for (ll a = 2; a <= 8; a++) {
        if (gcd(a, 9) != 1) { printf("  %-6lld (gcd(%lld,9)=%lld, skip)\n", a, a, gcd(a,9)); continue; }
        ll r = modPow(a, 8, 9);
        printf("  %-6lld %-20lld %-10s\n", a, r, r==1 ? "YES" : "NO (not prime!)");
    }

    /* Part 2: Primality test */
    printf("\n--- Part 2: Fermat Primality Test ---\n");
    printf("Enter a number to test for primality: ");
    scanf("%lld", &n);

    if (n < 2) { printf("Must be >= 2\n"); return 1; }

    int k = 10; /* number of test rounds */
    int fermat = fermatPrimality(n, k);
    int actual = isPrime_trial(n);

    printf("\nFermat test (%d rounds): %s\n", k, fermat ? "PROBABLY PRIME" : "COMPOSITE");
    printf("Trial division (exact): %s\n", actual ? "PRIME" : "COMPOSITE");

    if (fermat && !actual)
        printf("** Pseudoprime detected (passes Fermat but is composite)! **\n");
    else if (fermat == actual)
        printf("Both methods agree. ✓\n");

    /* Part 3: Modular inverse using Fermat */
    printf("\n--- Part 3: Modular Inverse via Fermat ---\n");
    ll p, a;
    printf("Enter prime p: "); scanf("%lld", &p);
    printf("Enter a (find a^-1 mod p): "); scanf("%lld", &a);

    if (!isPrime_trial(p)) { printf("p must be prime for Fermat inverse!\n"); return 1; }
    if (gcd(a, p) != 1)    { printf("gcd(a,p) must be 1!\n"); return 1; }

    ll inv = fermatInverse(a, p);
    printf("a^(-1) mod p = a^(p-2) mod p = %lld^%lld mod %lld = %lld\n", a, p-2, p, inv);
    printf("Verification: a * a^(-1) mod p = %lld * %lld mod %lld = %lld %s\n",
           a, inv, p, (a * inv) % p, (a * inv) % p == 1 ? "✓" : "✗");

    /* Part 4: Known Carmichael numbers */
    printf("\n--- Part 4: Carmichael Numbers (Fermat Pseudoprimes) ---\n");
    printf("These composite numbers pass all Fermat tests:\n");
    ll carmichael[] = {561, 1105, 1729, 2465, 2821};
    int clen = 5;
    printf("%-8s %-20s %-12s\n", "n", "Fermat(10 rounds)", "Actually");
    printf("------------------------------------------\n");
    for (int i = 0; i < clen; i++) {
        ll cn = carmichael[i];
        printf("%-8lld %-20s %-12s\n", cn,
               fermatPrimality(cn, 10) ? "PROBABLY PRIME" : "COMPOSITE",
               isPrime_trial(cn) ? "PRIME" : "COMPOSITE");
    }
    printf("Use Miller-Rabin test to correctly identify Carmichael numbers.\n");

    return 0;
}
