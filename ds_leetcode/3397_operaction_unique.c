#include<stdio.h>
#include<stdlib.h>
//for every marge() of 2 interval 
//l is an item in left interval
//r is an item in right interval
//0x0 would put l first
//0x1 would put r first
//item is the direct address
int sort_cmp(const int l,const int r){
    return l >= r;
}

void __Marge(int l, int mid, int r,int * tmp_,int* n){
    for(int i = l;i < mid;i++)tmp_[i] = n[i]; 
    for(int i  = mid;i < r;i++)tmp_[i] = n[i];
    int lix = l,rix = mid;
    for(int i = l;i<r;i++){
        if(lix >= mid){
            n[i] = tmp_[rix++];
        }else if(rix >= r){
            n[i] = tmp_[lix++];
        }else if(sort_cmp(tmp_[lix],tmp_[rix])){
            n[i] = tmp_[rix++];
        }else{
            n[i] = tmp_[lix++];
        }
    }
}

void __margeSort_ns(int* n,int l , int r,int * tmp){
    if((r-l) <= 1)return;
    int mid = ((l+r) >> 1);
    //[l,r)
    __margeSort_ns(n,l,mid,tmp);
    __margeSort_ns(n,mid,r,tmp);
    __Marge(l,mid,r,tmp,n);
}
void marge_sort_ns(int* n,size_t size_){
    int * tmp = (int*)malloc(sizeof(int)*size_);
    __margeSort_ns(n,0,size_,tmp);
    free(tmp);
}
int maxDistinctElements(int* nums, int numsSize, int k) {
    marge_sort_ns(nums,numsSize);
    int out = 1;
    long long lower_moves = 0;
    //choose smallest that is avalible => throw back
    for(int i = numsSize - 2;i >= 0;i--){
        if((nums[i + 1] - lower_moves) <= nums[i]){
            long long lmove = nums[i] - (nums[i + 1] - lower_moves - 1);
            if(lmove <= 2*k){
                lower_moves = lmove;
                out++;
            }

        }else if((nums[i + 1] - lower_moves) > nums[i]){
            lower_moves = 0;
            out++;
        }
    }
    return out;
}