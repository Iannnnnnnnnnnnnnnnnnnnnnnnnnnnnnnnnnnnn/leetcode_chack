#include<stdio.h>
#include<stdlib.h>
long long bit_build_des(int i,int d){
    return (1ll << (i + 1)) - (1ll << (i - d + 1));
}
long long build_bit(int i){
    return (1ll << (i + 1)) - 1ll;
}
//this may not the original thought because I forget
//the bit is built by pair (two "1"s)
//each would be 11, 101,10...01
//if we have to build/remove bit n, that requires minimal 2^n - 1 step
//for constructing bit n, we need bit n - 1
//so build_bit(n) = build_bit(n - 1) + 1 + remove_bit(n - 1)
//100...01 = bit(n) + bit(n - d) must is some step of build_bit(n)
//it is remove_bit(n - d) steps from achieving build_bit(n - 1)
//so be 2^n - 1 - (2^(n - d) - 1) = 2^n - 2^(n - d)
int minimumOneBitOperations(int n) {
    int dis = 0;
    int in_dis = 0;
    int start_ix;
    int out = 0;
    int ix = 31;
    for(long long i = (1ll << 31);i > 0;i >>= 1){
        if(((n & i) != 0)){
            if(in_dis){
                out += bit_build_des(start_ix,dis + 1);
                dis = 0;
            }else{
                start_ix = ix;
            }
            in_dis = (in_dis == 0);
        }else{
            dis += in_dis;
        }
        ix--;
    }
    if(in_dis){
        //if there is a lone 1 in the end, we have no choise but to build it
        out += build_bit(start_ix);
    }
    return out;
}
int main(){
    int n = 9;
    printf("%d",minimumOneBitOperations(n));
}