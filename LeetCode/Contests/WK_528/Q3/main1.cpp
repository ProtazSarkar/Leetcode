#include <iostream>
#include <sstream>

// Containers
#include <vector>
using namespace std;

class Solution {
    struct score{
        long long alice;
        long long bob;
    };

    vector<vector<score>> memo;
    vector<vector<int>> vis;

    score solve(int i,int turn,vector<int>& nums){
        int n = nums.size();
        if(i >= n){
            return {0,0};
        }

        if(vis[i][turn]){
            return memo[i][turn];
        }

        bool alice_turn = (turn == 1);
        long long bestDiff = (alice_turn) ? LLONG_MIN /4 : LLONG_MAX/4;
        score best_score = {0,0};

        auto considerMove = [&](int taken_sum,int next_idx){
            int next_turn = (taken_sum % 3 == 0) ? (1-turn) : turn;
            score rem = solve(next_idx,next_turn,nums);

            long long a = rem.alice + (alice_turn ? taken_sum : 0);
            long long b = rem.bob + (!alice_turn ? taken_sum : 0);

            long long diff = a - b;
            if(alice_turn){
                if(diff > bestDiff){
                    // alice turn he tries to increase the diff
                    bestDiff = diff;
                    best_score = {a,b};
                }
            }else{
                if(diff < bestDiff){
                    // bob turn he tries to reduce the diff
                    bestDiff = diff;
                    best_score = {a,b};
                }
            }
        };

        // option 1 : take one
        long long s1 = nums[i];
        considerMove(s1,i+1);

        if(i+1 < n){
            long long s2 = nums[i] + nums[i+1];
            considerMove(s2,i+2);
        }

        vis[i][turn] = 1;
        return memo[i][turn] = best_score;
    }
public:
    long long maxDifference(vector<int>& nums) {
        int n = nums.size();
        memo.assign(n,vector<score>(2,{0,0}));
        vis.assign(n,vector<int>(2,0));

        score s = solve(0,1,nums);
        return s.alice - s.bob;
    }
};