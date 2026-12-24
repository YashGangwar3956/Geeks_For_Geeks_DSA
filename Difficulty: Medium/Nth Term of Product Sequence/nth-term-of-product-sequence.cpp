
class Solution {
  public:
    int findNthTerm(int n, vector<int>& arr) {
        const long long MOD = 1e9 + 7;

        int k = arr.size();

        if (n < k) return arr[n] % MOD;

        vector<long long> dp(n + 1, 0);

        for (int i = 0; i < k; i++) {
            dp[i] = arr[i] % MOD;
        }

        long long prod = 1;

        // Product of first k terms
        for (int i = 0; i < k; i++) {
            prod = (prod * dp[i]) % MOD;
        }

        for (int i = k; i <= n; i++) {
            dp[i] = prod;

            // Update product for the next window
            prod = (prod * dp[i]) % MOD;

            // Remove the oldest element using modular inverse
            prod = (prod * power(dp[i - k], MOD - 2, MOD)) % MOD;
        }

        return dp[n];
    }

    long long power(long long a, long long b, long long mod) {
        long long res = 1;

        while (b > 0) {
            if (b & 1) {
                res = (res * a) % mod;
            }

            a = (a * a) % mod;
            b >>= 1;
        }

        return res;
    }
};
