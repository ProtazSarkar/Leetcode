# LeetCode 3946. Maximum Number of Items From Sale I

## Problem Description

You are given a 2D integer array `items`, where `items[i] = [factor[i], price[i]]`, and an integer `budget`.

Each item type has unlimited copies. Buying at least one copy of item type `i` earns:

- One free copy of every item type `j != i` where `factor[i]` divides `factor[j]`.
- No extra free copies by buying more copies of item type `i`.
- The same free item type can be earned multiple times from purchases of different item types.

The goal is to maximize the total number of purchased and free item copies while keeping the total purchased cost at or below `budget`.

## Key Observations

- For a purchased item type `i`, its bonus is fixed: it depends only on `factor[i]`, not on how many copies of that type are bought.
- Buying a first copy of a type should receive the bonus once.
- Additional copies of the same type cost normally and add only one purchased item each.
- If two or fewer item types do not have enough budget, the answer can include purchased copies, unlimited bonus-free copies, or both.

## Dynamic Programming Approach

Use a 1D dynamic programming array `dp`, where:

`dp[b] = maximum number of item copies obtainable with a purchased cost of at most b`

For every item type, process the first copy as a 0/1-style transition so that its bonus is applied exactly once:

```cpp
dp[b] = max(dp[b], dp[b - price] + 1 + bonus);
```

Then process unlimited extra copies as an unbounded transition:

```cpp
dp[b] = max(dp[b], dp[b - price] + 1);
```

The first-copy transition must run in descending budget order. The extra-copy transition must run in ascending budget order.

## Bonus Calculation

Before dynamic programming, calculate how many item types are multiples of each factor:

```text
bonus[factor] = number of item types j such that factor divides items[j].factor
                - 1
```

The subtraction excludes the purchased item type itself.

For example, if factors `2`, `4`, and `6` exist, buying factor `2` earns free copies of types `4` and `6`:

```text
bonus[2] = 3 - 1 = 2
```

## Algorithm

1. Find the largest factor and build a frequency array for all factors.
2. For each factor `f`, count all factors that are multiples of `f`, excluding the purchased factor itself.
3. Initialize `dp[0..budget]` with zero.
4. For every item type:
   - Skip items whose price exceeds the budget.
   - Apply the first-copy transition once with `1 + bonus`.
   - Apply the unbounded extra-copy transition with `1`.
5. Return `dp[budget]`.

## Example

```text
items  = [[2, 3], [4, 2]]
budget = 5
```

Buying factor `2` provides one free factor `4` copy. Buying factor `2` for 3 units and factor `4` for 2 units gives:

```text
Purchased copies: 2
Free copies:      1
Total:            3
```

The answer is `3`.

## Complexity

Let `n` be the number of item types, `F` be the maximum factor, and `B` be the budget.

- Bonus calculation: $O(F \log F)$ when multiples are enumerated
- Dynamic programming: $O(n \cdot B)$
- Space: $O(F + B)$
