from typing import List


# LeetCode 为「核心代码模式」：后台已写好 main 与输入输出，无需 input()/print()
# 注意：在 LeetCode 网页必须选 Python3（Python 是 Python 2，不支持类型注解语法）
class Solution:
    # 1. class 里的普通方法第一个参数必须是 self（类似 C++ 的 this，不可删除）
    # 2. Python 用冒号「:」+ 4 空格缩进代替 C/C++ 的大括号 { }，行尾不写分号「;」
    # 3. nums: List[int] 和 -> List[int] 是类型提示（Type Hint）
    def twoSum(self, nums: List[int], target: int) -> List[int]:
        # dict 字典即哈希表（Key -> Value 键值对储物柜）：Key 存数值，Value 存下标
        # 底层通过「桶数组 + 哈希函数」一步算地址定位，平均查询/插入均为 O(1)
        # Python 是动态类型语言，直接赋值即可，不能写 int i, j 声明类型
        seen = {}

        # enumerate(nums) 每次同时吐出 (下标 i, 元素值 num)，等价于：
        #   for i in range(len(nums)): num = nums[i]
        # 注意：不能写 for i, num in len(nums)（len(nums) 只是单个整数，不可遍历）
        for i, num in enumerate(nums):
            need = target - num

            # 必须「先查，再存」：避免当前元素自己配对自己（如 target=6, num=3），
            # 同时能正确处理重复数字配对（如 nums=[3, 3], target=6）
            if need in seen:
                # 直接返回列表，Python 自动管理内存且列表自带长度，无需 malloc 和 returnSize
                return [seen[need], i]

            seen[num] = i

        # Python 没有 NULL（空值是 None），返回列表的函数兜底写 return []
        return []
