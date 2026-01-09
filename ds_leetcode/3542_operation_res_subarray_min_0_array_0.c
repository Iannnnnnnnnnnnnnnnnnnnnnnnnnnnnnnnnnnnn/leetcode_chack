#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
typedef unsigned long long* bitsetPtr;
typedef struct num_and_pos{
    int num;
    int pos;
}num_and_pos;
//for every marge() of 2 interval 
//l is an item in left interval
//r is an item in right interval
//0x0 would put l first
//0x1 would put r first
//item is the direct address
/*    
int sort_cmp(const num_and_pos l,const num_and_pos r){
    if(l.num == r.num){
        return l.pos >= r.pos;
    }
    return l.num >= r.num;
}
void push_sort(num_and_pos * tmp_,num_and_pos* n,int i ,int* ix){
    n[i].num = tmp_[*ix].num;
    n[i].pos = tmp_[*ix].pos;
    (*ix)++;
}
void __Marge(int l, int mid, int r,num_and_pos * tmp_,num_and_pos* n){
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
void __margeSort_ns(num_and_pos* n,int l , int r,num_and_pos * tmp){
    if((r-l) <= 1)return;
    int mid = ((l+r) >> 1);
    //[l,r)
    __margeSort_ns(n,l,mid,tmp);
    __margeSort_ns(n,mid,r,tmp);
    __Marge(l,mid,r,tmp,n);
}
void marge_sort_ns(num_and_pos* n,size_t size_){
    num_and_pos* tmp = (num_and_pos*)malloc(sizeof(num_and_pos)*size_);
    __margeSort_ns(n,0,size_,tmp);
    free(tmp);
}

bitsetPtr bitset_build(size_t size){
    bitsetPtr out = (unsigned long long*)calloc(size/64 + (size%64 != 0),sizeof(unsigned long long));
    return out;
}
void bitset_set(bitsetPtr b,int pos,int state){
    state &= 0x1;
    b[pos/64] = ((b[pos/64] & (~(0x1ull << (pos%64)))) | ((unsigned long long)state << (pos%64)));
}
int bitset_get(bitsetPtr b,int pos){
    return (b[pos/64] & (0x1ull << (pos%64))) != 0;
}
void bitset_destory(bitsetPtr b){
    free(b);
}
//the bitset is 1,0,0,...,1
//pos start from 1
//if 0,_add_,0 the numbers intervals would be n + 1
//if 0,_add_,1 or 1,_add_,0 the numbers intervals would be n
//if 1,_add_,1 => n - 1
int update_intervals(bitsetPtr b,int pos){
    bitset_set(b,pos,1);
    return 1 - bitset_get(b,pos + 1) - bitset_get(b,pos - 1);
}
int minOperations(int* nums, int numsSize) {
    num_and_pos* np = (num_and_pos*)malloc(sizeof(num_and_pos)*numsSize);
    for(int i = 0;i < numsSize;i++){
        np[i].num = nums[i];
        np[i].pos = i;
    }
    //for each number, we calculate the count of divided intervals so that we know how many operations to clear this number
    marge_sort_ns(np,numsSize);
    bitsetPtr b = bitset_build(numsSize + 2);
    bitset_set(b,0,1);bitset_set(b,numsSize + 1,1);
    int ix = 1;
    int divided_intervals = 1 , prev_intervals = 1;
    int out = 0;
    
    while ((ix <= numsSize) && (np[ix - 1].num == 0)){
        divided_intervals += update_intervals(b,np[ix - 1].pos + 1);
        ix++;
    }
    
    while ((ix < numsSize)){
        divided_intervals += update_intervals(b,np[ix - 1].pos + 1);
        if((np[ix - 1].num != np[ix].num) ){
            if(np[ix - 1].num != 0)out += prev_intervals;
            prev_intervals = divided_intervals;
        }
        ix++;
    }
    divided_intervals += update_intervals(b,np[ix - 1].pos + 1);
    out += prev_intervals;
    free(np);
    bitset_destory(b);
    return out ;
}
*/
typedef unsigned long long* bitsetPtr;
bitsetPtr bitset_build(size_t size){
    bitsetPtr out = (unsigned long long*)calloc(size/64 + (size%64 != 0),sizeof(unsigned long long));
    return out;
}
void bitset_set(bitsetPtr b,int pos,int state){
    state &= 0x1;
    b[pos/64] = ((b[pos/64] & (~(0x1ull << (pos%64)))) | ((unsigned long long)state << (pos%64)));
}
int bitset_get(bitsetPtr b,int pos){
    return (b[pos/64] & (0x1ull << (pos%64))) != 0;
}
void bitset_destory(bitsetPtr b){
    free(b);
}
int minOperations(int* nums, int numsSize) {
    //using a momoponic stack,
    //if the height get lower to n, that means if after we operate n to 0, n would act as a line for every number > n 
    int stack_inc[10 + 1] = {0};
    int ix = 1;
    int out = 0;
    for(int i = 0;i < numsSize;i++){
        while(stack_inc[ix - 1] > nums[i]){
            out++;
            ix--;
        }
        if(stack_inc[ix - 1] != nums[i]){
            stack_inc[ix++] = nums[i];
        }
    }
    while(stack_inc[ix - 1] > 0){
        out++;
        ix--;
    }
    return out;
}
int main(){
    int ns[] = {0,2};
    int s = 2;
    printf("%d\n",minOperations(ns,s));
}