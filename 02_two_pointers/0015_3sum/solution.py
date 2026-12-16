from typing import List


class Solution:
    def threeSum(self, nums: List[int]) -> List[List[int]]:
        # 1. 结果本身就是二维列表，建空列表 []（绝不能写成 {} 字典，否则报 dict has no attribute 'append'）
        #    回顾 49 题：那里调用 .append() 的是字典里的 Value「groups[key]」（它本身是列表 []），不是字典 groups！
        res = []
        n = len(nums)  # 只有整数 len(nums) 才能做减法，绝不能写 nums - 1（list 不能减 int）

        # 2. 先排序 O(n log n)：相同数字自动紧挨在一起，去重和剪枝都变得极简！
        nums.sort()

        # 3. 外层固定第 1 个数 nums[i]（右边至少留 2 个位置给 left/right，所以到 n - 2）
        for i in range(n - 2):
            # 剪枝：严格大于 0（> 0，不是 >= 0，不会误杀 [0, 0, 0]！）
            # 必须用 break（保留前面已找到的 res），绝不能写 return [] 否则清空前面全部答案！
            if nums[i] > 0:
                break

            # 外层去重：若和前一个数相同，continue 跳过本轮剩余代码、直接进入下一轮 i + 1
            if i > 0 and nums[i] == nums[i - 1]:
                continue

            # 4. 内层相向左右双指针：在 [i + 1, n - 1] 区间夹逼寻找两数之和 == -nums[i]
            left, right = i + 1, n - 1
            while left < right:
                # 必须在 while 里面每轮重新计算三数和（别用 sum 当变量名，避免覆盖内置 sum()）
                total = nums[i] + nums[left] + nums[right]
                if total > 0:
                    right -= 1
                elif total < 0:
                    left += 1
                else:
                    # .append() 只能传 1 个参数，必须打包成小列表 [...]；不要写 res[].append(...)
                    res.append([nums[i], nums[left], nums[right]])

                    # 内层去重口诀：「指针往哪边走，就提前往哪边看」+ 必须加 left < right 防越界
                    # 找到一组后不能 break（同一个 nums[i] 可能对应多组答案）
                    while left < right and nums[left + 1] == nums[left]:
                        left += 1
                    while left < right and nums[right - 1] == nums[right]:
                        right -= 1

                    # 两个 while 停在最后一个重复值上，必须再各迈一步跨过去（否则死循环！）
                    left += 1
                    right -= 1

        # res 本身就是二维列表，直接 return res（不要写 list[res[]]）
        return res
