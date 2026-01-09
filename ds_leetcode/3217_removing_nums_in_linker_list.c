#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* modifiedList(int* nums, int numsSize, struct ListNode* head) {
    int n[100000 + 1] = {0};
    for (size_t i = 0; i <= 100000; i++){
        n[i] = 0;
    }
    for(int i = 0;i < numsSize;i++){
        n[nums[i]] = 1;
    }
    struct ListNode* h = head;
    while(h != NULL){
        if((h->next != NULL) && (n[h->next->val] == 1)){
            h->next = h->next->next;
        }else{
            h = h->next;
        }
    }
    if(n[head->val]){
        head = head->next;
    }
    return head;
}