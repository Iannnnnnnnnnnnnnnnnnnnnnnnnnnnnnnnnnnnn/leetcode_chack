#include<stdio.h>
#include<stdlib.h>
int countUnguarded(int m, int n, int** guards, int guardsSize, int* guardsColSize, int** walls, int wallsSize, int* wallsColSize) {
    char ** map = (char**)malloc(sizeof(char*)*(m + 2));
    //place the map into a walled frame
    for(int i = 0;i <= (m + 1);i++){
        map[i] = (char*)malloc(sizeof(char)*(n + 2));
        for(int j  = 0;j <= (n + 1);j++){
            if((i == 0) || (j == 0) || (i == (m + 1)) || (j == (n + 1))){
                map[i][j] = -1;
            }else{
                map[i][j] = 0;
            }
        }
    }
    
    for(int i = 0;i < wallsSize;i++){
        map[walls[i][0] + 1][walls[i][1] + 1] = -1;    
    }
    int dir[4][2] = {{0,1},{1,0},{0,-1},{-1,0}};
    for(int i = 0;i < guardsSize;i++){
        map[guards[i][0] + 1][guards[i][1] + 1] = -1;
    }
    //mark all the guarded squere
    for(int i = 0;i < guardsSize;i++){
        for(int j = 0;j < 4;j++){
            int i_ix = guards[i][0] + 1 + dir[j][0],j_ix = guards[i][1] + 1 + dir[j][1];
            while (map[i_ix][j_ix] != -1){
                map[i_ix][j_ix] = 1;
                i_ix += dir[j][0];
                j_ix += dir[j][1];
            }
        }
    }
    int count = 0;
    //count all unmarked
    for(int i = 1;i <= m;i++){
        for(int j  = 1;j <= n;j++){
            count += (map[i][j] == 0);
        }
    }
    for(int i = 0;i <= (m + 1);i++){
        free(map[i]);
    }
    free(map);
    return count;
}
