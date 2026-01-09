#include<stdio.h>
#include<stdlib.h>
int min_int(int a,int b){
    if(a > b)return b;
    return a;
}
int max_int(int a,int b){
    if(a > b)return a;
    return b;
}
int maxFrequency(int* nums, int numsSize, int k, int numOperations) {
    int potential[100000 + 1];
    int frequency[100000];
    int prefix_sum_frequency[100000 + 1];
    for(int i = 0;i < 100000;i++){
        frequency[i] = 0;
        prefix_sum_frequency[i] = 0;
    }
    prefix_sum_frequency[100000] = 0;
    for(int i = 0;i < numsSize;i++){
        frequency[nums[i] - 1]++;
    }
    for(int i = 1;i <= 100000;i++){
        prefix_sum_frequency[i] = prefix_sum_frequency[i - 1] + frequency[i - 1];
    }
    for(int i = 1;i <= 100000;i++){
        if((i + k) > 100000)potential[i] = prefix_sum_frequency[100000];
        else potential[i] = prefix_sum_frequency[i + k];
        if((i - k - 1) < 0)potential[i] -= prefix_sum_frequency[0];
        else potential[i] -= prefix_sum_frequency[i - k - 1];
        potential[i] -= frequency[i - 1];
    }
    //potential i is the count for every num in interval [n[i] - k,n[i] + k] - {n[i]} 
    int max_fre = 0;
    for(int i = 0;i < 100000;i++){
        max_fre = max_int(max_fre,min_int(potential[i + 1],numOperations) + frequency[i]);
    }
    return max_fre;
}