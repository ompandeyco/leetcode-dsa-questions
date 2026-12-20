
class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();

        long long sumMax = 0, sumMin = 0;

        vector<int> st;

        // Calculate contribution of maximum elements
        vector<int> left(n), right(n);

        // Previous Greater Element
        for (int i = 0; i < n; i++) {
            while (!st.empty() && nums[st.back()] <= nums[i]) {
                st.pop_back();
            }

            left[i] = st.empty() ? -1 : st.back();
            st.push_back(i);
        }

        st.clear();

        // Next Greater Element
        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && nums[st.back()] < nums[i]) {
                st.pop_back();
            }

            right[i] = st.empty() ? n : st.back();
            st.push_back(i);
        }

        for (int i = 0; i < n; i++) {
            sumMax += 1LL * nums[i] *
                      (i - left[i]) * (right[i] - i);
        }

        st.clear();

        // Previous Smaller Element
        for (int i = 0; i < n; i++) {
            while (!st.empty() && nums[st.back()] >= nums[i]) {
                st.pop_back();
            }

            left[i] = st.empty() ? -1 : st.back();
            st.push_back(i);
        }

        st.clear();

        // Next Smaller Element
        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && nums[st.back()] > nums[i]) {
                st.pop_back();
            }

            right[i] = st.empty() ? n : st.back();
            st.push_back(i);
        }

        for (int i = 0; i < n; i++) {
            sumMin += 1LL * nums[i] *
                      (i - left[i]) * (right[i] - i);
        }

        return sumMax - sumMin;
    }
};
