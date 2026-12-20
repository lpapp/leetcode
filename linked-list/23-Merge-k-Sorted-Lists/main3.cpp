#include <cassert>
#include <vector>

using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        static ListNode *hd[20001], *tl[20001];
        int lo = 20000, hi = 0;
        for (ListNode* p : lists) {
            for (ListNode* nx; p; p = nx) {
                nx = p->next;
                const int v = p->val + 10000;
                p->next = nullptr;
                if (hd[v]) tl[v]->next = p;
                else hd[v] = p;
                tl[v] = p;
                lo = min(lo, v), hi = max(hi, v);
            }
        }
        ListNode d, *c = &d;
        for (int v = lo; v <= hi; ++v) {
            if (!hd[v]) continue;
            c->next = hd[v];
            c = tl[v];
            hd[v] = nullptr;
        }
        return d.next;
    }
};

int main()
{
    Solution s;
    ListNode node12(5);
    ListNode node13(4); node13.next = &node12;
    ListNode node14(1); node14.next = &node13;
    ListNode node22(4);
    ListNode node23(3); node23.next = &node22;
    ListNode node24(1); node24.next = &node23;
    ListNode node33(6);
    ListNode node34(2); node34.next = &node33;
    vector<ListNode*> lists1 = {&node34, &node24, &node14};
    ListNode* res1 = s.mergeKLists(lists1);
    assert(res1->val == 1);
    assert(res1->next->val == 1);
    assert(res1->next->next->val == 2);
    assert(res1->next->next->next->val == 3);
    assert(res1->next->next->next->next->val == 4);
    assert(res1->next->next->next->next->next->val == 4);
    assert(res1->next->next->next->next->next->next->val == 5);
    assert(res1->next->next->next->next->next->next->next->val == 6);
    vector<ListNode*> lists2 = {};
    ListNode* res2 = s.mergeKLists(lists2);
    assert(!res2);
    vector<ListNode*> lists3 = {nullptr};
    ListNode* res3 = s.mergeKLists(lists3);
    assert(!res3);
    return 0;
}
