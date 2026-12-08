class Solution(object):
    def isAnagram(self, s, t):
        counts_s = {}
        counts_t = {}
        if len(s) != len(t):
            return False

        for char in s:
            if char not in counts_s:
                counts_s[char] = 1
            else:
                counts_s[char] += 1  
        for char in t:
            if char not in counts_t:
                counts_t[char] = 1
            else:
                counts_t[char] += 1
        return counts_s == counts_t