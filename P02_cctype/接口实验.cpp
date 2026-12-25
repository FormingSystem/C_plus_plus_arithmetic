// C++20 | cctype · 用法与题型，配套观察实验
#include <cassert>
#include <cctype>
#include <clocale>
#include <iostream>
#include <string>

using namespace std;

int main() {
    std::setlocale(LC_CTYPE, "C");
    for (const string& s : {string("Az0!"), string("\xC3\xA9", 2), string("a\0B", 3)}) {
        int letters = 0, digits = 0;
        for (unsigned char c : s) {
            letters += std::isalpha(c) != 0;
            digits += std::isdigit(c) != 0;
        }
        cout << s.size() << ' ' << letters << ' ' << digits << '\n';
    }
    assert(std::tolower(static_cast<unsigned char>('A')) == 'a');
}
