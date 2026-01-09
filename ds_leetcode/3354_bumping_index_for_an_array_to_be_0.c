#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
int countValidSelections(int* nums, int numsSize) {
    //sum for nums[1] to nums[n - 1]
    int sumR = 0;
    for(int i = 1; i < numsSize;i++){
        sumR += nums[i];
    }
    int sumL = 0;
    int out = 0;
    //we would see if sumL and sumR is one of the 3 condition 
    for(int i = 0;i < (numsSize - 1);i++){
        if(nums[i] == 0){
            if((sumL + 1) == sumR)out += 1;//l
            else if((sumR + 1) == sumL)out += 1;//r
            else if(sumR == sumL)out += 2;//LR
        }
        sumL += nums[i];
        sumR -= nums[i + 1];
    }
    //for nums[n - 1]
    if(nums[numsSize - 1] == 0){
        if((sumL + 1) == sumR)out += 1;
        else if((sumR + 1) == sumL)out += 1;
        else if(sumR == sumL)out += 2;
    }
    return out;
}