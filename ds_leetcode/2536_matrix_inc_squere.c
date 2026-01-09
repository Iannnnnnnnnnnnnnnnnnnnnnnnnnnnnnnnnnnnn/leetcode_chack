#include<stdio.h>
#include<stdlib.h>
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** rangeAddQueries(int n, int** queries, int queriesSize, int* queriesColSize, int* returnSize, int** returnColumnSizes) {
    int** inc_step = (int**)calloc((n+1),sizeof(int*));
    for(int i = 0;i <= n;i++){
        inc_step[i] = (int*)calloc(n + 1,sizeof(int));
        //inc_step[i] = array[i] - array[i - 1]
    }
    //{i1,j1,i2,j2}
    //record the increace at each row
    for(int i = 0;i < queriesSize;i++){
        inc_step[queries[i][0]][queries[i][1] + 1] += 1;
        for(int j = queries[i][1] + 1;j <= queries[i][3] + 1;j++){
            inc_step[queries[i][0]][j] += 1;
            inc_step[queries[i][1] + 1][j] -= 1;
            //increase after
        }
    }/*
    for(int i = 0;i <= n;i++){
        for(int j = 0;j <= n;j++){
            printf("%d",inc_step[i][j]);
        }
        printf("\n");
    }*/
    int* reColSize = (int*)calloc((n),sizeof(int));
    for(int i = 0;i < n;i++)reColSize[i] = n;
    *returnColumnSizes = reColSize;
    *returnSize = n;
    int** out = (int**)calloc((n),sizeof(int*));
    for(int i = 0;i < n;i++){
        out[i] = (int*)calloc(n,sizeof(int));
    }
    for(int i = 1;i <= n;i++){
        int accumalated_num = inc_step[i][0];
        for(int j = 1; j <= n;j++){
            out[i - 1][j - 1] = accumalated_num;
            accumalated_num += inc_step[i][j];
        }
    }
    for(int i = 0;i <= n;i++)free(inc_step[i]);
    free(inc_step);
    return out;
}
int main(){
    int n = 3;
}