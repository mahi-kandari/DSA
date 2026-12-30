/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* partition(ListNode* head, int x) {
        ListNode* temp = head;
        ListNode* SmallHead = new ListNode(0);
        ListNode* Bighead = new ListNode(0);
        ListNode* BigList = Bighead;
        ListNode* SmallList =  SmallHead;
        while(temp!=nullptr){
            if(temp->val < x){
                SmallList->next = temp;
                SmallList = SmallList->next;
            }
            else{
                BigList->next = temp;
                BigList = BigList->next;

            }
            temp = temp->next;
        }
        BigList->next = NULL;
       
        SmallList->next = Bighead->next;
        ListNode* result = SmallHead->next;
        return result;
    }
};