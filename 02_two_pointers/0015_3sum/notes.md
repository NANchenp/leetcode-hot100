# 15. 三数之和（3Sum）

| 项目 | 内容 |
| :--- | :--- |
| **题目链接** | https://leetcode.cn/problems/3sum/ |
| **所属专题** | 02. 双指针（Two Pointers）— 大厂面试高频王牌题 |
| **完成日期** | 2026-12-15 |
| **掌握度** | 🟡 提示做出（双语言 316/316 通关！下次复习：2026-12-18） |
| **实测耗时** | Python **621 ms** (52%) / C++ **59 ms** (内存 **88%**) |

---

## 一、核心思路速览

### 1. 解法对比

| 解法 | 核心思路 | 时间复杂度 | 空间复杂度 | 说明 |
| :--- | :--- | :---: | :---: | :--- |
| **暴力 / 哈希表** | 枚举两数查第三数 | $O(n^3)$ / $O(n^2)$ | $O(n)$ | **三元组去重极度麻烦、容易重复** |
| **排序 + 固定一数 + 相向双指针（最优）** | 先排序让相同数紧挨在一起；外层固定 `nums[i]`，内层 `[i+1, n-1]` 左右夹逼 | **$O(n^2)$** | **$O(1)$**（不计排序栈） | **去重极简 + 支持正数剪枝** |

### 2. 三大核心机制（缺一不可）

1. **剪枝**：排序后若 **`nums[i] > 0`**，后面全是正数绝不可能凑出 `0`，直接 **`break`**！
   - 注意是严格 `> 0`（**不会误杀 `[0, 0, 0]`**）；
   - 必须用 **`break`**（不能用 `return []`，否则前面已经存进 `res` 的答案全被清空！）。
2. **外层去重**：`if i > 0 and nums[i] == nums[i - 1]: continue`
   - `continue` = 跳过本轮剩余代码，直接执行 `i++` 进入下一轮（而 `break` 是直接结束整个循环）。
3. **内层去重（找到 `total == 0` 时）**：
   - 找到一组后**不能 `break`**（同一个 `nums[i]` 可能对应多组答案，如 `[-1, -1, 2]` 和 `[-1, 0, 1]`）；
   - **黄金口诀：「指针往哪边走，就提前往哪边看」**：
     - `left` 往右走（`++`）→ `while left < right and nums[left + 1] == nums[left]: left += 1`
     - `right` 往左走（`--`）→ `while left < right and nums[right - 1] == nums[right]: right -= 1`
   - 最后**必须再各迈一步 `left += 1`、`right -= 1`** 跨过重复值，否则原地死循环！

---

## 二、双语言知识点速查

### 1. Python3 速查

| 知识点 | 规则与写法 | 避坑提醒 |
| :--- | :--- | :--- |
| **三大空容器区分** | `[]` 列表（`.append()`） / `{}` 字典（`d[k] = v`） / `set()` 集合（`.add()`） | 字典没有 `.append()`！回顾 49 题：`groups[key].append(s)` 调 `.append()` 的是**作为 Value 的列表 `groups[key]`**，不是字典 `groups`！ |
| **`.append()` 参数** | `res.append([a, b, c])` | `.append()` 每次**只能传 1 个参数**，三元组须打包成 `[...]`；绝不能写 `res[].append(...)` |
| **列表不能做减法** | `n = len(nums)` → `range(n - 2)` | 写 `nums - 1` 会报 `TypeError: unsupported operand type(s) for -: 'list' and 'int'` |
| **直接返回二维列表** | `return res` | `res` 本身就是 `list[list[int]]`，无需强转，不要写 `return list[res[]]` |
| **编辑器多行缩进** | 选中多行按 **`Tab`** 右移，**`Shift + Tab`** 左移 | LeetCode 网页 / VS Code 通用 |

### 2. C++ 速查

| 知识点 | 规则与写法 | 避坑提醒 |
| :--- | :--- | :--- |
| **排序写法** | `sort(nums.begin(), nums.end());` | 独立函数、原地无返回值（不是 Python 的 `sorted`，不是 `nums.sorted{...}`，前面不写 `nums =`） |
| **空 `vector` 与追加** | 返回空数组 **`return {};`**<br>追加三元组 **`res.push_back({a, b, c});`** | 用**花括号 `{}`**，不要写成 Python 的方括号 `[]` |
| **逻辑与** | `i > 0 && nums[i - 1] == nums[i]` | C++ 用 **`&&`**（Python 用 `and`） |

---

## 三、踩坑排错速查表

| 报错 / 问题 | 原因 | 解决方法 |
| :--- | :--- | :--- |
| `TypeError: unsupported operand type(s) for -: 'list' and 'int'` | 拿列表直接减 1（`enumerate(nums - 1)`） | 长度 `len(nums)` 才是整数：`range(len(nums) - 2)` |
| `AttributeError: 'dict' object has no attribute 'append'` | 把结果容器初始化成了空字典 `groups = {}` | 改为列表 **`res = []`** |
| 输出空列表 `[]` 或漏解 `[-1, 0, 1]` | ① 漏写内层 `while left < right:`；② `right` 初值算小；③ `total` 算在了 `while` 外面没更新 | 补上内层 `while left < right:`，把 `total = ...` 放在 `while` 内部第 1 行 |
| `IndexError: list index out of range` | 去重 `while` 漏加 `left < right` 保护 | 所有内层去重 `while` 必须加 **`left < right and ...`** |
| C++ 漏掉 `[-1, 0, 1]` | 把内层去重方向写反成 `nums[left - 1]` / `nums[right + 1]`（多跳过了 `0`，且 `right + 1` 越界） | 牢记**「指针往哪边走，就提前往哪边看」**：`left + 1` 和 `right - 1` |
| C++ `nums{} = nums.sorted{...}` / `return []` | 串味 Python 语法 | 改用 `sort(nums.begin(), nums.end());` 和 `return {};` |

---

## 四、一句话模板总结

> **看到「无序数组找和为目标值的不重复三元组（或四元组）」→ 先 `sort`，外层固定 `i`（正数 `break` + 相邻 `continue` 去重），内层相向双指针 `left / right` 夹逼，命中时按「往哪走看哪边」跳过重复再双向收缩。**
