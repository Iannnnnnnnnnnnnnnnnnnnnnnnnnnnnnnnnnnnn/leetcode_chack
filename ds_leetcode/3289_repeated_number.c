/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* getSneakyNumbers(int* nums, int numsSize, int* returnSize) {
    int chacklist[100] = {0};
    for(int i = 0;i < 100;i++){
        chacklist[i] = 0;
    }
    int ix = 0;
    int* out = (int*)malloc(sizeof(int)*2);
    for(int i = 0;i < numsSize;i++){
        if(chacklist[nums[i]]){
            out[ix++] = nums[i];
        }else chacklist[nums[i]] = 1;
    }
    *returnSize = 2;
    return out;
}