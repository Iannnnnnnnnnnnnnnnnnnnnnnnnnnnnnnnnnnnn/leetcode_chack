#include<stdio.h>
#include<stdlib.h>
#include<string.h>
int countPalindromicSubsequence(char* s) {
    int size = strlen(s);
    int out = 0;
    for(int i = 'a';i <= 'z'; i++){
        int charIx[2] = {0,size - 1};
        //find 2 position: the lead char i,and the last char i;
        while ((charIx[0] < size) && (s[charIx[0]] != i)){
            charIx[0]++;
        }
        if(charIx[0] >= size)continue;      //doesn't have char i
        while ((charIx[1] >= 0) && (s[charIx[1]] != i)){
            charIx[1]--;
        }
        if((charIx[1] - charIx[0]) < 1)continue;    //the positions are too close to have some chars in the middle.ex:k(ix0 and ix1)/k(ix0)k(ix1) 
        int uniqueChar = 0; //bit mask to see the number of unique chars between 2 characters 
        for(int j = charIx[0] + 1;j < charIx[1];j++){
            if(((1 << (s[j] - 'a')) & (uniqueChar)) == 0){
                out++;
                uniqueChar |= (1 << (s[j] - 'a'));
            }
        }
    }   
    return out;
}