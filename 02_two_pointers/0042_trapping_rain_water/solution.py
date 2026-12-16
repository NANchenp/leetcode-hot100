from typing import List


class Solution:
    def trap(self, height: List[int]) -> int:
        # 核心思想：「按每一列单独算水」+「相向左右双指针」（时间 O(n)，空间 O(1)）
        #
        # 为什么「只从左往右找更高的波峰」会卡住？
        #   反例 [5, 0, 2, 0, 3]：左墙 5 是全场最高，往右到头也没找到 >= 5 的墙，
        #   但右边有 3 兜底依然能接 7 格水 -> 因此必须「左右两头一起向中间夹逼」！
        #
        # 任意第 i 列头顶的接水量（木桶效应）：
        #   water[i] = min(左侧最高墙, 右侧最高墙) - height[i]
        #   （首尾下坡套公式刚好是 height[i] - height[i] = 0，天然免特判！）
        left, right = 0, len(height) - 1
        left_max, right_max = 0, 0
        ans = 0  # 变量名用 ans 避免覆盖 Python 内置函数 sum()

        while left < right:
            left_max = max(left_max, height[left])
            right_max = max(right_max, height[right])

            # 谁的历史最高墙更矮，就立刻结算哪一列（和 11 题「谁矮移谁」一脉相承）：
            # 若 left_max < right_max：
            #   left 列的真正左最高 = left_max，而它的真正右最高 >= right_max > left_max，
            #   所以短板 100% 确定就是 left_max！立刻结算并右移 left
            if left_max < right_max:
                ans += left_max - height[left]
                left += 1
            else:
                # 同理，此时 right 列的短板 100% 确定就是 right_max！立刻结算并左移 right
                ans += right_max - height[right]
                right -= 1

        return ans
