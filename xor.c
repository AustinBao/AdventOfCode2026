#include <stdio.h>
#include <time.h>
#include <stdlib.h>

// a ^ b ^ b == a

int two_temp_replace() {
    int a = 11;
    int b = 4;

    int x = a;
    int y = b;
    printf("%d %d\n", a , b);
    a = y;
    b = x;
    printf("%d %d\n", a, b);
    return 0;
}

int one_temp_replace() {
    int a = 2;
    int b = 4;

    int t = a;
    printf("%d %d\n", a , b);
    a = b;
    b = t;
    printf("%d %d\n", a, b);
    return 0;
}

int replace() {
    int a = 10;
    int b = 67;

    printf("%d %d\n", a , b);
    a ^= b; // a = 10^67
    b ^= a; // b = 67^10^67 = 10 (XOR is commutative. hence b=10)
    a ^= b; // a = 10^67^10 = 67
    printf("%d %d\n", a, b);
    return 0;
}

void generate_rand_num() {
    srand(time(0));
    int dup = rand() % 100 + 1;
    for (int i = 1; i <= 100; i++) {
        if (i == dup) {
            printf("%d\n", i);
        }
        printf("%d\n", i);
    }
}

int nums[] = {33, 38, 84, 98, 54, 69, 81, 58, 8, 95, 56, 15, 100, 72, 52, 21, 20, 45, 43, 94, 71, 41, 23, 91, 64, 32, 60, 42, 1, 82, 35, 10, 96, 79, 67, 37, 2, 57, 97, 14, 83, 47, 89, 59, 88, 74, 36, 16, 12, 30, 6, 90, 50, 86, 27, 87, 55, 68, 99, 63, 19, 31, 9, 75, 61, 48, 7, 65, 80, 4, 3, 70, 79, 92, 29, 28, 73, 85, 17, 25, 77, 46, 34, 26, 11, 13, 93, 76, 40, 62, 18, 78, 49, 66, 51, 22, 39, 53, 24, 5, 44};

int main() {
    // two_temp_replace();
    // one_temp_replace();
    // replace();
    // generate_rand_num();
    
    int x = 0;
    for (int i = 1; i <= 100; ++i) {
        x ^= i;  // x = 1^2^3... 
    }

    size_t len = sizeof(nums)/sizeof(int);

    for (int i = 0; i <= len; ++i) {
        x ^= nums[i];  // x = 0^y after everything. 0 ^ a = a hence x = y.
    }
    printf("%d\n", x);
    return 0;
}