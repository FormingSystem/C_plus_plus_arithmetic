#include <cctype>
#include <iostream>
#include <set>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    set<string> seen;
    int first = 0;
    for (int i = 1; i <= n; ++i) {
        string id;
        cin >> id;
        for (char& c : id) {
            c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
        }
        // 首次重复后仍须读完，后面可能有新编号。
        bool inserted = seen.insert(id).second;
        if (!inserted && first == 0) first = i;
    }
    cout << seen.size() << ' ' << first << '\n';
}
