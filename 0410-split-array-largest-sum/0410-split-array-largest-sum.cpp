class Solution {
private:
    int countSubarrays(const vector<int>& nums, long long maxAllowed) {
        int pieces = 1;
        long long currSum = 0;

        for (int x : nums) {
            if (currSum + x > maxAllowed) {
                pieces++;
                currSum = x;
            } else {
                currSum += x;
            }
        }

        return pieces;
    }

public:
    int splitArray(vector<int>& nums, int k) {
        long long low = *max_element(nums.begin(), nums.end());
        long long high = 0;
        for (int x : nums) {
            high += x;
        }

        while (low <= high) {
            long long mid = low + (high - low) / 2;
            if (countSubarrays(nums, mid) <= k) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }

        return low;
    }
};