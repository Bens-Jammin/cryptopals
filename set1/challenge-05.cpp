#include "../math-utils.h"

int main() {
    vector<string> msgs = {"Burning 'em, if you ain't quick and nimble\nI go crazy when I hear a cymbal"};
    vector<string> expectedCiphers = {
        "0b3637272a2b2e63622c2e69692a23693a2a3c6324202d623d63343c2a26226324272765272a282b2f20430a652e2c652a3124333a653e2b2027630c692b20283165286326302e27282f"
    };

    string key = "ICE";
    int answeridx = 0;
    for (const string& msg : msgs) {
        string cipher = short_pad_encrypt(msg, key);
        cout << "Cipher text:     " << cipher << endl;
        cout << "expected cipher: " << expectedCiphers[answeridx++] << endl;
        cout << (cipher == expectedCiphers[answeridx - 1] ? "MATCH" : "MISMATCH") << endl;
    }
    return 0;
}
