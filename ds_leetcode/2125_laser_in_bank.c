int numberOfBeams(char** bank, int bankSize) {
    int beams[500];
    int ix = 0;
    for(int i = 0;i < bankSize ;i++){
        int s_ix = 0;
        while(bank[i][s_ix] != '\0'){
            if(bank[i][s_ix] == '1')beams[ix]++;
            s_ix++;
        }
        if(beams[ix] > 0)ix++;
    }
    //skip the empty ones, beams = sum_for(i in ix,1 to ix)(beams[i]*beams[i - 1])
    int out = 0;
    for(int i = 1; i < ix ;i++){
        out+= beams[i]*beams[i - 1];
    }
    return out;
}