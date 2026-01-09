#include<stdio.h>
#include<stdlib.h>
#include<string.h>
/**
 * Note: The returned array must be malloced, assume caller calls free().
*/
//a frequency map of each word
typedef struct counting{
    int count_char[26];
}counting;
int counting_init(counting* c,char* s){
    for(int i = 0;i < 26;i++){
        c->count_char[i] = 0;
    }
    int ix = 0;
    while (s[ix] != '\0'){
        c->count_char[s[ix++] - 'a']++;
    }
    //we return the length as well
    return ix;
}
//if two frequency maps match, two words is anagrams of each other 
int counting_equal(counting* a,counting* b){
    for(int i = 0;i < 26;i++){
        if(a->count_char[i] != b->count_char[i])return 0;
    }
    return 1;
}
char** removeAnagrams(char** words, int wordsSize, int* returnSize) {
    int* tmp = (int*)malloc((wordsSize)*sizeof(int));
    int* tmp_size = (int*)malloc((wordsSize)*sizeof(int));
    int ix = 1;
    tmp[0] = 0;
    counting* count_chars = (counting*)malloc(sizeof(counting)*(wordsSize));
    counting* prev  = count_chars;
    int s_size = counting_init(count_chars,words[0]);
    tmp_size[0] = s_size;
    for(int i = 1;i < wordsSize;i++){
        int s_size = counting_init(count_chars + i,words[i]);
        if(counting_equal(prev,count_chars + i))continue;
        tmp_size[ix] = s_size;
        tmp[ix] = i;
        ix++;
        prev = count_chars + i;
    }
    char** out = malloc(sizeof(char*)*ix);
    for(int i = 0;i < ix;i++){  
        out[i] = (char*)malloc(sizeof(char)*(tmp_size[i] + 1));
        strcpy(out[i],words[tmp[i]]);
    }
    *returnSize = ix;
    return out;
}
int main(){
    char* words[3] = {"a","b","a"};
    int size = 3;
    int ret = 0;
    char** s = removeAnagrams(words, size, &ret);
    for (size_t i = 0; i< ret ;i++){
            printf("%s\n",s[i]);
    }
    
}