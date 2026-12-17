# 3. 无重复字符的最长子串（Longest Substring Without Repeating Characters）

| 项目 | 内容 |
| :--- | :--- |
| **题目链接** | https://leetcode.cn/problems/longest-substring-without-repeating-characters/ |
| **所属专题** | 03. 滑动窗口（Sliding Window）— 专题首题 |
| **完成日期** | 2026-12-17 |
| **掌握度** | 🟡 提示做出（双语言 1036/1036 通关，Python 击败 91%！下次复习：2026-12-20） |
| **实测耗时** | Python **182 ms** (91% / 内存 82%) / C++ **46 ms** (76% / 内存 67%) |

---

## 一、核心思路速览

### 1. 滑动窗口专题本质
滑动窗口 = **同向双指针 `[left, right]`** + **记录窗口状态的哈希表 / 哈希集合 / 频次数组**。
`right` 和 `left` 都**只向右走、绝不回头**，每个字符最多进窗 1 次、出窗 1 次 → 严格 **$O(n)$**！

### 2. 本题两种 $O(n)$ 写法对比

| 写法 | 数据结构 | 左边界收缩方式 | 特点 |
| :--- | :--- | :--- | :--- |
| **写法 A：通用滑窗模板** | `set` / `unordered_set` | 遇重复就 `while ch in window:` **一格一格**踢出 `s[left]` 并 `left += 1` | 最直观通用，**可通杀后续变长滑窗题** |
| **写法 B：一步跳转版（本题采用）** | `dict` / `unordered_map`（或 C++ `vector<int>(128, -1)`） | 记 `{字符: 上次出现下标}`，遇窗口内重复直接 **`left = seen[ch] + 1`** 一步跳过 | 不需循环删元素，常数更小更快 |

### 3. 为什么「一步跳转版」必须加 `and seen[ch] >= left`？（拿 `"abba"` 秒懂！）

| 步数 | `right, ch` | 当前窗口 | `seen[ch]` vs `left` | 动作与原因 |
| :---: | :---: | :---: | :--- | :--- |
| **1** | `0, 'a'` | `[0, 0]` (`"a"`) | 不在 `seen` | 记 `seen['a'] = 0` |
| **2** | `1, 'b'` | `[0, 1]` (`"ab"`) | 不在 `seen` | 记 `seen['b'] = 1` |
| **3** | `2, 'b'` | 旧 `[0, 1]` → 新 `[2, 2]` | `seen['b']=1 >= left(0)` ✅ | 旧 `'b'` 在窗口内 → `left` 跳到 `1 + 1 = 2`，更新 `seen['b'] = 2` |
| **4** | **`3, 'a'`** | **`[2, 3]` (`"ba"`)** | **`seen['a']=0 < left(2)`** ❌ | 下标 `0` 的旧 `'a'` **早已在窗口外**！若不判 `>= left`，`left` 会倒退回 `1` 把旧 `'b'` 放回窗口！ |

> **核心原则**：`left` 永远只往右走，**绝不走回头路**（等价写法：`if ch in seen: left = max(left, seen[ch] + 1)`）。

---

## 二、双语言知识点速查

### 1. Python3 `set` 与 `dict` 速查

| 操作 | 列表 `list` | 字典 `dict` | 集合 `set` |
| :--- | :--- | :--- | :--- |
| **建空容器** | `a = []` | `d = {}` | **`w = set()`**（`{}` 已被空字典占用！） |
| **加 / 存** | `a.append(x)` | `d[k] = v` | **`w.add(x)`** |
| **删元素** | `a.remove(x)` | `del d[k]` | `w.remove(x)` / `w.discard(x)`（后者不存在不报错） |
| **查存在** | `x in a`（**$O(n)$ 慢！**） | `k in d`（**只查 Key**，$O(1)$） | `x in w`（$O(1)$，无序不可用 `w[0]`） |

> **为什么滑窗要用 `set()` 而不是 `list`？** 因为 `list` 的 `in` 和 `remove` 都是 $O(n)$，会退化成 $O(n^2)$；`set` 底层是哈希表，全部平均 **$O(1)$**！

---

### 2. C++ 哈希容器速查对照表

| 操作 | `unordered_map<char, int>`（字典） | `unordered_set<char>`（集合） |
| :--- | :--- | :--- |
| **建空容器** | `unordered_map<char, int> seen;` | `unordered_set<char> window;` |
| **查存在** | `auto it = seen.find(ch); if (it != seen.end())` | `window.count(ch)` 或 `window.find(ch) != end()` |
| **存 / 加** | `seen[ch] = right;` | `window.insert(ch);` |
| **删元素** | `seen.erase(ch);` | `window.erase(ch);` |

- **ASCII 极速小技巧**：处理全 ASCII 字符（`0 ~ 127`）时，可用 **`vector<int> last(128, -1);`** 代替 `unordered_map`，`char` 直接作下标，零哈希开销冲 0 ms！

---

## 三、踩坑排错速查表

| 报错 / 问题 | 原因 | 解决方法 |
| :--- | :--- | :--- |
| `"bbbbb"` 错输出 `3`（预期 `1`） | ① `seen[left] = s[0]` 把 Key/Value 存反了（`in` 只查 Key）；② `for i in (1, length)` 漏写 `range` 变成遍历 2 元元组 | Key 存字符、Value 存下标；遍历区间写 `range(...)` 或 `enumerate(s)` |
| 并列两个 `if` 窗口越拉越长 | 没写 `else`，进完第一个 `if` 又进第二个 `if` 导致 `right` 多加 1；且只 `left += 1` 挪 1 格踢不掉中间的重复字符 | 改用标准滑窗模板（`while` 缩左边界，或 `dict` 一步跳到 `seen[ch] + 1`） |
| 漏掉中间最长子串 / 空串 `""` 越界 | 开头直接访问 `s[0]`，结尾只返回 `right - left` 未记录峰值 | 初始 `best = 0`，每轮 `best = max(best, right - left + 1)` |
| C++ `cannot convert 'iterator' to 'int'` | 写成了 `(int)seen.find(s[i]) + 1`，`find()` 返回迭代器（像指针）不是整数 | 用 **`auto it = seen.find(ch);`**，取值写 **`it->second + 1`** |
| C++ 代码冗余 & 笔误 | 先 `seen.count` 又 `seen.find` 查了两遍；`left = it->second += 1;` 多写了 `=`；`i` 和 `right` 重复 | 删外层 `count` 只查 1 次；改为 `it->second + 1`；直接用 `for (int right = 0; right < n; right++)` |

---

## 四、一句话模板总结

> **看到「求最长 / 最短满足某条件的连续子串（或子数组）」→ 同向滑动窗口 `[left, right]`：右指针负责吃进新元素，一旦窗口不合法就收缩左指针恢复合法，每步更新答案，每个元素进出各一次稳稳 $O(n)$。**
