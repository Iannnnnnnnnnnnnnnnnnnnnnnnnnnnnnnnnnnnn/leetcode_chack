#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
typedef unsigned long long* bitsetptr; 
void bitset_set(bitsetptr bset,int pos,int value){
    bset[pos >> 6] &= (~(1ull << (pos & 0x3f)));
    if(value)bset[pos >> 6] |= (1ull << (pos & 0x3f));
}
int bitset_get(bitsetptr bset,int pos){
    return (bset[pos >> 6] & (1ull << (pos & 0x3f))) != 0;
}
int findFinalValue(int* nums, int numsSize, int original) {
    unsigned long long ns[16] = {0};
    //place all num in nums in a bitmask then run for orignal
    for(int i = 0;i < numsSize;i++){
        bitset_set(ns,nums[i],1);
    }
    while ((original < 1024) && (bitset_get(ns,original))){
        original <<= 1;
    }
    return original;
    
}