#include <climits>
#include <vector>

using namespace std;

class Solution {
    struct Score {
        long long alice;
        long long bob;
    };

public:
    long long maxDifference(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n == 0) return 0;

        vector<vector<Score>> dp(n, vector<Score>(2, {0, 0}));

        auto getRem = [&](int idx, int t) -> Score {
            if (idx >= n) return {0, 0};
            return dp[idx][t];
        };

        for (int i = n - 1; i >= 0; --i) {
            for (int turn = 0; turn <= 1; ++turn) {
                bool aliceTurn = (turn == 1);
                long long bestDiff = aliceTurn ? (LLONG_MIN / 4) : (LLONG_MAX / 4);
                Score bestScore = {0, 0};

                auto considerMove = [&](long long takenSum, int nextIdx) {
                    int nextTurn = (takenSum % 3 == 0) ? (1 - turn) : turn;
                    Score rem = getRem(nextIdx, nextTurn);

                    long long a = rem.alice + (aliceTurn ? takenSum : 0);
                    long long b = rem.bob + (!aliceTurn ? takenSum : 0);
                    long long diff = a - b;

                    if (aliceTurn) {
                        if (diff > bestDiff) {
                            bestDiff = diff;
                            bestScore = {a, b};
                        }
                    } else {
                        if (diff < bestDiff) {
                            bestDiff = diff;
                            bestScore = {a, b};
                        }
                    }
                };

                // Option 1: take 1 element
                long long s1 = nums[i];
                considerMove(s1, i + 1);

                // Option 2: take 2 elements
                if (i + 1 < n) {
                    long long s2 = s1 + nums[i + 1];
                    considerMove(s2, i + 2);
                }

                dp[i][turn] = bestScore;
            }
        }

        return dp[0][1].alice - dp[0][1].bob;
    }
};