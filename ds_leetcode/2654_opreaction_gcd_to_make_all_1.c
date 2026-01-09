#include<stdio.h>
#include<stdlib.h>
int GCD(int a,int b){
    if(a < b)a ^= b ^= a ^= b;
    while (b != 0){
        a %= b;
        a ^= b ^= a ^= b;
    }
    return a;
}
int minOperations(int* nums, int numsSize) {
    int gcds[50];
    int _1count = 0;
    for(int i = 0;i < numsSize;i++){
        gcds[i] = nums[i];
        if(nums[i] == 1)_1count++;
    }
    if(_1count > 0){
        return numsSize - _1count;
    }
    //gcds stores gcd(n[j],n[j + 1],...,n[j + i]);
    for(int i = 1;i < numsSize;i++){
        for(int j = 0; j <numsSize - i;j++){
            gcds[j] = GCD(gcds[j],nums[j + i]);
            if(gcds[j] == 1)return (numsSize - 1 + i);
        }
    }
    return -1;
}
int main(){
    int ns[] = {2,6,3,4};
    int s = 4;
    printf("%d",minOperations(ns,s));
}