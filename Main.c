// TODO 
// Optimize the 2 in the product
// The first number can be ignored
#include <stdio.h>
#include <stdint.h>

int main() {
    unsigned int A[4] = { 2, 3, 5, 7 };
    uint64_t S = 0;
    for (int i = 0; i < 4; i++) {
        S += A[i];
    }
    uint64_t P = 1;
    for (int i = 0; i < 4; i++) {
        P *= A[i];
    }
    unsigned int B[123] = { 0 }; //123 = P-S
    unsigned int n = 0; // Number of non-zero elements in array B
    unsigned int I[4] = { 1, 4, 6, 8 }; // the first values
    unsigned int max = 1000; // maximum value for numbers in B
    
}