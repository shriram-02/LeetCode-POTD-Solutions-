class Solution:
    def arrayChange(self, nums: list[int], operations: list[list[int]]) -> list[int]:
        pos = {num: i for i, num in enumerate(nums)}

        for a, b in operations:
            i = pos[a]
            nums[i] = b
            pos[b] = i
            del pos[a]

        return nums