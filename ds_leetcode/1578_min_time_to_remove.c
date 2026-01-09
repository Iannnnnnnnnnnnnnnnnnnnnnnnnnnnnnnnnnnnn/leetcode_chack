//to make the rope not contain consecutive balloons with same color
//we need to keep only one, to say it differently, remove the rest
//the optimal strategy is spare the one with largest time to remove
int minCost(char* colors, int* neededTime, int neededTimeSize) {
    int sum = neededTime[0];
    int max_interval = neededTime[0];
    int out = 0;
    for(int i = 1;i < neededTimeSize ;i++){
        if(colors[i] != colors[i - 1]){
            out += (sum - max_interval);
            sum = neededTime[i];
            max_interval = neededTime[i];
        }else{
            if(max_interval < neededTime[i])max_interval = neededTime[i];
            sum+= neededTime[i];
        }
    }
    out += (sum - max_interval);
    return out;
}