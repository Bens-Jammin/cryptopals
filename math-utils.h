#pragma once

#include <iostream>
#include <string>
#include <sstream>
#include <cstddef>
#include <cassert>
#include <vector>
#include <fstream>
using namespace std;

// Test data
inline const char* B64_ANSWER = "SSdtIGtpbGxpbmcgeW91ciBicmFpbiBsaWtlIGEgcG9pc29ub3VzIG11c2hyb29t";
inline const char* B64_DATA = "49276d206b696c6c696e6720796f757220627261696e206c696b65206120706f69736f6e6f7573206d757368726f6f6d";
inline const char* B64_TEST = "4d616e";
inline const char* B64_TEST_ANSWER = "TWFu";
inline const char* B64 = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

inline const char* XOR_DATA1 = "1c0111001f010100061a024b53535009181c";
inline const char* XOR_DATA2 = "686974207468652062756c6c277320657965";
inline const char* XOR_ANSWER = "746865206b696420646f6e277420706c6179";
inline const char* XOR_TEST1 = "1c0111";
inline const char* XOR_TEST2 = "686974";
inline const char* XOR_TEST_ANSWER = "746865";

struct XOR_decrypt_result {
    int score;
    int key;
    string msg;
};

int hexVal(char c);
char toHex(int v);
string hex_to_b64(const char* data);
string b64_to_hex(const char* data);
string hex_to_bytes(const string& hex);
string XOR(const char* c1, const char* c2);
long hamming_dist(char c1, char c2);
long hamming_dist(string s1, string s2);

vector<string> readLines(string path);
string readAsOneLine(string path);
int score_XOR_decrypt(string text);
XOR_decrypt_result XOR_decrypt(const char* text, int current_max_score = 0, bool disable_output = false);
XOR_decrypt_result XOR_decrypt(string text, int current_max_score = 0, bool disable_output = false);
string XOR_encrypt(char c, char m);
string short_pad_encrypt(string message, string key);

void test_hex_to_b64();
void test_b64_to_hex();
void test_xor();
void test_hamming_distance();