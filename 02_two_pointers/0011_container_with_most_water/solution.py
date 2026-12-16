from typing import List


class Solution:
    def maxArea(self, height: List[int]) -> int:
        # 相向左右双指针（时间 O(n)，空间 O(1)）：
        # - 初始把 left 放最左、right 放最右（此时底宽最大）
        # - 为什么不能用双层循环暴力解？n 最大 10^5，O(n^2) 会直接超时（TLE）
        left, right = 0, len(height) - 1
        best = 0

        # 习惯用「left < right」而非「left != right」：
        # 防止遇到空数组（left=0, right=-1）或跨步移动擦肩而过时触发死循环越界
        while left < right:
            # 1. 顺序铁律：必须「先算当前 (left, right) 的面积，再移动指针」，
            #    否则会直接漏掉最宽的初始位置 (0, n - 1)！
            # 2. 语法铁律：取列表下标必须用方括号 []，写成 height(left) 会报
            #    TypeError: 'list' object is not callable（列表对象不可调用）
            area = min(height[left], height[right]) * (right - left)
            best = max(best, area)

            # 3. 贪心移动核心（木桶效应）：谁矮移动谁！
            #    往里缩 1 格底宽必然减 1；若移动长板，新高度受限于短板绝不会变大，面积只会变小；
            #    只有移动短板，才有可能遇到更高的板子撑出更大面积！
            if height[left] < height[right]:
                left += 1
            else:
                right -= 1

        return best
