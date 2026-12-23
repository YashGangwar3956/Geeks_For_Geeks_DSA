
class Solution {
  public:
    int longestEqualK(vector<int>& arr, int k) {
        int n = arr.size();

        long long sum = 0;
        long long maxi = 0;
        int left = 0;
        int ans = 0;

        for (int right = 0; right < n; right++) {
            sum += arr[right];
            maxi = max(maxi, (long long)arr[right]);

            while (maxi * (right - left + 1) - sum > k) {
                sum -= arr[left];
                left++;

                // Recalculate maximum in the current window
                maxi = 0;
                for (int i = left; i <= right; i++) {
                    maxi = max(maxi, (long long)arr[i]);
                }
            }

            ans = max(ans, right - left + 1);
        }

        return ans;
    }
};
