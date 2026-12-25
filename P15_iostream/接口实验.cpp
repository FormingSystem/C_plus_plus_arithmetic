// C++20 | cin 与 getline · 用法与题型，配套观察实验
#include <cassert>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

using namespace std;

int main() {
    for (const string& input : {string("2\nhello\n"), string("2   \n  hello"), string("2")}) {
        istringstream in(input);
        int n;
        in >> n;
        cout << "n=" << n << " eof=" << in.eof() << " fail=" << in.fail();
        string line;
        if (getline(in, line)) cout << " tail=" << line.size();
        if (getline(in, line)) cout << " next=[" << line << ']';
        cout << " eof=" << in.eof() << " fail=" << in.fail() << '\n';
    }
    istringstream bad("42x\n7");
    int n;
    bad >> n;
    assert(n == 42);
    if (!(bad >> n)) {
        bad.clear();
        bad.ignore(numeric_limits<streamsize>::max(), '\n');
        bad >> n;
        cout << "recovered=" << n << '\n';
        assert(n == 7);
    }
}
