import math

class Solution:
    def nthUglyNumber(self, n: int, a: int, b: int, c: int) -> int:
        def lcm(x, y):
            return x * y // math.gcd(x, y)
        
        ab = lcm(a, b)
        ac = lcm(a, c)
        bc = lcm(b, c)
        abc = lcm(a, bc)
        
        low, high = 1, 2 * 10**9
        
        while low < high:
            mid = low + (high - low) // 2
            
            # Principle of Inclusion-Exclusion to find count of ugly numbers <= mid
            count = (mid // a + mid // b + mid // c 
                     - mid // ab - mid // ac - mid // bc 
                     + mid // abc)
            
            if count >= n:
                high = mid
            else:
                low = mid + 1
                
        return low