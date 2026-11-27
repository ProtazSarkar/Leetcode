#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = static_cast<int>(items.size());
        int max_fac = 0;
        for (const auto& it : items) {
            max_fac = max(max_fac, it[0]);
        }

        // Count how many items have each factor
        vector<int> freq(max_fac + 1, 0);
        for (const auto& it : items) {
            ++freq[it[0]];
        }

        // For each factor f, count all items with factor = k * f (k >= 1), excluding one self-copy
        vector<int> mult_cnt(max_fac + 1, 0);
        for (int f = 1; f <= max_fac; ++f) {
            if (freq[f] == 0) {
                continue;
            }
            int total = 0;
            for (int m = f; m <= max_fac; m += f) {
                total += freq[m];
            }
            mult_cnt[f] = total - 1;
        }

        // 1D DP: dp[b] = max items obtainable with budget b
        vector<int> dp(budget + 1, 0);

        for (const auto& it : items) {
            int fac = it[0];
            int price = it[1];
            if (price > budget) {
                continue;
            }
            int bonus = mult_cnt[fac];

            // 1. First copy (0/1 step: applies bonus once)
            for (int b = budget; b >= price; --b) {
                dp[b] = max(dp[b], dp[b - price] + 1 + bonus);
            }

            // 2. Extra copies (unbounded step: +1 item per purchase)
            for (int b = price; b <= budget; ++b) {
                dp[b] = max(dp[b], dp[b - price] + 1);
            }
        }

        return dp[budget];
    }
};