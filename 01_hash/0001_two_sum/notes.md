# 1. 两数之和（Two Sum）

| 项目 | 内容 |
| :--- | :--- |
| **题目链接** | https://leetcode.cn/problems/two-sum/ |
| **所属专题** | 01. 哈希（Hash） |
| **完成日期** | 2026-12-10 |
| **掌握度** | 🟡 提示做出（下次复习：2026-12-13） |
| **实测耗时** | Python **0 ms** (100%) / C++ **2 ms** (74%) / C `uthash` 零泄漏 |

---

## 一、核心思路速览

### 1. 解法对比

| 解法 | 核心思路 | 时间复杂度 | 空间复杂度 | 实测耗时 |
| :--- | :--- | :---: | :---: | :--- |
| **暴力枚举** | 双层循环枚举 `(i, j)`（`j = i + 1` 起），判断 `nums[j] == target - nums[i]` | $O(n^2)$ | $O(1)$ | Py 1599ms / C++ 96ms / C 111ms |
| **哈希表（最优）** | 维护 `{数值: 下标}`，一次遍历：**先查 `target - x`，再存 `x`** | **$O(n)$** | $O(n)$ | **Py 0ms / C++ 2ms** |

### 2. 两个必懂原理

- **为什么哈希表查询是 $O(1)$？**
  - 底层是 **「桶数组 + 哈希函数」**，查询时不挨个遍历，而是通过 `hash(key)` 一步算出桶下标直接跳转定位（遇冲突由链表/探测法解决，自动扩容保持平均 $O(1)$）。
- **为什么必须「先查，再存」？**
  - 避免当前元素自己配对自己（如 `nums = [3, 2, 4], target = 6` 时先存 `3` 再查 `3` 会错返 `[0, 0]`）；
  - 同时完美支持重复值配对（如 `nums = [3, 3], target = 6` 时第二个 `3` 查到第一个 `3`，返回 `[0, 1]`）。

---

## 二、三语言知识点速查

### 通用前提：LeetCode 核心代码模式 vs 学校 OJ

| 模式 | 输入方式 | 输出方式 | 是否写 `main()` |
| :--- | :--- | :--- | :---: |
| **学校 OJ（ACM）** | `scanf` / `cin` / `input()` | `printf` / `cout` / `print()` | 需要 |
| **LeetCode** | 直接作为**函数参数**传入 | 直接 **`return`** 返回 | **不需要** |

---

### 1. Python3 速查

| 知识点 | 规则与写法 | 避坑提醒 |
| :--- | :--- | :--- |
| **语言版本** | 网页左上角必须选 **`Python3`** | 选 `Python` 是 Python 2，写类型注解会报 `SyntaxError` |
| **类与缩进** | `class Solution:` + 方法首参必须是 `self` | 用 `:` + 4 空格缩进代替 `{ }`，行尾**不写 `;`** |
| **动态类型** | 变量直接赋值（如 `seen = {}`） | 不能写 `int i, j`；无 `NULL`（空值为 `None`，列表兜底 `return []`） |
| **哈希表操作** | 建表 `seen = {}` / 查 `need in seen` / 存 `seen[num] = i` | Key 存数值，Value 存下标 |
| **遍历写法** | `for i, num in enumerate(nums):` | 等价于 `for i in range(len(nums)): num = nums[i]` |

---

### 2. C++ 速查

| 知识点 | 规则与写法 | 避坑提醒 |
| :--- | :--- | :--- |
| **类定义** | `class Solution { public: ... };` | 成员默认 `private`，须加 `public:`；**结尾 `}` 后必须加分号 `;`** |
| **引用传参** | `vector<int>& nums` | `&` 是引用（别名），避免整数组深拷贝 |
| **防无符号下溢** | 先写 **`int n = nums.size();`** | `size()` 返回无符号 `size_t`，空数组 `0 - 1` 会下溢绕回极大正数导致越界 |
| **列表初始化** | 返回 `return {it->second, i};`，兜底 `return {};` | 函数非 `void` 时末尾必须有兜底返回 |
| **`unordered_map`** | 查：`auto it = seen.find(need); if (it != seen.end())`<br>存：`seen[nums[i]] = i;` | `it->first` 是 Key，`it->second` 是 Value；<br>**口诀：存/改用 `[]`，只查用 `find()`**（防 `[]` 偷偷插默认值 `0`） |
| **`reserve` vs `resize`** | `seen.reserve(n)` 只预留桶容量（`size` 仍为 0） | 减少扩容 rehash，但早退题按最大长度预留会略增内存；`resize` 仅 `vector` 有，会填满默认值 |

