#include <deque>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class MyCircularDeque {
    deque<int> d;
    int limit;

public:
    MyCircularDeque(int k) : limit(k) {}

    bool insertFront(int value) {
        if (isFull()) return false;
        d.push_front(value);
        return true;
    }
    bool insertLast(int value) {
        if (isFull()) return false;
        d.push_back(value);
        return true;
    }
    bool deleteFront() {
        if (isEmpty()) return false;
        d.pop_front();
        return true;
    }
    bool deleteLast() {
        if (isEmpty()) return false;
        d.pop_back();
        return true;
    }
    int getFront() { return isEmpty() ? -1 : d.front(); }
    int getRear() { return isEmpty() ? -1 : d.back(); }
    bool isEmpty() { return d.empty(); }
    bool isFull() { return static_cast<int>(d.size()) == limit; }
};

// 本地标准输入输出适配。力扣提交时保留上方的类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k, q;
    cin >> k >> q;
    MyCircularDeque deq(k);
    while (q--) {
        string op;
        cin >> op;
        if (op == "insertFront" || op == "insertLast") {
            int value;
            cin >> value;
            cout << (op == "insertFront" ? deq.insertFront(value) : deq.insertLast(value));
        } else if (op == "deleteFront") cout << deq.deleteFront();
        else if (op == "deleteLast") cout << deq.deleteLast();
        else if (op == "getFront") cout << deq.getFront();
        else if (op == "getRear") cout << deq.getRear();
        else if (op == "isEmpty") cout << deq.isEmpty();
        else cout << deq.isFull();
        cout << '\n';
    }
}
