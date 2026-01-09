#include<stdio.h>
#include<stdlib.h>
int maxOperations(char* s) {
    int ix = 1;
    int number_accumed = 0;
    int is_1 = 0;
    int out = 0;
    //its like accuming 1 for the biggerst to move 1 in the most inefficient way
    //from the front of the bit string, we do the opreration 
    //ex:
    //for (a 1s),0,0,...,(b 1s),0,...
    //we move (a 1s) first which cost a
    //them move a + b together
    if(s[0] == '1')is_1 = 1;        //if the front is 1
    while(s[ix] != '\0'){
        if(s[ix - 1] == s[ix]){
            number_accumed += is_1;
            ix++;
            continue;
        }
        if(s[ix - 1] == '1'){
            number_accumed += 1;
            is_1 = 0;
            out += number_accumed;
        }else{
            is_1 = 1;
        }
        ix++;
    }
    return out;
}
int main(){
    char* s = "1001101";
    printf("%d",maxOperations(s));
}