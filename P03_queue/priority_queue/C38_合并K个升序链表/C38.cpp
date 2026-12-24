#include <iostream>
#include <queue>
#include <vector>
using namespace std;

// 仅供本地构造链表。平台已定义 ListNode，提交时仅复制 class Solution。
struct ListNode {
    int val;
    ListNode* next;
    explicit ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        auto larger = [](ListNode* a, ListNode* b) { return a->val > b->val; };
        priority_queue<ListNode*, vector<ListNode*>, decltype(larger)> heap(larger);
        for (ListNode* p : lists) {
            if (p) heap.push(p);
        }
        ListNode dummy(0);
        ListNode* tail = &dummy;
        while (!heap.empty()) {
            ListNode* p = heap.top();
            heap.pop();
            if (p->next) heap.push(p->next);
            tail->next = p;
            tail = p;
        }
        return dummy.next;
    }
};

// 本地标准输入输出适配。力扣提交时保留上方的类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k;
    cin >> k;
    vector<ListNode*> lists(k, nullptr);
    for (auto& first : lists) {
        int n;
        cin >> n;
        ListNode** link = &first;
        while (n--) {
            int x;
            cin >> x;
            *link = new ListNode(x);
            link = &((*link)->next);
        }
    }
    ListNode* head = Solution().mergeKLists(lists);
    if (!head) cout << "[]";
    while (head) {
        cout << head->val;
        ListNode* old = head;
        head = head->next;
        delete old;
        if (head) cout << ' ';
    }
    cout << '\n';
}
