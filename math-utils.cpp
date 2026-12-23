#include "math-utils.h"
#include <cstring>

/// @brief Returns the hex value of a character
int hexVal(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return c - 'a' + 10;
}

/// @brief Converts a value to a hexadecimal character
char toHex(int v) {
    if (v < 10) return '0' + v;
    return 'a' + (v-10);
}


string hex_to_b64(const char* data) {
    stringstream result;
    for (int i=0; data[i]!='\0';i+=3) {
        int val = (hexVal(data[i]  ) << 0x08)
                + (hexVal(data[i+1]) << 0x04)
                + (hexVal(data[i+2]));

        char c1 = *(B64 + (val >> 0x06));
        char c2 = *(B64 + (val & 0x03F)) ;
        result << c1 << c2;
    }
    return result.str();
}

string b64_to_hex(const char* data) {
    stringstream results;
    for (int i=0; data[i]!='\0';i+=2) {
        char first =  strchr(B64, data[ i ]) - B64;
        char second = strchr(B64, data[i+1]) - B64;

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
        bytes += (char) (hexVal(hex[i]) << 4) + hexVal(hex[i+1]);
    }
    return bytes;
}


string XOR(const char* c1, const char* c2) {
    stringstream out;
    for (int i=0; c1[i]!=0;i++) {
        int a = hexVal(c1[i]);
        int b = hexVal(c2[i]);
        int r = (a ^ b);
        out << toHex(r);
    }
    return out.str();
}


long hamming_dist(char c1, char c2) {
    long dist = 0;
    
    int x = c1, y=c2;

    for(int i=0;i<8;i++) {
        dist += (long) ((x & 0x01) ^ (y & 0x01));
        x >>= 1;
        y >>= 1;
        // cout << x << y << " " << dist << endl;
    }

    return dist;
}

/// @brief Computes the number of bits that differ between the two strings
long hamming_dist(string s1, string s2) {
    assert(s1.length() == s2.length());

    long distance = 0;
    for (int i=0; i<s1.length();i++) {
        distance += hamming_dist(s1[i], s2[i]);
    }
    return distance;
} 



// ============ Tests ================
void test_hex_to_b64() {
    const char* data = B64_DATA;
    const string answer = string(B64_ANSWER);

    string result = hex_to_b64(data);
    assert(result == answer);
}

void test_b64_to_hex() {
    const char* data = B64_TEST_ANSWER;
    const string answer = string(B64_TEST);

    string result = b64_to_hex(data);
    assert(result == answer);
    cout << "test_b64_to_hex passes" << endl;
}


void test_xor() {
    const char* answer = XOR_ANSWER; 
    const char* v1 = XOR_DATA1; // XOR_DATA1;
    const char* v2 = XOR_DATA2; // XOR_DATA2;
    string result = XOR(v1, v2);
    assert(result == answer);
}

void test_hamming_distance() {
    const string string1 = "this is a test";
    const string string2 = "wokka wokka!!!";

    long hamming_distance = hamming_dist(string1, string2);
    cout << "hamming distance = " << hamming_distance << endl;
    assert(hamming_distance == 37);
}