#include "../math-utils.h"

int main() {
    string data = hex_to_bytes(b64_to_hex(readAsOneLine("set1/challenge-6.txt").c_str()));

    float min_normalized_dst = 100;
    int candidate_key = -1;

    // Guess the key length using a normalized hamming distance
    for (int KEYSIZE = 2; KEYSIZE < 40; KEYSIZE++) {
        // the more you sample the more likely you are to get the right answer
        float avg = 0;
        int pairs = data.size() / KEYSIZE - 1;

        for (int b = 0; b < pairs; b++) {
            string first = data.substr(KEYSIZE * b, KEYSIZE);
            string second = data.substr(KEYSIZE * (b + 1), KEYSIZE);
            avg += (float)hamming_dist(first, second) / KEYSIZE;
        }
        avg /= pairs;

        if (avg < min_normalized_dst) {
            candidate_key = KEYSIZE;
            min_normalized_dst = avg;
        }
    }
    cout << candidate_key << " is probably the key (normalized dist = " << min_normalized_dst << ")\n";

    vector<string> buckets(candidate_key);

    for (size_t i = 0; i < data.size(); i++) {
        unsigned char c = data[i];
        string& b = buckets[i % candidate_key];
        b += toHex(c >> 4);
        b += toHex(c & 0x0F);
    }

    string key;
    for (string bucket : buckets) {
        auto r = XOR_decrypt(bucket, 0, true);
        key += (unsigned char)r.key;
    }

    cout << "Key : " << key << endl;
    cout << "data: " << hex_to_bytes(short_pad_encrypt(data, key));
    return 0;
}
