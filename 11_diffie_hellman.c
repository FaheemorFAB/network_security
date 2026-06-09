/*
 * Diffie-Hellman Key Exchange
 * Allows two parties (Alice and Bob) to agree on a shared secret
 * over an insecure channel without ever transmitting the secret itself.
 *
 * Steps:
 *   1. Agree on public prime p and generator g
 *   2. Alice picks private key a, computes A = g^a mod p  → sends A
 *   3. Bob   picks private key b, computes B = g^b mod p  → sends B
 *   4. Alice computes shared key: K = B^a mod p
 *   5. Bob   computes shared key: K = A^b mod p
 *   Both arrive at the same K = g^(a*b) mod p
 */

#include <stdio.h>

typedef long long ll;

/* Fast modular exponentiation */
ll modPow(ll base, ll exp, ll mod) {
    ll result = 1;
    base %= mod;
    if (base < 0) base += mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return result;
}

/* Simple primality test */
int isPrime(ll n) {
    if (n < 2) return 0;
    for (ll i = 2; i * i <= n; i++)
        if (n % i == 0) return 0;
    return 1;
}

/* Check if g is a primitive root mod p (simplified check) */
int isPrimitiveRoot(ll g, ll p) {
    /* For a prime p, g is a primitive root if g^((p-1)/q) != 1 mod p
       for all prime factors q of (p-1). Here we do a simplified check. */
    if (g <= 1 || g >= p) return 0;
    ll order = 1;
    ll val = g % p;
    while (val != 1) { val = val * g % p; order++; if (order > p) return 0; }
    return order == p - 1;
}

int main() {
    ll p, g, a, b;

    printf("=== Diffie-Hellman Key Exchange ===\n\n");

    /* Public parameters */
    printf("--- Public Parameters ---\n");
    printf("Enter prime p (e.g. 23, 97, 257): ");
    scanf("%lld", &p);
    if (!isPrime(p)) { printf("Error: p must be prime!\n"); return 1; }

    printf("Enter generator g (e.g. 5 for p=23): ");
    scanf("%lld", &g);
    if (g <= 1 || g >= p) { printf("Error: g must satisfy 1 < g < p\n"); return 1; }

    printf("\n--- Private Keys (kept secret) ---\n");
    printf("Enter Alice's private key a (1 < a < %lld): ", p-1);
    scanf("%lld", &a);
    printf("Enter Bob's   private key b (1 < b < %lld): ", p-1);
    scanf("%lld", &b);

    if (a <= 1 || a >= p-1 || b <= 1 || b >= p-1) {
        printf("Error: private keys must be in range (1, p-1)\n"); return 1;
    }

    /* Public key exchange */
    ll A = modPow(g, a, p);   /* Alice's public key */
    ll B = modPow(g, b, p);   /* Bob's public key   */

    printf("\n--- Public Key Exchange (sent over network) ---\n");
    printf("Alice sends A = g^a mod p = %lld^%lld mod %lld = %lld\n", g, a, p, A);
    printf("Bob   sends B = g^b mod p = %lld^%lld mod %lld = %lld\n", g, b, p, B);

    /* Shared secret computation */
    ll Ka = modPow(B, a, p);  /* Alice computes shared key */
    ll Kb = modPow(A, b, p);  /* Bob computes shared key   */

    printf("\n--- Shared Secret Computation ---\n");
    printf("Alice computes K = B^a mod p = %lld^%lld mod %lld = %lld\n", B, a, p, Ka);
    printf("Bob   computes K = A^b mod p = %lld^%lld mod %lld = %lld\n", A, b, p, Kb);

    printf("\n--- Result ---\n");
    if (Ka == Kb) {
        printf("Shared Secret K = %lld  ✓ (Alice and Bob agree!)\n", Ka);
        printf("An eavesdropper sees only: p=%lld, g=%lld, A=%lld, B=%lld\n", p, g, A, B);
        printf("They would need to solve the Discrete Logarithm Problem to find K.\n");
    } else {
        printf("ERROR: Shared secrets do not match!\n");
    }

    /* Show the math identity */
    ll direct = modPow(g, a * b % (p-1), p);
    printf("\nVerification: g^(a*b) mod p = %lld^(%lld*%lld) mod %lld = %lld\n",
           g, a, b, p, direct);

    return 0;
}
