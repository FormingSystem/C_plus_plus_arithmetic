// C++20 | map · 用法与题型，配套观察实验
#include <cassert>
#include <iostream>
#include <map>
#include <string>
#include <utility>

using namespace std;

int main() {
    map<int, string> names{{2, "blue"}};
    if (auto found = names.find(2); found != names.end())
        cout << "found=" << found->second << '\n';
    cout << "missing=" << !names.contains(1) << " size=" << names.size() << '\n';
    auto& empty = names[1];  // 插入值初始化的 string。
    cout << "len=" << empty.size() << " size=" << names.size() << '\n';
    string value(80, 'r');
    auto [it, inserted] = names.try_emplace(2, std::move(value));
    cout << "inserted=" << inserted << " source=" << value.size() << '\n';
    assert(!inserted && value.size() == 80 && it->second == "blue");
    names.insert_or_assign(2, "green");
    assert(it->second == "green");
}
