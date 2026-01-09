#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
typedef struct fre_number{
    int num;
    int n_count;
}fre_number;
//for every marge() of 2 interval 
//l is an item in left interval
//r is an item in right interval
//0x0 would put l first
//0x1 would put r first
//item is the direct address    
int sort_cmp(const fre_number l,const fre_number r){
    if(l.n_count == r.n_count){
        return l.num < r.num;
    }
    return l.n_count < r.n_count;
}

void __Marge(int l, int mid, int r,fre_number * tmp_,fre_number* n){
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

void __margeSort_ns(fre_number* n,int l , int r,fre_number * tmp){
    if((r-l) <= 1)return;
    int mid = ((l+r) >> 1);
    //[l,r)
    __margeSort_ns(n,l,mid,tmp);
    __margeSort_ns(n,mid,r,tmp);
    __Marge(l,mid,r,tmp,n);
}
void marge_sort_ns(fre_number* n,size_t size_){
    fre_number * tmp = (fre_number*)malloc(sizeof(fre_number)*size_);
    __margeSort_ns(n,0,size_,tmp);
    free(tmp);
}
int* findXSum(int* nums, int numsSize, int k, int x, int* returnSize) {
    int fre[51] = {0};
    fre_number fre_num[51];
    int ix = 0;
    for(int i = 0;i < k;i++){
        fre[nums[i]]++;
    }
    int* out = (int*)malloc(sizeof(int)*(numsSize - k + 1));
    //time complexity: O(n^2 * log(n))
    for(int i = k;i <= numsSize;i++){
        int sum = 0;
        ix = 0;
        //put those not zero
        for(int j = 1;j <= 50;j++){
            if(fre[j] == 0)continue;
            fre_num[ix].num = j; 
            fre_num[ix].n_count = fre[j];
            ix++; 
        }
        //sort according to "frequent"
        marge_sort_ns(fre_num,ix);
        for(int j = 0;(j < x) && (j < ix);j++){
            //add up
            sum += fre_num[j].n_count*fre_num[j].num;
        }
        out[i - k] = sum;
        if(i >= numsSize)break;
        fre[nums[i - k]]--;
        fre[nums[i]]++;
    }
    *returnSize = (numsSize - k + 1);
    return out;
}
int main(){
    int ns[] = {3,8,3,8,7,5};
    int n = 8;
    int k = 2,x = 2;
    int rs;
    int *out = findXSum(ns,n,k,x,&rs);
    for(int i = 0;i < rs;i++){
        printf("%d ",out[i]);
    }
    printf("\n");
    free(out);
}