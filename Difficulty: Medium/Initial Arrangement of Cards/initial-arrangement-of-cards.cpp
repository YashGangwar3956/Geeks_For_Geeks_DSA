class Solution {
  public:
    struct Fenwick {
        int n;
        vector<int> bit;

        Fenwick(int n) {
          this->n = n;
          bit.assign(n + 1, 0);

          for (int i = 1; i <= n; i++) {
            add(i, 1);
          }
        }

        void add(int i, int val) {
          while (i <= n) {
            bit[i] += val;
            i += i & -i;
          }
        }

        int kth(int k) {
          int pos = 0;

          for (int i = 1 << 17; i > 0; i >>= 1) {
            if (pos + i <= n && bit[pos + i] < k) {
              k -= bit[pos + i];
              pos += i;
            }
          }

          return pos + 1;
        }
    };
    vector<int> rotation(int n) {
      // code here
      Fenwick fw(n);

      vector<int> ans(n);
      int start = 0;

      for (int k = 1; k <= n; k++) {

        int m = n - k + 1;

        int pos = (start + k) % m;

        int idx = fw.kth(pos + 1);

        ans[idx - 1] = k;

        fw.add(idx, -1);

        if (m > 1) {
          start = pos % (m - 1);
        }
      }

      return ans;
    }
};