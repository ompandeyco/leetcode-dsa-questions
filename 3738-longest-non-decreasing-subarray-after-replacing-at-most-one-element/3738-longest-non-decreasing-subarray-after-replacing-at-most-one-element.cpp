
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 1), right(n, 1);

        // Non-decreasing subarray ending at i
        for (int i = 1; i < n; i++) {
            if (nums[i] >= nums[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Non-decreasing subarray starting at i
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 1;

        for (int i = 0; i < n; i++) {

            // Replace current element and extend left
            ans = max(ans, (i > 0 ? left[i - 1] : 0) + 1);

            // Replace current element and extend right
            ans = max(ans, 1 + (i + 1 < n ? right[i + 1] : 0));

            // Connect left and right parts
            if (i > 0 && i < n - 1 &&
                nums[i - 1] <= nums[i + 1]) {

                ans = max(ans, left[i - 1] + 1 + right[i + 1]);
            }
        }

        return ans;
    }
};
