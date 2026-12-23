#include "math-utils.h"
#include <cstring>
#include <ranges>

/// @brief Returns the hex value of a character
int hexVal(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return c - 'a' + 10;
}

/// @brief Converts a value to a hexadecimal character
char toHex(int v) {
    if (v < 10) return '0' + v;
    return 'a' + (v - 10);
}

string hex_to_b64(const char* data) {
    stringstream result;
    for (int i = 0; data[i] != '\0'; i += 3) {
        int val = (hexVal(data[i]) << 0x08)
                + (hexVal(data[i + 1]) << 0x04)
                + (hexVal(data[i + 2]));

        char c1 = *(B64 + (val >> 0x06));
        char c2 = *(B64 + (val & 0x03F));
        result << c1 << c2;
    }
    return result.str();
}

string b64_to_hex(const char* data) {
    stringstream results;
    for (int i = 0; data[i] != '\0'; i += 2) {
        char first = strchr(B64, data[i]) - B64;
        char second = strchr(B64, data[i + 1]) - B64;

        int val = (first << 0x06) + (second & 0x03F);

        char c1 = toHex((val >> 8) & 0x0F);
        char c2 = toHex((val >> 4) & 0x0F);
        char c3 = toHex(val & 0x0F);

        results << c1 << c2 << c3;
    }
    return results.str();
}

string hex_to_bytes(const string& hex) {
    string bytes;
    for (size_t i = 0; i + 1 < hex.length(); i += 2) {
        bytes += (char)((hexVal(hex[i]) << 4) + hexVal(hex[i + 1]));
    }
    return bytes;
}

string XOR(const char* c1, const char* c2) {
    stringstream out;
    for (int i = 0; c1[i] != 0; i++) {
        int a = hexVal(c1[i]);
        int b = hexVal(c2[i]);
        int r = (a ^ b);
        out << toHex(r);
    }
    return out.str();
}

long hamming_dist(char c1, char c2) {
    long dist = 0;

    int x = c1, y = c2;

    for (int i = 0; i < 8; i++) {
        dist += (long)((x & 0x01) ^ (y & 0x01));
        x >>= 1;
        y >>= 1;
    }

    return dist;
}

/// @brief Computes the number of bits that differ between the two strings
long hamming_dist(string s1, string s2) {
    assert(s1.length() == s2.length());

    long distance = 0;
    for (int i = 0; i < (int)s1.length(); i++) {
        distance += hamming_dist(s1[i], s2[i]);
    }
    return distance;
}

vector<string> readLines(string path) {
    vector<string> lines;

    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Failed to open file\n";
        return lines;
    }

    std::string line;
    while (std::getline(file, line)) {
        lines.push_back(line);
    }

    if (file.bad()) {
        std::cerr << "I/O error while reading file\n";
        return lines;
    }

    return lines;
}

/// @brief Reads the contents of a text file as a single string (newlines stripped).
string readAsOneLine(string path) {
    string data;

    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Failed to open file\n";
        return data;
    }

    std::string line;
    while (std::getline(file, line)) {
        data.append(line);
    }

    if (file.bad()) {
        std::cerr << "I/O error while reading file\n";
        return data;
    }

    return data;
}

int score_XOR_decrypt(string text) {
    int score = 0;
    for (int i = 0; i < (int)text.length(); i++) {
        char c = text[i];

        // score against frequency
        if (c == ' ') score += 13;
        else if (c == 'e' || c == 'E') score += 12;
        else if (c == 't' || c == 'T') score += 11;
        else if (c == 'a' || c == 'A') score += 10;
        else if (c == 'o' || c == 'O') score +=  9;
        else if (c == 'i' || c == 'I') score +=  8;
        else if (c == 'n' || c == 'N') score +=  7;
        else if (c == 's' || c == 'S') score +=  6;
        else if (c == 'h' || c == 'H') score +=  5;
        else if (c == 'r' || c == 'R') score +=  4;
        else if (c == 'd' || c == 'D') score +=  3;
        else if (c == 'l' || c == 'L') score +=  2;
        else if (c == 'u' || c == 'U') score +=  1;
    }
    return score;
}

/// @brief Attempt to decrypt a given ciphertext by checking all possible 1-byte keys. Assumes ciphertext was encrypted with an XOR cipher
XOR_decrypt_result XOR_decrypt(const char* text, int current_max_score, bool disable_output) {
    int max = -1;
    int max_score = 0;
    string best_result;

    // try all keys
    for (int v = 0; v < 0xFF; v++) {
        stringstream res;

        for (int i = 0; text[i] != '\0'; i += 2) {
            // hex's are 4 bits, combine them into one byte to compare
            int txt_chars = (hexVal(text[i]) << 0x04) | hexVal(text[i + 1]);
            // cast result to a character
            res << (char)(v ^ txt_chars);
        }

        // update scores
        int score = score_XOR_decrypt(res.str());
        if (score > max_score) {
            max = v;
            max_score = score;
            best_result = res.str();
        }
    }

    erase(best_result, '\n');
    erase(best_result, '\r');
    if (!disable_output && max_score > current_max_score)
        cout << "(current) Lowest score: " << max_score << " with key=" << max << ": " << endl << "'" << best_result << "'" << endl;

    return {max_score, max, best_result};
}

XOR_decrypt_result XOR_decrypt(string text, int current_max_score, bool disable_output) {
    const char* ptr = text.c_str();
    return XOR_decrypt(ptr, current_max_score, disable_output);
}

string XOR_encrypt(char c, char m) {
    int result = (c ^ m);

    int hex1 = result >> 4;
    int hex2 = result & 0x0F;

    string cipher = string{toHex(hex1), toHex(hex2)};
    return cipher;
}

string short_pad_encrypt(string message, string key) {
    stringstream cipher;
    int idx = 0;
    for (char c : message) {
        cipher << XOR_encrypt(key[idx++ % key.length()], c);
    }
    return cipher.str();
}

// ============ Tests ================
void test_hex_to_b64() {
    const char* data = B64_DATA;
    const string answer = string(B64_ANSWER);

    string result = hex_to_b64(data);
    assert(result == answer);
    cout << "test_hex_to_b64 passed" << endl;
}

void test_b64_to_hex() {
    const char* data = B64_TEST_ANSWER;
    const string answer = string(B64_TEST);

    string result = b64_to_hex(data);
    assert(result == answer);
    cout << "test_b64_to_hex passed" << endl;
}

void test_xor() {
    const char* answer = XOR_ANSWER;
    const char* v1 = XOR_DATA1;
    const char* v2 = XOR_DATA2;
    string result = XOR(v1, v2);
    assert(result == answer);
    cout << "test_xor passed" << endl;
}

void test_hamming_distance() {
    const string string1 = "this is a test";
    const string string2 = "wokka wokka!!!";

    long hamming_distance = hamming_dist(string1, string2);
    cout << "hamming distance = " << hamming_distance << endl;
    assert(hamming_distance == 37);
    cout << "test_hamming_distance passed" << endl;
}
