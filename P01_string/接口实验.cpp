// C++20 | string · 用法与题型，配套观察实验
#include <cassert>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>
#include <string_view>
#include <utility>

using namespace std;

// 仅作平坦地址空间下的观察。修改前只保存整数，不访问旧指针。
uintptr_t address(const string& s) {
    return reinterpret_cast<uintptr_t>(s.data());
}

void show(const char* label, const string& s) {
    const auto base = reinterpret_cast<uintptr_t>(&s);
    const auto data = address(s);
    cout << label << " n=" << s.size() << " cap=" << s.capacity()
         << " inside=" << (data >= base && data - base < sizeof(s));
}

int main() {
    cout << "sizeof=" << sizeof(string) << " empty-cap=" << string{}.capacity() << '\n';
    cout << "char16_t=" << u16string{}.capacity() << " char32_t=" << u32string{}.capacity() << '\n';
    for (size_t n : {0, 1, 14, 15, 16, 17, 31, 32, 64}) {
        string s(n, 'x');
        show("new", s);
        const auto before = address(s);
        const auto old_cap = s.capacity();
        s.push_back('y');
        cout << " +1 cap=" << s.capacity() << " relocated=" << (before != address(s));
        assert(s.size() == n + 1 && s.back() == 'y' && s.capacity() >= s.size());
        if (n == old_cap) assert(s.capacity() > old_cap);
        cout << '\n';
    }
    string direct(16, 'x'), grown(15, 'x'), spare;
    grown.push_back('x');
    spare.reserve(80);
    spare.assign(16, 'x');
    assert(direct == grown && grown == spare);
    auto append_one = [](const char* label, string& s) {
        show(label, s);
        auto before = address(s);
        s.push_back('y');
        cout << " +1 cap=" << s.capacity() << " relocated=" << (before != address(s)) << '\n';
    };
    append_one("direct", direct);
    append_one("grown", grown);
    append_one("spare", spare);
    assert(direct == grown && grown == spare && spare.size() == 17);
    for (int n : {14, 15, 16, 64}) {
        string word(n, 'x');
        word.append("yz");
        assert(word.find("yz") == static_cast<size_t>(n));
        show("append", word);
        word.replace(n, 2, "!");
        word.resize(3);
        show(" resized", word);
        assert(word == "xxx");
        cout << '\n';
    }
    for (int n : {3, 64}) {
        string src(n, 'x');
        const auto addr = address(src);
        string copy = src;
        string dst = std::move(src);
        cout << "move " << n << " same-buffer=" << (address(dst) == addr)
             << " copy-shares=" << (address(copy) == address(dst)) << '\n';
        assert(dst == copy);
        // 不依赖被移动的 src 是否为空。
    }
    string a = "abc";
    a.reserve(80);
    show("reserved", a);
    a.resize(64, 'x');
    a.erase(3);
    show(" erased", a);
    a.clear();
    show(" cleared", a);
    a.shrink_to_fit();
    show(" shrunk", a);
    cout << '\n';
    string owner(64, 'q');
    auto cut = owner.substr(1, 3);
    auto view = string_view(owner).substr(1, 3);
    owner[1] = 'z';  // 只改现有字符，长度与存储都不变。
    cout << "substr=" << cut << " view=" << view << '\n';
    assert(cut == "qqq" && view == "zqq");
    const string binary("A\0B", 3);
    cout << "size=" << binary.size() << " strlen=" << strlen(binary.c_str()) << '\n';
    assert(binary.find('B') == 2);
}
