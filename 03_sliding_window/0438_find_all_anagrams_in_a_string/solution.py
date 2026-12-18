from typing import List


class Solution:
    def findAnagrams(self, s: str, p: str) -> List[int]:
        # 核心思想：「定长滑动窗口 + 26 字母频次数组（记分牌）」（时间 O(n)，空间 O(1)）
        # 为什么不每滑一格就对子串排序 sorted(s[left:left + m])？
        #   每格重排复杂度 O(n * m log m)，实测耗时 6371 ms（仅击败 9%）；
        #   换成 26 字母计数数组，每滑一格只做 2 次 O(1) 加减，实测 23 ms（击败 94%，提速 277 倍！）
        n, m = len(s), len(p)
        if n < m:
            return []

        # 26 格记分牌：下标 0~25 分别记录 'a'~'z' 出现次数
        # 映射规则：ord(ch) - ord('a')（ord() 返回字符 ASCII 码，'a'=97, 'b'=98, ..., 'z'=122）
        p_cnt = [0] * 26
        w_cnt = [0] * 26
        for ch in p:
            p_cnt[ord(ch) - ord('a')] += 1

        res = []
        for right, ch in enumerate(s):
            # ① 右边新字符进窗：对应字母计数 +1
            w_cnt[ord(ch) - ord('a')] += 1

            # ② 窗口宽度超过 m（即 right >= m）时，踢出左边滑出窗口的字符：计数 -1
            # 踩坑警示：减掉的一定是左边界滑出的 out_ch = s[right - m]，绝不能手滑写成 ch！
            if right >= m:
                out_ch = s[right - m]
                w_cnt[ord(out_ch) - ord('a')] -= 1

            # ③ 只要 26 个字母出现次数完全一致（不管顺序如何），就是字母异位词！
            #    注：窗口未满 m 个字母时 sum(w_cnt) < m = sum(p_cnt)，天然不可能相等，无需额外判 right >= m - 1
            if w_cnt == p_cnt:
                # 窗口区间 [left, right] 长度为 m -> 左端点下标 left = right - m + 1
                res.append(right - m + 1)

        return res
