class Solution(object):
    def canConstruct(self, ransomNote, magazine):
        available = {}
        for char in magazine:
            available[char] = available.get(char, 0) + 1
        
        for char in ransomNote:
            available[char] = available.get(char, 0) - 1
            if available[char] < 0:
                return False
        return True