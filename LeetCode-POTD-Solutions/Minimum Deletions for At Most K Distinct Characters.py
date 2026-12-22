class Solution:
    def minDeletion(self, s: str, k: int) -> int:
        freq = sorted([s.count(c) for c in set(s)])

        return sum(freq[:max(0, len(freq) - k)])