class Solution:
    def appealSum(self, s: str) -> int:
        last = [-1] * 26
        total = 0
        curr = 0

        for i, ch in enumerate(s):
            idx = ord(ch) - ord('a')
            curr += i - last[idx]
            last[idx] = i
            total += curr

        return total