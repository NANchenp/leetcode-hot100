class Solution:
    def lengthOfLongestSubstring(self, s: str) -> int:
        # 写法 1（一步跳转最优版，时间 O(n)，空间 O(min(n, 字符集))）：
        # seen 记录 {字符: 该字符上次出现的下标}
        # 注意：Key 必须是字符、Value 必须是整数下标（绝不能存反成 seen[下标] = 字符，
        #       因为 Python 的「x in seen」只查 Key，不查 Value！）
        seen = {}
        left = 0  # right 由下方 enumerate(s) 自动赋值，无需单独初始化
        best = 0  # 必须一路记录历史最大值（不能只返回结尾时的 right - left，否则错过中间峰值）

        # 易错提醒：遍历区间必须写 range(...) 或 enumerate(s)，千万别漏写 range 写成 for i in (1, n)
        for right, ch in enumerate(s):
            # 为什么必须加「and seen[ch] >= left」？（拿 "abba" 验算！）
            # 因为 seen 里从不删除旧记录；读到最后一个 'a' 时，seen['a'] = 0 < left(2)，
            # 说明旧 'a' 早就被甩出当前窗口了！若不加 >= left，left 会倒退回 1 把旧 'b' 放回来！
            # （等价写法：if ch in seen: left = max(left, seen[ch] + 1)）
            if ch in seen and seen[ch] >= left:
                left = seen[ch] + 1  # 一步跳到旧字符的右边，直接把它和它左边全踢出窗口

            seen[ch] = right  # 记录/更新当前字符最新出现的下标
            best = max(best, right - left + 1)

        return best


# ----------------------------------------------------------------------
# 写法 2：通用「set + while」变长滑动窗口模板（套路可通杀后续绝大多数滑窗题）
# 为什么建空集合必须写 set() 而不能写 {}？因为 {} 已被空字典 dict 占用！
# 为什么用 set 而不用 list？因为 set 查/加/删平均 O(1)，list 是 O(n) 会退化为 O(n^2)！
#
# class SolutionSet:
#     def lengthOfLongestSubstring(self, s: str) -> int:
#         window = set()  # 实时保存当前窗口 [left, right] 内的所有不重复字符
#         left = 0
#         best = 0
#         for right, ch in enumerate(s):
#             while ch in window:          # ① 只要新字符撞车，就持续收缩左边界
#                 window.remove(s[left])
#                 left += 1
#             window.add(ch)               # ② 安全吃进新字符
#             best = max(best, right - left + 1)  # ③ 更新历史最大长度
#         return best
