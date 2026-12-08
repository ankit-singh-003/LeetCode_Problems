class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        long long totalSum = 0;
        long long prefixSum = 0;

        int n = nums.size();
        int ans = 0;
        long long minDiff = LLONG_MAX;

        // Calculate total sum
        for (int num : nums) {
            totalSum += num;
        }

        for (int i = 0; i < n; i++) {
            prefixSum += nums[i];

            // Average of left part
            long long leftAvg = prefixSum / (i + 1);

            // Average of right part
            long long rightAvg = 0;

            if (i != n - 1) {
                rightAvg = (totalSum - prefixSum) / (n - i - 1);
            }

            // Calculate absolute difference
            long long diff = abs(leftAvg - rightAvg);

            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }
        }

        return ans;
    }
};