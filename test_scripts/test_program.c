/*
 * Simple test program for MICA
 * Performs various operations to test different analysis types
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Fibonacci - tests recursion and function calls
long long fibonacci(int n) {
    if (n <= 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// Memory intensive - tests memfootprint and memstackdist
void memory_test(int size) {
    int *arr = (int *)malloc(size * sizeof(int));
    if (!arr) return;
    
    // Sequential access
    for (int i = 0; i < size; i++) {
        arr[i] = i * 2;
    }
    
    // Random access for cache behavior
    for (int i = 0; i < size / 2; i++) {
        int idx = rand() % size;
        arr[idx] = arr[idx] + 1;
    }
    
    free(arr);
}

// Compute intensive - tests ILP
long long compute_test(int iterations) {
    long long sum = 0;
    for (int i = 0; i < iterations; i++) {
        sum += i * i;
        sum -= i / 2;
        sum *= (i % 3 + 1);
        sum /= (i % 5 + 1);
    }
    return sum;
}

// String operations - tests string instructions
void string_test(int count) {
    char *src = "The quick brown fox jumps over the lazy dog";
    char *dst = (char *)malloc(strlen(src) + 1);
    
    for (int i = 0; i < count; i++) {
        strcpy(dst, src);
        strcat(dst, " - test");
        // Prevent optimization
        if (dst[0] == '\0') printf("%s", dst);
    }
    
    free(dst);
}

// Floating point test
void float_test(int iterations) {
    double a = 1.0, b = 2.0, c = 3.0;
    for (int i = 0; i < iterations; i++) {
        a = a * b + c;
        b = b * a - c;
        c = c * a + b;
        // Prevent optimization
        if (a > 1e20) a = 1.0;
    }
}

// Branch intensive - tests PPM predictor
int branch_test(int threshold) {
    int count = 0;
    for (int i = 0; i < 100000; i++) {
        // Mix of predictable and unpredictable branches
        if (i % 3 == 0) {
            count++;
        } else if (i % 7 == 0) {
            count--;
        } else if (i < threshold) {
            count += 2;
        } else {
            count -= 2;
        }
    }
    return count;
}

// Register pressure test - tests REG analysis
void register_test() {
    int a, b, c, d, e, f, g, h;
    a = b = c = d = e = f = g = h = 1;
    
    for (int i = 0; i < 10000; i++) {
        a = a + b;
        b = b + c;
        c = c + d;
        d = d + e;
        e = e + f;
        f = f + g;
        g = g + h;
        h = h + a;
        
        // Chain dependencies
        a = b + c;
        b = c + d;
        c = d + e;
        d = e + f;
        e = f + g;
        f = g + h;
        g = h + a;
        h = a + b;
    }
}

int main(int argc, char *argv[]) {
    printf("===========================================\n");
    printf("MICA Test Program\n");
    printf("===========================================\n\n");
    
    // Basic info
    printf("Test program running with PID: %d\n", getpid());
    printf("argc=%d\n", argc);
    for (int i = 0; i < argc; i++) {
        printf("argv[%d]=%s\n", i, argv[i]);
    }
    printf("\n");
    
    // Run various tests
    printf("[1] Fibonacci test (recursion)...\n");
    long long fib = fibonacci(20);
    printf("    fib(20) = %lld\n\n", fib);
    
    printf("[2] Memory test (footprint & stack distance)...\n");
    memory_test(10000);
    memory_test(50000);
    memory_test(100000);
    printf("    Done\n\n");
    
    printf("[3] Compute test (ILP)...\n");
    long long sum = compute_test(50000);
    printf("    Result = %lld\n\n", sum);
    
    printf("[4] String operations test...\n");
    string_test(1000);
    printf("    Done\n\n");
    
    printf("[5] Floating point test...\n");
    float_test(10000);
    printf("    Done\n\n");
    
    printf("[6] Branch prediction test...\n");
    int branches = branch_test(50000);
    printf("    Branch count = %d\n\n", branches);
    
    printf("[7] Register pressure test...\n");
    register_test();
    printf("    Done\n\n");
    
    printf("===========================================\n");
    printf("All tests completed!\n");
    printf("===========================================\n");
    
    return 0;
}
