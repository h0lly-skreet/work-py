class Solution:
    def firstBadVersion(self, n: int) -> int:
        low = 1
        high = n
        while low <= high:
            mid = (low + high) // 2
            is_bad_version = isBadVersion(mid)
            if is_bad_version:
                high = mid - 1
            else:
                low = mid + 1
        return low