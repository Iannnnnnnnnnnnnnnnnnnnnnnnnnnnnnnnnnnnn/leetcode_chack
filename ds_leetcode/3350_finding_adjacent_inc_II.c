#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
int max_int(int a,int b){
    if(a > b){
        return a;
    }
    return b;
}
int min_int(int a,int b){
    if(a >= b){
        return b;
    }
    return a;
}
int maxIncreasingSubarrays(int* nums, int numsSize) {
    int inc_size = 1;
    int prev_inc_size = 0;
    int max_length = 1;
    //get every length strictly incresing segment
    //we would keep those with length 1
    for(int i = 1; i < numsSize;i++){
        if(nums[i - 1] >= nums[i]){
            //if there is a "line" of segment, we get: the maximum of
            //the current length/2 for 2 adjacent
            //the min of current and prev length
            max_length = max_int(max_length,inc_size/2);
            max_length = max_int(max_length,min_int(inc_size,prev_inc_size));
            prev_inc_size = inc_size;
            inc_size = 1;
            continue;
        }
        inc_size++;
    }
    //for the last one
    max_length = max_int(max_length,inc_size/2);
    max_length = max_int(max_length,min_int(inc_size,prev_inc_size));
    return max_length;
}
int main(){

}
