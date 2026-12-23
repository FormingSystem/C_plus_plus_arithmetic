#include <iostream>
#include <map>
#include <string>

int main() {
    std::string s, t;
    std::cin >> s >> t;
    if (s.size() != t.size()) {
        std::cout << "NO\n";
        return 0;
    }
    std::map<char, char> forwardMap, reverseMap;
    for (std::size_t i = 0; i < s.size(); ++i) {
        char a = s[i], b = t[i];
        auto f = forwardMap.find(a);
        auto r = reverseMap.find(b);
        if ((f != forwardMap.end() && f->second != b) ||
            (r != reverseMap.end() && r->second != a)) {
            std::cout << "NO\n";
            return 0;
        }
        forwardMap.emplace(a, b);
        reverseMap.emplace(b, a);
    }
    std::cout << "YES\n";
}
