class Solution(object):
    def mySqrt(self, x):
        low = 0
        high = x
        while low <= high:
            mid = (low + high) // 2
            square = mid * mid
            if square > x:
                high = mid - 1
            else:
                low = mid + 1
        return low - 1