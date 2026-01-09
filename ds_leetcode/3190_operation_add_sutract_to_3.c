#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
int minimumOperations(int* nums, int numsSize) {
    int out = 0;
    for(int i = 0;i < numsSize;i++){
        out += (nums[i]%3 != 0);
    }
    return out;
}