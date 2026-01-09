#include<stdio.h>
#include<stdlib.h>
int maximumEnergy(int* energy, int energySize, int k) {
    //brute force: get every start point and linear search
    //time complexity O(N^2/k)
    //if k = 2 energy get form starting at n is the sum of the energy starting from n + k and the energy which magician at position n give
    //so use dp to speed up: time complexity O(N)
    int* sumEnergy = (int*)malloc(sizeof(int)*energySize);
    int max_energy_point = energySize - 1;
    for(int i = energySize - 1;i >= 0;i--){
        sumEnergy[i] = energy[i];
        if((i + k) < energySize)sumEnergy[i] += sumEnergy[i + k];
        //get maximum on the way
        if(sumEnergy[max_energy_point] < sumEnergy[i]){
            max_energy_point = i;
        }
    }
    int max_ = sumEnergy[max_energy_point];
    free(sumEnergy);
    return max_;
}
int main(){
    int en[] = {5, 2, -10, -5,1};
    int size = 5;
    printf("%d",maximumEnergy(en,size,3));
}