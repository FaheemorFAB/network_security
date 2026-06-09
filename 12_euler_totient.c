/*
 * Euler's Totient Function  φ(n)
 * Counts the number of integers in [1, n] that are coprime with n.
 *
 * Key properties:
 *   φ(1)   = 1
 *   φ(p)   = p-1           (p prime)
 *   φ(p^k) = p^k - p^(k-1)
 *   φ(mn)  = φ(m)*φ(n)     (if gcd(m,n)=1)
 *   φ(n)   = n * Π(1 - 1/p) for all distinct prime factors p of n
 *
 * Application: In RSA, φ(n) = (p-1)(q-1) for n = p*q
 */

#include <stdio.h>

typedef long long ll;

ll gcd(ll a, ll b) { return b == 0 ? a : gcd(b, a % b); }

/* Method 1: Direct count (O(n)) */
ll totient_direct(ll n) {
    ll count = 0;
    for (ll i = 1; i <= n; i++)
        if (gcd(i, n) == 1) count++;
    return count;
}

/* Method 2: Euler's product formula (O(sqrt(n))) */
ll totient_formula(ll n) {
    ll result = n;
    ll temp = n;
    for (ll p = 2; p * p <= temp; p++) {
        if (temp % p == 0) {
            while (temp % p == 0) temp /= p;
            result -= result / p;
        }
    }
    if (temp > 1) result -= result / temp;  /* remaining prime factor */
    return result;
}

/* Print all coprimes */
void printCoprimes(ll n) {
    printf("Integers coprime to %lld: ", n);
    int first = 1;
    for (ll i = 1; i <= n; i++) {
        if (gcd(i, n) == 1) {
            if (!first) printf(", ");
            printf("%lld", i);
            first = 0;
        }
    }
    printf("\n");
}

/* Prime factorization */
void primeFactors(ll n) {
    printf("Prime factorization of %lld: ", n);
    ll temp = n;
    int first = 1;
    for (ll p = 2; p * p <= temp; p++) {
        if (temp % p == 0) {
            int exp = 0;
            while (temp % p == 0) { exp++; temp /= p; }
            if (!first) printf(" * ");
            if (exp > 1) printf("%lld^%d", p, exp);
            else printf("%lld", p);
            first = 0;
        }
    }
    if (temp > 1) { if (!first) printf(" * "); printf("%lld", temp); }
    printf("\n");
}

int main() {
    ll n;

    printf("=== Euler's Totient Function φ(n) ===\n\n");
    printf("Enter n: ");
    scanf("%lld", &n);
    if (n < 1) { printf("n must be >= 1\n"); return 1; }

    primeFactors(n);

    ll phi = totient_formula(n);
    ll phi_direct = totient_direct(n);

    printf("φ(%lld) = %lld  (formula)\n", n, phi);
    printf("φ(%lld) = %lld  (direct count)\n", n, phi_direct);
    printf("Both methods agree: %s\n\n", phi == phi_direct ? "YES" : "NO");

    if (n <= 50) printCoprimes(n);

    /* Show a table for small values */
    printf("\nφ(n) table for n = 1..20:\n");
    printf("%-6s %-10s\n", "n", "φ(n)");
    printf("------------------\n");
    for (ll i = 1; i <= 20; i++)
        printf("%-6lld %-10lld\n", i, totient_formula(i));

    /* RSA application */
    printf("\nRSA application: for p=%lld (prime), φ(p) = p-1 = %lld\n", n, n-1);
    printf("For n=p*q, φ(n)=(p-1)(q-1). Example: p=61,q=53 → φ=%lld\n",
           (ll)(60) * (ll)(52));

    return 0;
}
