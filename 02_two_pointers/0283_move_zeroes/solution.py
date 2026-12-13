from typing import List


class Solution:
    # 返回值 -> None：题目要求「原地修改 nums」，不需要 return 任何结果
    def moveZeroes(self, nums: List[int]) -> None:
        """
        Do not return anything, modify nums in-place instead.
        """
        # 同向快慢指针（时间 O(n)，空间 O(1)）：
        # - slow：永远指向「下一个该放非零数的位置」（slow 左边全按原顺序排好非零数）
        # - fast：从头到尾一路探路绝不回头（避免双层嵌套循环 O(n^2) 耗时 1497ms）
        slow = 0

        # range(len(nums)) 为「左闭右开」区间 [0, n)，生成 0 ~ n-1（不包含 len(nums) 本身），
        # 刚好严丝合缝覆盖数组全部有效下标；注意 range 是函数必须加括号 ()，行尾加冒号 :
        for fast in range(len(nums)):
            # 遇到非零数就换到 slow 位置，然后 slow 前进一步；遇到 0 直接跳过
            if nums[fast] != 0:
                # Python 一行原地交换（无需临时变量）；fast != slow 时交换可少一次无意义自交换
                if fast != slow:
                    nums[slow], nums[fast] = nums[fast], nums[slow]
                slow += 1

        # 附今日 Python 避坑速记：
        # 组合条件逻辑「并且」必须写 and（支持短路求值防越界），绝不要写按位与 &！
