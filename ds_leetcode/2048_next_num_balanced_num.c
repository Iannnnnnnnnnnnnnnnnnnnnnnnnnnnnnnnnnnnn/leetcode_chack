#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
int min_int(int a,int b){
    if(a < b)return a;
    return b;
}
int num_permution_cmp(int* ns,int* cnt ,int* num,int size,int digit,int cmp){
    //put number to see what is possible
    if(digit == 0){

        if(*num <= cmp)return INT_MAX;
        else return *num;
    }
    int min_ = INT_MAX;
    for(int i = 0;i < size ;i++){
        if(cnt[i] > 0){
            *num += digit*ns[i];
            cnt[i]--;
            min_= min_int(num_permution_cmp(ns,cnt,num,size,digit/10,cmp),min_);
            *num -= digit*ns[i];
            cnt[i]++;
        }
    }
    return min_;
}
int nextBeautifulNumber(int n) {
    //welp the ways i do is only to solve the problem
    if(n < 1){
        return 1;
    }else if(n < 22){
        return 22;
    }else if(n < 333){
        int ns1[] = {1,2};
        int cnt1[] = {1,2};
        int num = 0;
        return min_int(333,num_permution_cmp(ns1,cnt1,&num,2,(int)1e2,n));
    }else if(n < 4444){
        int ns1[] = {1,3};
        int cnt1[] = {1,3};
        int num = 0;
        //1333
        return min_int(4444,num_permution_cmp(ns1,cnt1,&num,2,(int)1e3,n));
    }else if(n < 55555){
        int ns1[] = {2,3};
        int cnt1[] = {2,3};
        int ns2[] = {1,4};
        int cnt2[] = {1,4};
        int num = 0;
        //run all the permutation
        //22333
        //11444
        return min_int(55555,min_int(num_permution_cmp(ns2,cnt2,&num,2,(int)1e4,n),num_permution_cmp(ns1,cnt1,&num,2,(int)1e4,n)));
    }else if(n < 666666){
        int ns1[] = {1,2,3};
        int cnt1[] = {1,2,3};
        int ns2[] = {1,5};
        int cnt2[] = {1,5};
        int ns3[] = {2,4};
        int cnt3[] = {2,4};
        int num = 0;
        int min_ = 666666;
        //122333
        //155555
        //224444
        min_ = min_int(min_,num_permution_cmp(ns1,cnt1,&num,3,(int)1e5,n));
        min_ = min_int(min_,num_permution_cmp(ns2,cnt2,&num,2,(int)1e5,n));
        min_ = min_int(min_,num_permution_cmp(ns3,cnt3,&num,2,(int)1e5,n));
        return min_;
    }
    return 1224444;
}
int main(){
    printf("%d",nextBeautifulNumber(4444));
}