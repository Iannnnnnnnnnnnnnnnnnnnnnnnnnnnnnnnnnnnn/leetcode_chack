#include<stdio.h>
#include<stdlib.h>
#include<string.h>
int GCD(int a,int b){
    if(a < b)a ^= b ^= a ^= b; //swap using XOR
    //a > b
    while (b != 0){
        a = a%b;
        a ^= b ^= a ^= b; //swap using XOR
    }
    return a;
    
}
//If b is odd, we can add some "a" into every even-indexed characters using the following operations:
//rotate b
//add n*a
//rotate b until the string is back to the original arrangement. 
//All the changes can be described in (even incement,odd incement,start index) 
int strcmp_from_ixs_and_2increment(char *s,int size,int ix1,int ix2,int inc1[2],int inc2[2]){
    for(int i = 0;i < size ;i++){
        //inc[2] is {even incement,odd incement}
        //this is to compare the ith char of the changed string 
        if((((s[(ix1 + i)%size] - '0') + inc1[((ix1 + i)%size)%2])%10) > (((s[(ix2 + i)%size] - '0') + inc2[((ix2 + i)%size)%2])%10)){
            return 1;
        }else if((((s[(ix1 + i)%size] - '0') + inc1[((ix1 + i)%size)%2])%10) < (((s[(ix2 + i)%size] - '0') + inc2[((ix2 + i)%size)%2])%10)){
            return 0;
        }
    }
    return 0;
}
void strcpy_from_ix_and_2increment(char *s,int size,int ix1,int inc1[2],char *dest){
    for(int i = 0;i < size ;i++){
       dest[i] = (((s[(ix1 + i)%size] - '0') + inc1[((ix1 + i)%size)%2])%10) + '0';
    }
    dest[size] = '\0';
}
void debug_show_str(char *s,int size,int ix1,int inc1[2]){
    for(int i = 0;i < size ;i++){
        printf("%c",(((s[(ix1 + i)%size] - '0') + inc1[((ix1 + i)%size)%2])%10) + '0');
    }
    printf("\n");
}
char* findLexSmallestString(char* s, int a, int b) {
    int size = strlen(s);
    int loop_count_odd = 10/GCD(a,10);
    int loop_count_even = (b%2)?loop_count_odd:1;
    int loop_count_move = size/GCD(size - b,size);
    char* out = (char*)malloc(sizeof(char)*(size + 1));
    int min_ixs[2] = {0,0};
    int min_pos = 0;
    //we brute force to find the most small strings
    for(int i = 0;i < loop_count_odd;i++){
        for(int j = 0;j < loop_count_even;j++){
            for(int k = 0;k < loop_count_move;k++){
                int ixs[2] = {(j*a)%10,(i*a)%10};
                
                if(strcmp_from_ixs_and_2increment(s,size,min_pos,(k*(size - b))%size,min_ixs,ixs)){
                    min_ixs[0] = ixs[0];
                    min_ixs[1] = ixs[1];
                    min_pos = (k*(size - b))%size;
                }
            }
        }
    }
    strcpy_from_ix_and_2increment(s,size,min_pos,min_ixs,out);
    return out;
}
int main(){
    char* s = "5525";
    int a = 9, b = 2; 
    printf("%s",findLexSmallestString(s,a,b));
}