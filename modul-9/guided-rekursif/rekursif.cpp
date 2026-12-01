#include "rekursif.h"

int pangkat_2(int x) {
    if (x == 0) {
        return 1; // Base case: any number to the power of 0 is 1
    } else {
        return 2 * pangkat_2(x - 1); // Recursive case: multiply by 2 and call the function with x-1
    }
}
