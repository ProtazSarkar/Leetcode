# Weekly Contest 528 – Q3: Alice-Bob Score Difference Game

## Approach: Suffix DP with Turn State

Process the array from right to left. Define `dp[i][turn]` as the final pair of scores `(Alice, Bob)` when play starts at index `i` and `turn` is the player to move (`1` for Alice, `0` for Bob). The empty suffix contributes `(0, 0)`.

At each state, consider taking either one element or, when available, two. For a move with sum `s`:

1. Advance to the suffix after the taken elements.
2. Keep the same player if `s` is not divisible by `3`; otherwise switch to the other player.
3. Add `s` to the score of the player who made the move.

Choose the move that maximizes `Alice - Bob` on Alice's turn, or minimizes it on Bob's turn. This matches both players maximizing their own scores because the sum of both final scores is always the sum of the entire array.

After filling the DP table, the requested result is `dp[0][1].Alice - dp[0][1].Bob`.

### Example

For `nums = [1, 2]`, Alice can take `1`; since it is not divisible by `3`, she moves again and takes `2`. Her score is `3`, Bob's is `0`, so the difference is `3`. Taking both at once would pass the turn to Bob and produce a worse result for Alice.

## Complexity

- **Time:** `O(n)`, with two turn states and at most two moves per state.
- **Space:** `O(n)` for the DP table.
