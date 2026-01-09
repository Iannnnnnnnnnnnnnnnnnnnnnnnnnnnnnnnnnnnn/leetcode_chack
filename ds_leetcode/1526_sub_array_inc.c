#include<stdio.h>
#include<stdlib.h>
typedef struct nums_and_ix{
    int value,ix;
}nums_and_ix;

//for every marge() of 2 interval 
//l is an item in left interval
//r is an item in right interval
//0x0 would put l first
//0x1 would put r first
//item is the direct address    
int sort_cmp(const nums_and_ix l,const nums_and_ix r){
    if(l.value == r.value){
        return l.ix >= r.ix;
    }
    return l.value >= r.value;
}
void push_sort(nums_and_ix * tmp_,nums_and_ix* n,int i ,int* ix){
    n[i].ix = tmp_[*ix].ix;
    n[i].value = tmp_[*ix].value;
    (*ix)++;
}
void __Marge(int l, int mid, int r,nums_and_ix * tmp_,nums_and_ix* n){
    for(int i = l;i < mid;i++)tmp_[i] = n[i]; 
    for(int i  = mid;i < r;i++)tmp_[i] = n[i];
    int lix = l,rix = mid;
    for(int i = l;i<r;i++){
        if(lix >= mid){
            push_sort(tmp_,n,i,&rix);
        }else if(rix >= r){
            push_sort(tmp_,n,i,&lix);
        }else if(sort_cmp(tmp_[lix],tmp_[rix])){
            push_sort(tmp_,n,i,&rix);
        }else{
            push_sort(tmp_,n,i,&lix);
        }
    }
}
void __margeSort_ns(nums_and_ix* n,int l , int r,nums_and_ix * tmp){
    if((r-l) <= 1)return;
    int mid = ((l+r) >> 1);
    //[l,r)
    __margeSort_ns(n,l,mid,tmp);
    __margeSort_ns(n,mid,r,tmp);
    __Marge(l,mid,r,tmp,n);
}
void marge_sort_ns(nums_and_ix* n,size_t size_){
    nums_and_ix* tmp = (nums_and_ix*)malloc(sizeof(nums_and_ix)*size_);
    __margeSort_ns(n,0,size_,tmp);
    free(tmp);
}
int minNumberOperations(int* target, int targetSize) {
    //this is to calculate the interval counts
    //for 0 +1 0  the intervals get split to two, we get one more
    //for 1 +1 0  the intervals does not split, the count stays the same
    //for 1 +1 1  the intervals get sealed, we get one less
    int numbers_taken[100000 + 2];
    numbers_taken[0] = 1;
    numbers_taken[targetSize + 1] = 1; 
    nums_and_ix nix[100000];
    for(int i = 0;i < targetSize; i++){
        nix[i].ix = i;
        nix[i].value = target[i];
        numbers_taken[i + 1] = 0;
    }
    //we sort height(the number in target)
    //from smallest to largest, if same, then sort according to their positions in target
    marge_sort_ns(nix,targetSize);
    //if numbers n0,n1,...nl is the smallest, that means the optimal strategy is to add n0 times 1 from 1 to n;
    //and target to add become [a0-n0,a1-n0,...,ak - n0] ,which l of the numbers is 0;
    //according to its position, it may split the intervals for the optimal strategy.
    //1000...01 the interval is like this, the continuous 0 is the interval itself, 1 is the border
    //if 0"1"0 ,the interval is split into 2
    //if 1"1"1 ,the interval is filled
    //if 0"1"1 or 1"1"0, the interval is still a interval;
    //"1" is the switch from a 0 to 1;
    int interval_count = 1;
    int prev = 0;
    int out_count = 0;
    for(int i = 0;i < targetSize;){
        out_count += interval_count*(nix[i].value - prev);
        prev = nix[i].value;
        while ((i < targetSize) && (nix[i].value == prev)){
            if((numbers_taken[nix[i].ix] == 0) && (numbers_taken[nix[i].ix + 2] == 0)){
                interval_count++;
            }else if((numbers_taken[nix[i].ix] == 1) && (numbers_taken[nix[i].ix + 2] == 1)){
                interval_count--;
            }
            numbers_taken[nix[i].ix + 1] = 1;
            i++;
        }
    }
    out_count += interval_count*(nix[targetSize - 1].value - prev);
    return out_count;
}
int main(){
    int t[] = {3,1,1,1,2};
    int ts = 5;
    printf("%d",minNumberOperations(t,ts));
}