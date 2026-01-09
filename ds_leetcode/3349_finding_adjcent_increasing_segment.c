#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
bool hasIncreasingSubarrays(int* nums, int numsSize, int k) {
    int* segments = (int*)malloc(sizeof(int)*(numsSize + 1));
    segments[0] = 0;
    int seg_ix = 1;
    int inc_size = 1;
    //get every length strictly incresing segment
    //we would keep those with length 1
    for(int i = 1; i < numsSize;i++){
        if(nums[i - 1] >= nums[i]){
            segments[seg_ix++] = inc_size;
            inc_size = 1;
            continue;
        }
        inc_size++;
    }
    segments[seg_ix++] = inc_size;
    //if the adjacent seg had lenght >= k, there is a subarray of length k 
    //and if 2 can fit in in 1 of the segment, that is also okey
    bool out = false;
    for(int i = 1; i <= seg_ix;i++){
        if(((segments[i - 1] >= k) && (segments[i] >= k)) || (segments[i] >= 2*k)){
            out = true;
            break;
        }
    }
    free(segments);
    return out;
}
int main(){
    int ns[] = {2,5,7,8,9,2,3,4,3,1};
    int size = 10;
    int k = 3;
    printf("%d",hasIncreasingSubarrays(ns,size,k));
}