#include <algorithm>
#include <climits>
#include <vector>

using namespace std;

class Solution {
    vector<long long> memo;
    long long neg_inf = LLONG_MIN / 4;

    long long solve(int i, const vector<vector<int>>& tree,
                    const vector<int>& op, const vector<int>& score) {
        if (tree[i].empty()) {
            return score[i];
        }
        if (memo[i] != neg_inf) {
            return memo[i];
        }

        long long base = score[i];
        long long child_sum = 0;
        long long mn = LLONG_MAX;

        for (int v : tree[i]) {
            long long ch_mx_score = solve(v, tree, op, score);
            child_sum += ch_mx_score;
            mn = min(mn, ch_mx_score);
        }

        if (op[i] == 0) {
            if (mn >= 0) {
                return memo[i] = base + child_sum;
            } else {
                return memo[i] = base + (child_sum - mn);
            }
        } else {
            return memo[i] = base + (child_sum - mn);
        }
    }

public:
    long long maxScore(const vector<int>& parent, const vector<int>& op,
                       const vector<int>& score) {
        int n = static_cast<int>(parent.size());
        if (n == 0) return 0;

        memo.assign(n, neg_inf);
        vector<vector<int>> tree(n);

        for (int i = 0; i < n; ++i) {
            int u = parent[i];
            if (u == -1) continue;
            tree[u].push_back(i);
        }

        return solve(0, tree, op, score);
    }
};