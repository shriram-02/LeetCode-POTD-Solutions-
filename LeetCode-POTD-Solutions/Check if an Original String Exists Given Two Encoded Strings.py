@cache
def lengths(run):  # every length a run of digits can stand for
    return frozenset({int(run)} | {x + y for k in range(1, len(run)) for x in lengths(run[:k]) for y in lengths(run[k:])})


class Solution:
    def possiblyEquals(self, s1: str, s2: str) -> bool:
        a, b = ([lengths(t) if t.isdigit() else t for t in re.findall(r"\d+|[a-z]", s)] for s in (s1, s2))
        n1, n2 = len(a), len(b)
        ZERO = 1 << 1000  # bit 1000 + d is set when s1 can be ahead by d
        NEG, POS = ZERO - 1, ZERO - 1 << 1001  # s2 is ahead, s1 is ahead
        dp = [[0] * (n2 + 1) for _ in range(n1 + 1)]
        dp[0][0] = ZERO
        for i, j in product(range(n1 + 1), range(n2 + 1)):
            m = dp[i][j]
            if not m:
                continue  # nothing reached this pair
            if i < n1:
                if type(a[i]) is str:
                    dp[i + 1][j] |= (m & NEG) << 1  # the letter fills one unknown of s2
                    if j < n2 and a[i] == b[j]:
                        dp[i + 1][j + 1] |= m & ZERO  # two known letters meet
                elif low := m & (NEG | ZERO):  # s1 reads a number, only when it is not ahead
                    for v in a[i]:
                        dp[i + 1][j] |= low << v
            if j < n2:
                if type(b[j]) is str:
                    dp[i][j + 1] |= (m & POS) >> 1
                elif high := m & (POS | ZERO):
                    for v in b[j]:
                        dp[i][j + 1] |= high >> v

        return dp[n1][n2] & ZERO > 0