#include "../math-utils.h"

int main() {
    std::ifstream file("set1/challenge-4.txt");
    if (!file.is_open()) {
        std::cerr << "Failed to open file\n";
        return 1;
    }

    std::string line;
    int line_number = 0;
    int best_line = 0;

    int high_score = 0;
    int key = 0;
    string message;

    while (std::getline(file, line)) {
        ++line_number;
        XOR_decrypt_result r = XOR_decrypt(line, high_score, true);
        int score = r.score;
        if (score > high_score) {
            high_score = score;
            message = r.msg;
            key = r.key;
            best_line = line_number;
        }
    }

    cout << "Line " << best_line << " with key=" << key << ":" << endl << message << endl;

    if (file.bad()) {
        std::cerr << "I/O error while reading file\n";
        return 1;
    }
    return 0;
}
