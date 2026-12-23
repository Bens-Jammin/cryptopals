#include "../math-utils.h"

int main() {
    // Example from the challenge: single-byte XOR cipher
    const char* cipher = "1b37373331363f78151b7f2b783431333d78397828372d363c78373e783a393b3736";
    XOR_decrypt_result r = XOR_decrypt(cipher);
    cout << "Key: " << r.key << endl;
    cout << "Message: " << r.msg << endl;
    return 0;
}
