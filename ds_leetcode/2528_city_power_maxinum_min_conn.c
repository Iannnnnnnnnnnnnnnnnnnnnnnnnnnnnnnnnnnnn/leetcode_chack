#include<stdio.h>
#include<stdlib.h>
int max_int(int a,int b){
    if(a > b){
        return a;
    }
    return b;
}
int min_int(int a,int b){
    if(a < b){
        return a;
    }
    return b;
}
long long get_requried_build_count(long long standard, long long* powerProvided,int powerProvidedSize,int r){
    long long* radius_increase_margin = (long long*)malloc(sizeof(long long)*powerProvidedSize);
    for(int i = 0;i < powerProvidedSize;i++)radius_increase_margin[i] = 0;
    int radius_inc = 0;
    long long diff_standard;
    long long sum = 0;
    for(int i = 0;i < (powerProvidedSize);i++){
        diff_standard = (standard - powerProvided[i] - radius_inc); 
        //if we encounter some lower then standerd, we need to fill it up
        if(diff_standard >= 0){
            //to satify the standerd, we must provide power p = diff_standard, with the position of i = pos - r;
            //this create an interval [i , i+2r] that the basis power is increased by p;
            //so we had to substitute p at the end of index i+2r , if i + 2r is bigger then powerProvidedSize - 1 then we would not substitute
            radius_inc += diff_standard;
            sum += diff_standard;
            if((i + 2 * r) < powerProvidedSize)radius_increase_margin[i + 2 * r] = diff_standard;
        }
        radius_inc -= radius_increase_margin[i];
    }
    free(radius_increase_margin);
    return sum;
}
long long maxPower(int* stations, int stationsSize, int r, int k) {
    long long sum_pre[100000 + 1] = {0};
    //long long* sum_pre = (long long*)malloc(sizeof(long long)*(stationsSize + 1));
    sum_pre[0] = 0;
    for(int i = 1;i <= stationsSize;i++){
        sum_pre[i] = stations[i - 1] + sum_pre[i - 1];
    }
    long long powerProvided[100000] = {0};
    //sum_pre[i] = s[0] + s[1] + ... +s[i - 1]
    for(int i = 0;i < stationsSize;i++){
        powerProvided[i] = sum_pre[min_int(i + r + 1,stationsSize)] - sum_pre[max_int(0,i - r)];
    }
    long long rr = (1ll << 40);//approx 1e12
    long long ll = 0ll;
    //we binery search it
    while(ll < rr){
        long long mid = ll + (rr - ll)/2;
        long long req = get_requried_build_count(mid,powerProvided,stationsSize,r);
        if(req > k){
            rr = mid;
        }else{
            ll = mid + 1;
        }
    }
    return ll - 1;
}
int main(){
    int station[] = {4,4,4,4};
    int size = 4;
    int r = 0;
    int k = 3;
    printf("%lld\n",maxPower(station,size,r,k));
}