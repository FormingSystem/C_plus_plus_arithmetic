// C++20 | multiset · 用法与题型，配套观察实验
#include <cassert>
#include <iostream>
#include <iterator>
#include <set>

using namespace std;

int main() {
    multiset<int> tickets{3,5,5,8};
    for (int budget : {2, 5, 5, 5}) {
        auto it = tickets.upper_bound(budget);
        if (it == tickets.begin()) { cout << "-1 "; continue; }
        --it;
        cout << *it << ' ';
        tickets.erase(it);
    }
    cout << '\n';
    assert(tickets.size() == 1 && *tickets.begin() == 8);
    multiset<int> second{3,5,5,8};
    cout << "erase-key=" << second.erase(5) << '\n';
}
