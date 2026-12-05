class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {

        //pq defaults to descending order, for ascending order do this
        priority_queue<int, vector<int>, greater<int>> pq;

        for(int i=0; i<nums.size(); i++) {
            pq.push(nums[i]); //first we push the new element to its desired position
            if(pq.size()>k) { //then we check if the size of pq increased
                pq.pop();
            }
        }
        return pq.top();
    }
};

//below is the sliding window approach that uses O(1) space
class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        int targetIndex = k-1;
        int n=nums.size();
        int l=0, r=n-1;
        
        //we will solve this question by dividing into three windows
        //[greaterThan][equalTo(means repeating)][lessThan]
        while(l<=r) {
            // l+(r-l)/2 so that there's no integer overflow for large l and r values
            int pivot=nums[l+(r-l)/2]; //we start by taking the middle number as the pivot 
            int i=l;
            int greaterThan=l, lessThan=r; //the greater and lesser window start at left and right

            while(i<=lessThan) { //we check till lessThan because after it are the elements we sent there
                if(nums[i] > pivot) { //if the current element is greater than pivot
                    swap(nums[greaterThan], nums[i]);
                    greaterThan++; i++;
                } else if (nums[i] < pivot) { //if the curr element is smaller than pivot
                    swap(nums[lessThan], nums[i]);
                    lessThan--; //we dont increment i because we dont know what element we got in the place of i after the swap hence we need to re-examine
                } else {
                    i++;
                }
            }
            // Regions:
            // [l, gt-1]  -> greater than pivot
            // [gt, lt]   -> equal to pivot
            // [lt+1, r]  -> smaller than pivot

            //now check in which region the target lies
            if(targetIndex < greaterThan) {
                r=greaterThan-1;
            } else if(targetIndex > lessThan) {
                l=lessThan+1;
            } else {
                return nums[targetIndex];
            }
        }
        return -1;
    }
};