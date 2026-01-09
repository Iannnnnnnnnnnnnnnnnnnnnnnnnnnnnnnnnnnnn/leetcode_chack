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

void __margeSort_intervals(int* spells,int l , int r,int * tmp){
    if((r-l) <= 1)return;
    int mid = ((l+r) >> 1);
    //[l,r)
    __margeSort_intervals(spells,l,mid,tmp);
    __margeSort_intervals(spells,mid,r,tmp);
    __Marge(l,mid,r,tmp,spells);
}
void marge_sort_intervals(int* spells,size_t size_){
    int * tmp = (int*)malloc(sizeof(int)*size_);
    __margeSort_intervals(spells,0,size_,tmp);
    free(tmp);
}
long long max_value(const long long a, const long long b){
    if(a > b)return a;
    return b;
}
long long maximumTotalDamage(int* power, int powerSize) {
    //we sort spells so that we can only need to filter power[i] - 1 and  power[i] - 2
    marge_sort_intervals(power,powerSize);
    //we choose from small power to large power 
    //start from i, choosing until we cannot choose anymore, choose[i] is the maximum if we started from i; 
    //we mantain a value called max_choose for maximum power we can get from i consider the power[i] + 1, power[i] + 2 is not allowed
    //init
    long long* choose = (long long*)malloc(sizeof(long long)*powerSize);
    for (int i = 0; i < powerSize; i++){
        choose[i] = 0;
    }
    long long max_choose = 0;
    int ix_not_allowed = powerSize - 1;
    choose[powerSize - 1] = power[powerSize - 1];
    for (int i = powerSize - 2; i >= 0; i--){
        //if the magics have same power, it is the best to choose
        if(power[i] == power[i + 1]){
            choose[i] = choose[i + 1] + power[i];

            continue;
        }
        //best choose[i] = best choose[k]( max choise for spell i + 1 to k if possoble)
        while ((ix_not_allowed > i) && ((power[ix_not_allowed] - power[i]) > 2)){
            max_choose = max_value(max_choose,choose[ix_not_allowed]);
            ix_not_allowed--;
        }
        choose[i] = power[i] + max_choose;
    }
    long long max_power = 0;
    for (int i = 0; i < powerSize; i++){
        max_power = max_value(choose[i],max_power);
    }
    free(choose);
    return max_power;
}
int main(){
    //[1,6,7,7] fail
    //so the 
    int inp[] = {5,9,2,10,2,7,10,9,3,8};
    int size_ = 10;
    printf("%d",maximumTotalDamage(inp,size_));
}