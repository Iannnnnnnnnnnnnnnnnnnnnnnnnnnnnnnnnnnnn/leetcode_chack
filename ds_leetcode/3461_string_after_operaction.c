#include<stdbool.h>
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
bool hasSameDigits(char* s) {
    int size = strlen(s);
    //simuilate the process
    for(int i = 0;i < (size - 2);i++){
        s[i] = '0';
        for(int j = 0; j < size - i - 1;j++){
            s[j] = ((s[j] - '0' + s[j + 1] - '0')%10 + '0');
        }
        //printf("%s",s);
    }
    return (s[0] == s[1]);

}
int main(){
    char a[5] = "1234";
    printf("%d",hasSameDigits(a));
}