#include <iostream>
#include <vector>
#include <cstddef>
using namespace std;

// Definition for singly-linked list.
struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

class Solution
{
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2)
    {
        ListNode* dummy = new ListNode(0);
        ListNode* tail = dummy;
        ListNode* p1 = l1;
        ListNode* p2 = l2;
        int carry = 0;


        while (p1 != nullptr || p2 != nullptr || carry != 0) 
        {
            int x = (p1 != nullptr) ? p1->val : 0;
            int y = (p2 != nullptr) ? p2->val : 0;
            int sum = x + y + carry;

            int digit = sum % 10;
            carry = sum / 10;

            tail->next = new ListNode(digit);
            tail = tail->next;

            if (p1 != nullptr) 
                p1 = p1->next;
            if (p2 != nullptr) 
                p2 = p2->next;
        }

        ListNode* result = dummy->next;
        delete dummy;
        return result;
    }
};

// פונקציה לבניית רשימה מקושרת מ־vector
ListNode* buildList(const vector<int>& vals)
{
    ListNode* dummy = new ListNode(0);
    ListNode* tail = dummy;

    for (int v : vals) 
    {
        tail->next = new ListNode(v);
        tail = tail->next;
    }

    ListNode* head = dummy->next;
    delete dummy;
    return head;
}

// פונקציה להדפסת רשימה
void printList(ListNode* head) 
{
    while (head) 
    {
        cout << head->val;
        if (head->next) cout << " -> ";
            head = head->next;
    }
    cout << endl;
}

// פונקציה לניקוי זיכרון
void freeList(ListNode* head) 
{
    while (head) 
    {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}

int main() 
{
    vector<int> v1 = { 9,4,2 }; // מייצג 342
    vector<int> v2 = { 5,6,4 }; // מייצג 465

    ListNode* l1 = buildList(v1);
    ListNode* l2 = buildList(v2);

    Solution sol;
    ListNode* result = sol.addTwoNumbers(l1, l2);

    cout << "Result: ";
    printList(result); // צריך לתת 7 -> 0 -> 8

    // דוגמה 2:
    vector<int> a = { 9,9,9,9,9,9,9 };
    vector<int> b = { 9,9,9,9 };

    ListNode* l3 = buildList(a);
    ListNode* l4 = buildList(b);

    ListNode* result2 = sol.addTwoNumbers(l3, l4);

    cout << "Result 2: ";
    printList(result2); // צריך לתת 8 -> 9 -> 9 -> 9 -> 0 -> 0 -> 0 -> 1

    // ניקוי זיכרון
    freeList(l1);
    freeList(l2);
    freeList(result);
    freeList(l3);
    freeList(l4);
    freeList(result2);

    return 0;
}
