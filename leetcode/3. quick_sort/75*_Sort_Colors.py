class Solution:
    def sortColors(self, nums: list[int]) -> None:
        low = 0
        i = 0
        high = len(nums) - 1
        while i <= high:
            if nums[i] == 1:
                i += 1
            elif nums[i] == 0:
                nums[low], nums[i] = nums[i], nums[low]
                low += 1
                i += 1
            else:
                nums[high], nums[i] = nums[i], nums[high]
                high -= 1