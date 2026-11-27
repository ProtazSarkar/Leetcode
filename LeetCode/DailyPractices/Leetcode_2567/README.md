# LeetCode 2567 – Minimum Score by Changing Two Elements

## Problem

Given an integer array `nums`, change any two elements to any values and minimize the difference between the largest and smallest elements in the resulting array. Return that minimum difference.

## Approach: Sort and Check Three Cases

After sorting, only the elements that remain at the extremes determine the final score. Changing two values lets us remove up to two elements from the range, so there are three useful ways to distribute those changes:

1. Change the two smallest values. The remaining range is `nums[n - 1] - nums[2]`.
2. Change the two largest values. The remaining range is `nums[n - 3] - nums[0]`.
3. Change one smallest and one largest value. The remaining range is `nums[n - 2] - nums[1]`.

Take the minimum of these three ranges. This works because, after sorting, changing values at either end can only shrink the minimum-to-maximum range; changing an interior value cannot improve it more than one of these cases.

### Example

For `nums = [1, 4, 7, 8, 9]`, the sorted array is unchanged:

- Change the two smallest: `9 - 7 = 2`
- Change the two largest: `7 - 1 = 6`
- Change one at each end: `8 - 4 = 4`

The minimum score is `2`.

## Complexity

- **Time:** `O(n log n)` for sorting.
- **Extra space:** `O(1)` apart from the space used internally by the sort.
