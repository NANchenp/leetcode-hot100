from typing import List


# 注意：LeetCode 后台写死了调用 groupAnagrams，函数名不能修改！
# 参数 strs: List[str] 表示字符串列表；返回值 -> List[List[str]] 表示二维字符串列表
class Solution:
    def groupAnagrams(self, strs: List[str]) -> List[List[str]]:
        # 创建空分组字典（注意必须写等号 =）：
        # - Key（标签）：每个单词按字母排序后的字符串（如 "eat"/"tea"/"ate" -> "aet"）
        #   注：Python 中 dict/list 是可变对象不可直接当 Key，字符串或 tuple 才可哈希
        # - Value（箱子）：装着所有属于该标签的原字符串列表（如 ["eat", "tea", "ate"]）
        groups = {}

        # Python 遍历列表的 3 种标准写法：
        #   1. 只要元素值：for s in strs:
        #   2. 只要下标：  for i in range(len(strs)):
        #   3. 都要：      for i, s in enumerate(strs):  （不可写 for i, s in len(strs)）
        for s in strs:
            # 排序是对「单个单词里的字母」排，不是对 groups 的 key 排：
            # sorted("eat") -> ['a', 'e', 't']，"".join(...) -> "aet"
            key = "".join(sorted(s))

            # 数据通过「建箱子 + append 塞单词」进入 groups：
            if key not in groups:
                groups[key] = []   # 第一次见到该标签，先新建一个空列表（空箱子）
            groups[key].append(s)  # 把原单词 s 追加进该标签对应的列表

        # groups.values() 取出所有箱子（丢掉外层的标签 key），再用 list(...) 打包成二维列表返回
        return list(groups.values())
