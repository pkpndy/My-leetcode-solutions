
// Elements smaller than or equal to the pivot go to its left.
// Elements greater than the pivot go to its right.
// The pivot reaches its correct sorted position.

int pivot = 1;
int low=0, mid=0, high=nums.size()-1;
while(mid<=high)  {
    if(nums[mid]<pivot) {
        swap(nums[low], nums[mid]);
        low++; mid++;
    }
    else if (nums[mid]==pivot) {
        mid++;
    }
    else {
        swap(nums[mid], nums[high]);
        high--;
    }
}
return;