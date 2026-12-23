#include <iostream>
#include <string>

int main() {
    std::string s, t;
    std::cin >> s >> t;
    if (s.size() != t.size()) {
        std::cout << "NO\n";
        return 0;
    }
    std::string doubled = s + s;
    bool ok = doubled.find(t) != std::string::npos;
    std::cout << (ok ? "YES" : "NO") << '\n';
}
