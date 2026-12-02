class Solution:
    def smallestStringWithSwaps(self, s: str, pairs: list[list[int]]) -> str:
        from collections import defaultdict

        n = len(s)
        parent = list(range(n))

        def find(x):
            if parent[x] != x:
                parent[x] = find(parent[x])
            return parent[x]

        def union(a, b):
            pa = find(a)
            pb = find(b)

            if pa != pb:
                parent[pa] = pb

        for a, b in pairs:
            union(a, b)

        groups = defaultdict(list)

        for i in range(n):
            groups[find(i)].append(s[i])

        for group in groups.values():
            group.sort(reverse=True)

        ans = []

        for i in range(n):
            root = find(i)
            ans.append(groups[root].pop())

        return ''.join(ans)