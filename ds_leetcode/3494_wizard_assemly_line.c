#include<stdio.h>
#include<stdlib.h>
long long minTime(int* skill, int skillSize, int* mana, int manaSize) {
    int total_time;
    //this is like a assembly line that does not allow conjection
    //because the time a wizard finish the work accumulate
    //we set a[0] = 0 for clearer code
    long long assembly_line[2][50];
    assembly_line[0][0] = 0;
    assembly_line[1][0] = 0;
    //init
    for(int i = 1;i <= skillSize;i++){
        assembly_line[0][i] = assembly_line[0][i - 1] +  skill[i - 1]*mana[0];
    }
    int prev = 0;
    long long timeSum = 0;
    for(int i = 2;i <= manaSize;i++){
        long long waitTime = 0;
        long long totalTime_relitive = 0;
        for(int j = 1;j <= skillSize;j++){
            //if the potion is stuck, we wait more to unstuck
            //on the jth of the assembly line
            if(totalTime_relitive < assembly_line[prev][j]){
                waitTime += (assembly_line[prev][j] - totalTime_relitive);
                totalTime_relitive = assembly_line[prev][j];
            }
            //after "unstucking" by waiting more initially, we let the jth work
            totalTime_relitive += skill[j - 1]*mana[i - 1];
            //we calculate the finish time on the way of next thing
            assembly_line[(prev + 1)%2][j] = assembly_line[(prev + 1)%2][j - 1] +  skill[j - 1]*mana[i - 1];
            
        }
        timeSum += waitTime;
        //switch between prev and current 
        prev = (prev + 1) % 2;
    }
    return timeSum + assembly_line[prev][skillSize];
}
int main(){
    int skill[] = {1,5,2,4};
    int mana[] = {5,1,4,2};
    int skillsize = 4;
    int manaSize = 4;
    printf("%d",minTime(skill,skillsize,mana,manaSize));
}