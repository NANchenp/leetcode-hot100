from typing import List


class Solution:
    def longestConsecutive(self, nums: List[int]) -> int:
        # 1. 把数组放进哈希集合 set：
        #    - 自动去重（如 [1, 2, 2, 3] -> {1, 2, 3}）
        #    - 查某个数在不在平均只需 O(1)
        #    - 注意：不能用 nums.sort()（O(n log n) 会违反本题 O(n) 限制）
        #    - 补充：set 是无序的，不能用下标 num_set[i] 访问
        num_set = set(nums)

        # best 初始化为 0（不是 1）：这样空数组 nums = [] 时循环不执行，自动返回 0
        # （顺便省去 if not nums: return 0；Python 中空容器/0/None 均判为 False）
        # 注意：Python 不能写 best = 0, cur = 0（合法写法：分两行 / best, cur = 0, 0 / best = cur = 0）
        best = 0

        # 2. 必须遍历去重后的 num_set（而非原数组 nums），防止大量重复龙头拖慢成 O(n^2)
        for x in num_set:
            # 只从每段连续序列的「龙头（起点）」开始往后数：
            # 如果 x - 1 在集合里，说明 x 只是小弟，直接跳过！
            # 正因为这一步跳过，每个数字最多只被外层 for 和内层 while 各访问 1 次 -> 总复杂度严格 O(n)
            if x - 1 not in num_set:
                cur = x  # cur 代表当前正在往后查的「数字」
                while cur + 1 in num_set:
                    cur += 1  # 必须让数字往前走一步，否则死循环！

                # 必须在 while 结束之后（缩进与 while 对齐、在 if 内部）更新最大长度
                # 长度 = 末尾数字 cur - 起点数字 x + 1（别错写成 max(best, cur)！）
                best = max(best, cur - x + 1)

        return best
