#include <string>
#include <vector>
#include <unordered_map>
using namespace std;

int getPattern(const string& guess, const string& answer) {
    const int N = 5;
    int code[5] = {0};
    bool matched[5] = {};

    for (int i = 0; i < N; ++i) {
        if (guess[i] == answer[i]) {
            code[i] = 2;
            matched[i] = true;
        }
    }

    int counts[26] = {};
    for (int i = 0; i < N; ++i) {
        if (!matched[i]) {
            counts[answer[i] - 'a']++;
        }
    }

    for (int i = 0; i < N; ++i) {
        if (code[i] == 0) {
            auto& it = counts[guess[i] - 'a'];
            if (it > 0) {
                code[i] = 1;
                it--;
            }
        }
    }

    int result = 0;
    for (int i = 0; i < N; ++i) {
        result = result * 3 + code[i];
    }
    return result;
}
