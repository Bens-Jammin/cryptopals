#include "math-utils.h"

int main() {
    test_hex_to_b64();
    test_b64_to_hex();
    test_xor();
    test_hamming_distance();
    cout << "All tests passed" << endl;
    return 0;
}
