#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
//for every marge() of 2 interval 
//l is an item in left interval
//r is an item in right interval
//0x0 would put l first
//0x1 would put r first
//item is the direct address
int sort_cmp(const int l,const int r){
    return l >= r;
}

void __Marge(int l, int mid, int r,int * tmp_,int* spells){
    for(int i = l;i < mid;i++)tmp_[i] = spells[i]; 
    for(int i  = mid;i < r;i++)tmp_[i] = spells[i];
    int lix = l,rix = mid;
    for(int i = l;i<r;i++){
        if(lix >= mid){
            spells[i] = tmp_[rix++];
        }else if(rix >= r){
            spells[i] = tmp_[lix++];
        }else if(sort_cmp(tmp_[lix],tmp_[rix])){
            spells[i] = tmp_[rix++];
        }else{
            spells[i] = tmp_[lix++];
        }
    }
}

void __margeSort_ns(int* spells,int l , int r,int * tmp){
    if((r-l) <= 1)return;
    int mid = ((l+r) >> 1);
    //[l,r)
    __margeSort_ns(spells,l,mid,tmp);
    __margeSort_ns(spells,mid,r,tmp);
    __Marge(l,mid,r,tmp,spells);
}
void marge_sort_ns(int* spells,size_t size_){
    int * tmp = (int*)malloc(sizeof(int)*size_);
    __margeSort_ns(spells,0,size_,tmp);
    free(tmp);
}
int min_int(int a,int b){
    if(a > b)return b;
    return a;
}
int findSmallestInteger(int* nums, int numsSize, int value) {
    //get array into their remider of value
    for(int i = 0;i < numsSize;i++){
        nums[i] %= value;
        if(nums[i] < 0){
            nums[i] += value;
        }
    }
    //and sort for length of each reminder:
    //0 , 1 , ... , value - 1.
    marge_sort_ns(nums,numsSize);
    for(int i = 0;i < numsSize;i++)printf("%d ",nums[i]);
    printf("\n");
    if(nums[0] != 0){
        return 0;
    }
    int length = 1;
    //how many "complete" set
    //a complete set can use the operation to make:
    //(0,1,...,value - 1) or
    //(n*value + 0, n*value + 1, ... ,n*value + value - 1)
    //is the minimum of each segment
    //if we have n "complete" set we can ensure we can make numbers of 0 to n*value + value - 1
    int length_min = INT_MAX;
    //the incomplete part would not supress the ix that the length is the smallest
    int incomplete_Rix = 0;
    int break_on_middle = 0;
    for(int i = 1;i < numsSize; i++){
        if((nums[i] - nums[i - 1]) == 1){
            if(length_min > length){
                length_min = length;
                incomplete_Rix = nums[i - 1];
            }
            length = 1;
            //if it break on the middle, it has no hope of a complete set
        }else if((nums[i] - nums[i - 1]) > 1){
            incomplete_Rix = nums[i - 1] + 1;
            length_min = 0;
            break_on_middle = 1;
            break;
        }else length++;
    }
    if(length_min > length){
        length_min = length;
        incomplete_Rix = nums[numsSize - 1];
    }
    length = 1;
    //if it break on the end, it has no hope of a complete set
    if(!break_on_middle && (nums[numsSize - 1] != (value - 1))){
        incomplete_Rix = nums[numsSize - 1] + 1;
        length_min = 0;
    }
    return length_min*value + incomplete_Rix;
}
int main(){
    int ns[] = {0,2,3};
    int nsi = 3;
    int v = 4;
    printf("%d",findSmallestInteger(ns,nsi,v));
}