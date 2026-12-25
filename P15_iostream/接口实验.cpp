// C++20 | cin 与 getline · 用法与题型，配套观察实验
#include <cassert>
#include <iostream>
#include <limits>
#include <optional>
#include <sstream>
#include <string>

using namespace std;

// 尝试读取第二个整数。遇到坏字段时跳过该行，再尝试一次。
optional<int> second_number(const string& input) {
    istringstream in(input);
    int n;
    if (!(in >> n)) return nullopt;
    if (in >> n) return n;
    if (in.bad() || in.eof()) return nullopt;
    in.clear();
    in.ignore(numeric_limits<streamsize>::max(), '\n');
    if (in >> n) return n;
    return nullopt;
}

int main() {
    for (const char* input : {"2\nhello\n", "2   \n  hello", "2", "", "   "}) {
        istringstream in(input);
        int n;
        if (!(in >> n)) {
            cout << "no integer, eof=" << in.eof() << " fail=" << in.fail() << '\n';
            continue;
        }
        cout << "n=" << n << " eof=" << in.eof() << " fail=" << in.fail();
        string line;
        if (getline(in, line)) cout << " tail=" << line.size();
        if (getline(in, line)) cout << " next=[" << line << ']';
        cout << " eof=" << in.eof() << " fail=" << in.fail() << '\n';
    }
    for (const char* input : {"42x\n7", "42x\n", "42x\ny", "42 0", ""}) {
        if (auto result = second_number(input)) cout << "second=" << *result << '\n';
        else cout << "no second number\n";
    }
    assert(second_number("42x\n7") == 7 && second_number("42 0") == 0);
    assert(!second_number("42x\n") && !second_number("42x\ny") && !second_number(""));
}
