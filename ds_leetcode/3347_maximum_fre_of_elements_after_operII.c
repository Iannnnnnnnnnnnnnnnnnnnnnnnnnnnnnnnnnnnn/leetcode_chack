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
int min_int(int a,int b){
    if(a > b)return b;
    return a;
}
int max_int(int a,int b){
    if(a > b)return a;
    return b;
}
int maxFrequency(int* nums, int numsSize, int k, int numOperations) {
    marge_sort_ns(nums,numsSize);
    //store each number incresingly
    //with (num,fre,sumFre)
    long long stack_Nfre[10 + 1][3];
    int ix = 0;
    int seg_length = 1;
    for(int i = 1;i < numsSize;i++){
        if(nums[i - 1] != nums[i]){
            stack_Nfre[ix][0] = nums[i - 1];
            stack_Nfre[ix][1] = seg_length;
            seg_length = 1;
            ix++;
        }else seg_length++;
    }
    stack_Nfre[ix][0] = nums[numsSize - 1];
    stack_Nfre[ix][1] = seg_length;
    ix++;
    stack_Nfre[ix][0] = LLONG_MAX;
    stack_Nfre[0][2] = 0;
    for(int i = 1;i <= ix;i++){
        stack_Nfre[i][2] = stack_Nfre[i - 1][2] + stack_Nfre[i - 1][1];
    }
    //there is 4 possibility solution
    //n[i] is the middle, last,or first so the potential is count of nums in [n - k , n + k] - {n},[n , n + 2k] - {n+k},[n - k , n + k] - {n},[n - 2k , n] - {n-k}
    int max_fre = 0, front = 0,less = 0;
    int less2k = 0,front2k = 0,lessk = 0,frontk = 0;
    for(int i = 0;i < ix;i++){
        while(stack_Nfre[less][0] < (stack_Nfre[i][0] - k)){
            less++;
        }
        while(stack_Nfre[front][0] <= (stack_Nfre[i][0] + k)){
            front++;
        }
        front--;
        max_fre = max_int(max_fre,min_int(stack_Nfre[front + 1][2] - stack_Nfre[less + 1 - 1][2] - stack_Nfre[i][1],numOperations) + stack_Nfre[i][1]);

        while(stack_Nfre[frontk][0] < (stack_Nfre[i][0] + k)){
            frontk++;
        }
        while(stack_Nfre[front2k][0] <= (stack_Nfre[i][0] + 2*k)){
            front2k++;
        }
        front2k--;
        if(stack_Nfre[frontk][0] == (stack_Nfre[i][0] + k)){
            max_fre = max_int(max_fre,min_int(stack_Nfre[front2k + 1][2] - stack_Nfre[i + 1 - 1][2] - stack_Nfre[frontk][1],numOperations) + stack_Nfre[frontk][1]);
        }else{
            max_fre = max_int(max_fre,min_int(stack_Nfre[front2k + 1][2] - stack_Nfre[i + 1 - 1][2],numOperations));
        }

        while(stack_Nfre[lessk][0] < (stack_Nfre[i][0] - k)){
            lessk++;
        }
        while(stack_Nfre[less2k][0] < (stack_Nfre[i][0] - 2*k)){
            less2k++;
        }
        if(stack_Nfre[lessk][0] == (stack_Nfre[i][0] - k)){
            max_fre = max_int(max_fre,min_int(stack_Nfre[i + 1][2] - stack_Nfre[less2k + 1 - 1][2] - stack_Nfre[lessk][1],numOperations) + stack_Nfre[lessk][1]);
        }else{
            max_fre = max_int(max_fre,min_int(stack_Nfre[i + 1][2] - stack_Nfre[less2k + 1 - 1][2],numOperations));
        }
    }
    return max_fre;
}
int main(){
    int ns[] = {5,64};
    int nsi = 2;
    int k = 42;
    int oper = 2;
    printf("%d",maxFrequency(ns,nsi,k,oper));
}