---

### 3. C 语言底层内存与 `uthash` 速查

#### (1) C/C++ 运行时内存四区

| 内存区 | 存放内容 | 生命周期与管理 |
| :--- | :--- | :--- |
| **栈区（Stack）** | 局部变量、函数参数 | 进入函数分配，`return` 自动销毁 |
| **堆区（Heap）** | `malloc` / `calloc` / `realloc` 动态内存 | 程序员手动管理（`malloc` 配 `free`） |
| **全局/静态区** | 全局变量、`static` 变量 | 程序启动分配，程序退出释放 |
| **代码区（Text）** | 编译后的只读机器指令 | 程序运行期间常驻 |

#### (2) LeetCode C 返回数组黄金模板

```c
// 找到答案时才在堆上申请（防无解时内存泄漏）
int* res = (int*)malloc(sizeof(int) * 2);
res[0] = item->val;
res[1] = i;
*returnSize = 2;   // C 指针不自带长度，通过解引用告知判题机
return res;

// 函数末尾兜底（防 -Werror=return-type 编译报错）
*returnSize = 0;
return NULL;
```

> **为什么不能返回局部 `int res[2]` 或全局/`static` 数组？**
> - 局部数组在**栈区**，`return` 即销毁变野指针；
> - LeetCode 后台一定会对返回指针调用 `free(res)`，返回**全局/静态区**地址会触发 `Invalid free` 崩溃！

#### (3) `uthash.h` 整数哈希表模板（类比链表）

```c
typedef struct {
    int key;            // 数值 nums[i]
    int val;            // 下标 i
    UT_hash_handle hh;  // 固定字段名 hh（相当于隐形 next 指针）
} HashEntry;
```

| 操作 | 固定写法 | 核心原理与避坑 |
| :--- | :--- | :--- |
| **建空表** | `HashEntry* seen = NULL;` | **必须初始化为 `NULL`**，否则野指针段错误 |
| **查 Key** | `HASH_FIND_INT(seen, &need, item);` | 第 2 参必须传地址 `&need`：底层通用宏按「起始地址 + `sizeof(int)` 字节」读值算哈希（非哈希地址本身） |
| **插节点** | `HASH_ADD_INT(seen, key, node);` | 第 2 参 `key` 是**结构体成员字段名**（宏替换）；节点须 `malloc` 在堆区；**插前须先判重**，不可重复 `ADD` 同 key |
| **清内存** | `HASH_ITER(hh, head, cur, tmp)` 内：<br>`HASH_DEL(head, cur); free(cur);` | 类比释放链表，用 `tmp` 提前记住下一节点防断链 |

---

## 三、踩坑排错速查表

| 报错 / 问题 | 原因 | 解决方法 |
| :--- | :--- | :--- |
| `control reaches end of non-void function` | LeetCode 开启 `-Werror=return-type`，非 `void` 函数末尾缺少兜底 `return` | C 末尾加 `*returnSize = 0; return NULL;`<br>C++ 末尾加 `return {};` |
| Python `SyntaxError` 指向 `nums: List[int]` | 选成了 `Python`（即 Python 2） | 切换为 **`Python3`** |
| Python `SyntaxError` / `NameError` | 写了 C 风格的 `int i, j` 或 `return NULL` | 删去类型声明，空列表兜底写 `return []` |
| C 潜在内存泄漏 | 循环前就 `malloc` 了 `res`，且返回前未释放哈希表 | 找到答案再 `malloc`，返回前调用 `freeHash(seen)` |

---

## 四、一句话模板总结

> **看到「找两个数满足某种和 / 差关系」→ 用哈希表存 `{已见过的数值: 下标}`，一次遍历「先查 `target - x`，再存 `x`」，把 $O(n^2)$ 降维成 $O(n)$。**
