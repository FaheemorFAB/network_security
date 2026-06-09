/*
 * Euclidean Algorithm
 * Computes the Greatest Common Divisor (GCD) of two integers.
 * Based on: gcd(a, b) = gcd(b, a mod b), with gcd(a, 0) = a
 */

#include <stdio.h>

/* Recursive GCD */
int gcd_recursive(int a, int b) {
    if (b == 0) return a;
    return gcd_recursive(b, a % b);
}

/* Iterative GCD with step-by-step trace */
int gcd_iterative(int a, int b) {
    printf("\nStep-by-step trace:\n");
    printf("%-10s %-10s %-10s\n", "a", "b", "a mod b");
    printf("--------------------------------\n");
    while (b != 0) {
        int rem = a % b;
        printf("%-10d %-10d %-10d\n", a, b, rem);
        a = b;
        b = rem;
    }
    return a;
}

int main() {
    int a, b;

    printf("=== Euclidean Algorithm (GCD) ===\n");
    printf("Enter first number  (a): ");
    scanf("%d", &a);
    printf("Enter second number (b): ");
    scanf("%d", &b);

    if (a < 0) a = -a;
    if (b < 0) b = -b;

    int result = gcd_iterative(a, b);
    printf("\ngcd(%d, %d) = %d\n", a, b, result);

    /* Verify with recursive */
    printf("Recursive check    = %d\n", gcd_recursive(a, b));

    /* LCM */
    if (result != 0)
        printf("lcm(%d, %d) = %d\n", a, b, (a / result) * b);

    return 0;
}
