#include "math-utils.h"
#include <fstream>
#include <vector>
#include <iostream>
#include <ranges>
#include <openssl/evp.h>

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

    // Distinguish EOF from a read error
    if (file.bad()) {
        std::cerr << "I/O error while reading file\n";
        return lines;
    }

    return lines;
}

/// @brief Reads the contents of a text files as a massive string
/// @param path the path to the file
/// @return the contents of the file as one string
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

    // Distinguish EOF from a read error
    if (file.bad()) {
        std::cerr << "I/O error while reading file\n";
        return data;
    }

    return data;
}


struct XOR_decrypt_result {
    int score;
    int key;
    string msg;
};

int score_XOR_decrypt(string text) {
    int score =0;
    for (int i=0; i<text.length();i++) {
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
/// @param text the ciphertext
/// @param current_max_score (optional) does not print the best key option if you've found a better key
/// @param disable_output (optional) disable the output
/// @return the score, the key used, and the message text
XOR_decrypt_result XOR_decrypt(const char* text, int current_max_score=0, bool disable_output=false) {
    int max = -1;
    int max_score = 0;
    string best_result; 

    // try all keys
    for(int v=0; v<0xFF; v++) {
        stringstream res;

        for(int i=0; text[i]!='\0';i+=2){
            // hex's are 4 bits, combine them into one byte to compare
            int txt_chars = (hexVal(text[i]) << 0x04) | hexVal(text[i+1]);
            // cast result to a character
            res << (char)( v ^ txt_chars );
        }

        // update scores
        int score =  score_XOR_decrypt(res.str());
        if (score > max_score) {
            max = v;
            max_score = score;
            best_result = res.str();
        }
    }

    erase(best_result, '\n');
    erase(best_result, '\r');
    if (!disable_output && max_score > current_max_score)
        cout << "(current) Lowest score: " << max_score << " with key="<< max << ": "<< endl << "'" << best_result << "'" << endl;
    
    return {score: max_score, key: max, msg: best_result};
}


/// @brief Attempt to decrypt a given ciphertext by checking all possible 1-byte keys. Assumes ciphertext was encrypted with an XOR cipher
/// @param text the ciphertext
/// @param current_max_score (optional) does not print the best key option if you've found a better key
/// @param disable_output (optional) disable the output
/// @return the score, the key used, and the message text
XOR_decrypt_result XOR_decrypt(string text, int current_max_score=0, bool disable_output=false) {
    const char* ptr = text.c_str();
    return XOR_decrypt(ptr, current_max_score, disable_output);
}



string XOR_encrypt(char c, char m) {
    int result = (c ^ m);

    int hex1 = result >> 4;
    int hex2 = result & 0x0F;

    string cipher = string{toHex(hex1),toHex(hex2)}; 
    return cipher;
}



void solve_challenge_4() {
    std::ifstream file("challenge-4.txt");
    if (!file.is_open()) {
        std::cerr << "Failed to open file\n";
        return;
    }

    std::string line;
    int line_number = 0;

    int high_score = 0;
    int key =0;
    string message; 

    while (std::getline(file, line)) {
        ++line_number;
        XOR_decrypt_result r = XOR_decrypt(line, high_score);
        int score = r.score;
        if (score > high_score) {
            high_score = score;
            message = r.msg;
            key = r.key;
        }
    }
    cout << "line number " << line_number << " with key=" << key <<":"<< endl << message<<endl;

    // Distinguish EOF from a read error
    if (file.bad()) {
        std::cerr << "I/O error while reading file\n";
        return;
    }
}


string short_pad_encrypt(string message, string key) {
    stringstream cipher;
    int idx=0;
    for (char c : message){
        cipher << XOR_encrypt(key[idx++ % key.length()], c);
    }
    return cipher.str();
}

void solve_challenge_5() {
    vector<string> msgs = {"Burning 'em, if you ain't quick and nimble\nI go crazy when I hear a cymbal"};
    vector<string> expectedCiphers = {
        "0b3637272a2b2e63622c2e69692a23693a2a3c6324202d623d63343c2a26226324272765272a282b2f20430a652e2c652a3124333a653e2b2027630c692b20283165286326302e27282f"
    };

    char* keys = "ICE";
    int idx = 0;
    int answeridx = 0;
    for (string msg: msgs) {
        cout << "Cipher text:    " << short_pad_encrypt(msg, keys) << endl;
        cout << "expected cipher:" << expectedCiphers[answeridx++] << endl; 
        idx = 0;
    }
}


void solve_challenge_6() {
    
    string data = hex_to_bytes(b64_to_hex(readAsOneLine("challenge-6.txt").c_str()));

    float min_normalized_dst = 100;
    int candidate_key = -1;

    // Guess the key length using a normalized hamming distance
    for(int KEYSIZE=2; KEYSIZE<40;KEYSIZE++) {

        // the more you sample the more likely you are to get the right answer
        // doing only a few samples did not help me earlier 
        float avg = 0;
        int pairs = data.size() / KEYSIZE - 1;

        for (int b = 0; b < pairs; b++) {
            string first  = data.substr(KEYSIZE * b, KEYSIZE);
            string second = data.substr(KEYSIZE * (b + 1), KEYSIZE);
            avg += (float) hamming_dist(first, second) / KEYSIZE;
        }
        avg /= pairs;


        if (avg < min_normalized_dst) {
            candidate_key = KEYSIZE;
            min_normalized_dst = avg;
        }
    }
    cout << candidate_key << " is probably the key (normalized dist = " << min_normalized_dst << ")\n";

    vector<string> buckets(candidate_key);

    int bucket_idx=0;
    for (size_t i = 0; i < data.size(); i++) {
        // add the hex data to the buckets
        unsigned char c = data[i];
        string& b = buckets[i % candidate_key];
        b += toHex(c >> 4);
        b += toHex(c & 0x0F);
    }

    string key;
    for (string bucket : buckets) {
        // XOR decryption (addition mod 2) is symmetric
        auto r = XOR_decrypt(bucket,0,true);
        key += (unsigned char) r.key;
    }

    cout << "Key : " << key << endl;

    cout << "data: " << hex_to_bytes(short_pad_encrypt(data, key));
}

void solve_challenge_7(){

}

int main() {

    return 0;
}