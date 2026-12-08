class Solution:
    def firstUniqChar(self, s: str) -> int:
        counts = {}

        for char in s:
            counts[char] = counts.get(char, 0) + 1

        for char, count in counts.items():
            if count == 1:
                return s.index(char)
        return -1