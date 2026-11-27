# Weekly Contest 528 – Q2: Maximize the Score of a Rooted Tree

## Problem

Given a rooted tree with root `0`, each node has a score and an operation flag. Every non-leaf node must be processed once:

- If `op[i] == 0`, it may zero the entire subtree of at most one child.
- If `op[i] == 1`, it must zero the entire subtree of exactly one child.

Return the maximum possible sum of node scores after all operations.

## Approach: Bottom-Up Tree DP

For each node `i`, define `dp[i]` as the maximum score obtainable from the subtree rooted at `i`, assuming that subtree has not been zeroed by its parent.

For a leaf, `dp[i] = score[i]`. For a non-leaf, first add the node's own score to the best score of every child subtree:

```text
base = score[i]
childSum = sum(dp[child])
minChild = minimum dp[child]
```

Zeroing a child's subtree removes that child's entire `dp` contribution. To maximize the total, if a child must be chosen, choose the one with the smallest `dp`:

- **`op[i] == 1`:** exactly one child must be zeroed, so `dp[i] = base + childSum - minChild`.
- **`op[i] == 0`:** zero a child only when doing so improves the score. Thus `dp[i] = base + childSum - min(0, minChild)`.

Build a child adjacency list from `parent`, then evaluate the recurrence with DFS starting at node `0`. The answer is `dp[0]`.

### Example

```text
parent = [-1, 0, 0]
op     = [ 1, 0, 0]
score  = [ 5,-3, 4]
```

The root must zero exactly one child's subtree. Zeroing the child with score `-3` leaves `5 + 4 = 9`, which is better than zeroing the child with score `4`.

## Correctness Intuition

Each child subtree can be optimized independently before considering the parent's choice. The parent only decides whether to keep each child's resulting contribution or remove one entire contribution. Therefore, a required removal should target the smallest child DP value; an optional removal is worthwhile only if that value is negative.

## Complexity

- **Time:** `O(n)`, since every node and edge is processed once.
- **Space:** `O(n)` for the child adjacency list and memoized results, plus up to `O(n)` DFS recursion depth.
