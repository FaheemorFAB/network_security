/*
 * RSA (Rivest–Shamir–Adleman) Encryption
 * Steps:
 *   1. Choose two primes p, q
 *   2. n = p*q,  phi(n) = (p-1)*(q-1)
 *   3. Choose e: 1 < e < phi(n),  gcd(e, phi(n)) = 1
 *   4. Compute d: d*e ≡ 1 (mod phi(n))
 *   5. Public key: (e, n)   Private key: (d, n)
 *   6. Encrypt: C = M^e mod n
 *   7. Decrypt: M = C^d mod n
 *
 * NOTE: Uses small numbers for educational clarity.
 *       Real RSA uses 2048+ bit keys.
 */

#include <stdio.h>
#include <string.h>

typedef long long ll;

/* GCD */
ll gcd(ll a, ll b) { return b == 0 ? a : gcd(b, a % b); }

/* Extended GCD: returns gcd, sets *x, *y s.t. a*x + b*y = gcd */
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

/* Fast modular exponentiation: base^exp mod mod */
ll modPow(ll base, ll exp, ll mod) {
    ll result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return result;
}

/* Simple primality check */
int isPrime(ll n) {
    if (n < 2) return 0;
    for (ll i = 2; i * i <= n; i++)
        if (n % i == 0) return 0;
    return 1;
}

int main() {
    ll p, q, e;

    printf("=== RSA Encryption/Decryption ===\n\n");
    printf("Enter prime p : "); scanf("%lld", &p);
    printf("Enter prime q : "); scanf("%lld", &q);

    if (!isPrime(p) || !isPrime(q)) {
        printf("Error: p and q must both be prime!\n"); return 1;
    }
    if (p == q) { printf("Error: p and q must be different!\n"); return 1; }

    ll n   = p * q;
    ll phi = (p - 1) * (q - 1);

    printf("\nKey Generation:\n");
    printf("  n   = p * q         = %lld * %lld = %lld\n", p, q, n);
    printf("  phi = (p-1)*(q-1)   = %lld * %lld = %lld\n", p-1, q-1, phi);

    printf("\nEnter public exponent e (must be coprime with %lld): ", phi);
    scanf("%lld", &e);

    if (e <= 1 || e >= phi || gcd(e, phi) != 1) {
        printf("Error: e must satisfy 1 < e < phi(n) and gcd(e, phi) = 1\n");
        return 1;
    }

    ll d = modInverse(e, phi);
    if (d == -1) { printf("Error: modular inverse of e does not exist\n"); return 1; }

    printf("\n--- Keys ---\n");
    printf("  Public  key: (e=%lld, n=%lld)\n", e, n);
    printf("  Private key: (d=%lld, n=%lld)\n", d, n);
    printf("  Verification: e*d mod phi = %lld*%lld mod %lld = %lld\n",
           e, d, phi, (e * d) % phi);

    /* Encrypt/Decrypt a message */
    ll M;
    printf("\nEnter message M (integer, 0 < M < %lld): ", n);
    scanf("%lld", &M);

    if (M <= 0 || M >= n) { printf("Error: Message must be 0 < M < n\n"); return 1; }

    ll C = modPow(M, e, n);
    ll D = modPow(C, d, n);

    printf("\n--- Encryption/Decryption ---\n");
    printf("  Plaintext  M = %lld\n", M);
    printf("  Ciphertext C = M^e mod n = %lld^%lld mod %lld = %lld\n", M, e, n, C);
    printf("  Decrypted  D = C^d mod n = %lld^%lld mod %lld = %lld\n", C, d, n, D);
    printf("\nResult: %s\n", D == M ? "SUCCESS - Decryption matches plaintext!" : "FAIL");

    /* Demonstrate with string (byte by byte) */
    char msg[100];
    printf("\nEnter a short string to encrypt (max 10 chars, each char < n): ");
    getchar();
    fgets(msg, sizeof(msg), stdin);
    msg[strcspn(msg, "\n")] = '\0';

    printf("\nCharacter-by-character RSA:\n");
    printf("%-5s %-8s %-12s %-12s %-5s\n", "Char", "ASCII", "Encrypted", "Decrypted", "OK");
    printf("--------------------------------------------------\n");
    for (int i = 0; msg[i] && i < 10; i++) {
        ll m = (ll)(unsigned char)msg[i];
        if (m >= n) { printf("  [char '%c' >= n=%lld, skip]\n", msg[i], n); continue; }
        ll c = modPow(m, e, n);
        ll dec = modPow(c, d, n);
        printf("%-5c %-8lld %-12lld %-12lld %-5s\n",
               msg[i], m, c, dec, dec == m ? "YES" : "NO");
    }

    return 0;
}
