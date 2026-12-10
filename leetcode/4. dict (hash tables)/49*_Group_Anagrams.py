class Solution:
    def groupAnagrams(self, strs: list[str]) -> list[list[str]]:
        dict_str = {}
        for word in strs:
            sorted_word = "".join(sorted(word))
            dict_str[sorted_word] = dict_str.get(sorted_word, []) + [word]
        return list(dict_str.values())