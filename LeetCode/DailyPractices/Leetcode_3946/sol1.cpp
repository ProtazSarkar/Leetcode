#include <iostream>
#include <sstream>

// Containers
#include <vector>
#include <string>
#include <queue>
#include <stack>
#include <deque>
#include <list>

// Associative Containers (Trees/Hashes)
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>

// Algorithms & Utilities
#include <algorithm>
#include <numeric>
#include <climits>
#include <cmath>

using namespace std;

class Solution {
    int solve(
        int i,int budget,int already_taken,
        vector<vector<int>>& items,
        vector<int>& free_item,
        vector<vector<vector<int>>>& memo
    ){
        if(budget <= 0 || i >= items.size()){
            return 0;
        }

        if(memo[i][budget][already_taken] != -1){
            return memo[i][budget][already_taken];
        }
        
        int take = 0;
        if(items[i][1] <= budget){
            if(already_taken == 0){
                take += 1 + free_item[i] + solve(i,budget-items[i][1],1,items,free_item,memo);
            }else{
                take += 1 + solve(i,budget-items[i][1],1,items,free_item,memo);
            }
        }

        int skip = solve(i+1,budget,0,items,free_item,memo);

        return memo[i][budget][already_taken] = max(skip,take);
    }
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> free_item(n,0);

        for(int i=0;i<n;i++){
            int fac = items[i][0];
            int cnt = 0;

            for(int j=0;j<n;j++){
                int facj = items[j][0];
                if(i != j && fac % facj == 0){
                    cnt ++;
                }
            }

            free_item[i] = cnt;
        }

        vector<vector<vector<int>>> memo(n,vector<vector<int>>(budget+1,vector<int>(2,-1)));
        return solve(0,budget,0,items,free_item,memo);
    }
};