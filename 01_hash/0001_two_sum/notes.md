# 1. 两数之和（Two Sum）

- **链接**：https://leetcode.cn/problems/two-sum/
- **专题**：01. 哈希（Hash）
- **日期**：2026-12-10
- **掌握度**：🟡（三语言暴力解独立 AC；哈希表 $O(n)$ 与 C 语言 `uthash` 在引导下通关，3 天后复盘）

---

## 1. 题意与核心思路

### 暴力解
- **思路**：双层循环枚举所有下标对 `(i, j)`（`j` 从 `i + 1` 开始，避免同一元素重复使用），判断 `nums[j] == target - nums[i]`（用减法代替加法可防整数溢出）。
- **复杂度**：时间 $O(n^2)$，空间 $O(1)$。
- **实测耗时**：Python 1599 ms / C++ 96 ms / C 111 ms。

### 最优解（哈希表一次遍历）
- **核心思路**：维护一张哈希表 `seen` 记录已遍历过的 **`{数值: 下标}`**。遍历到 `nums[i]` 时，计算另一半 `need = target - nums[i]`：
  1. **先查**：`need` 是否已在 `seen` 中？若在，直接返回 `[seen[need], i]`；
  2. **再存**：若不在，将当前 `nums[i] -> i` 写入 `seen`。
- **为什么能优化到 $O(1)$ 查找？**
  - 哈希表底层是一个**桶数组 + 哈希函数**，查询时不是挨个遍历，而是直接通过 `hash(key)` 一步算出桶下标跳过去定位（类似数组按索引寻址）。
  - 即使遇到哈希冲突，底层通过链表/探测法处理并自动扩容，平均查找/插入时间复杂度仍为 **$O(1)$**。
- **为什么必须「先查，再存」？**
  - 防止当前元素自己配对自己（如 `nums = [3, 2, 4], target = 6` 时先存 `3` 再查 `6 - 3 = 3` 会错返回 `[0, 0]`）；
  - 同时能正确处理重复元素配对（如 `nums = [3, 3], target = 6` 时第二个 `3` 能查到第一个 `3`，返回 `[0, 1]`）。
- **复杂度**：时间 $O(n)$，空间 $O(n)$（典型的**空间换时间**）。
- **实测耗时**：Python **0 ms（击败 100%）** / C++ **2 ms（击败 74%）**。

---

## 2. LeetCode 模式与三语言关键语法规则

### 通用：LeetCode 核心代码模式 vs 学校 OJ（ACM 模式）
- **学校 OJ**：手写 `main()`，用 `scanf`/`cin`/`input()` 读输入，`printf`/`cout`/`print()` 打输出。
- **LeetCode**：后台已写好 `main()` 与 IO，只需在默认函数模板内写逻辑——**输入通过函数参数传入，输出直接 `return` 返回**。

---

### Python3 关键规则
1. **语言选择**：LeetCode 必须选 **`Python3`**（选 `Python` 是古老的 Python 2，不支持类型注解 `nums: List[int] -> List[int]`，会报 `SyntaxError`）。
2. **类与缩进**：
   - `class Solution:` 为 LeetCode 固定壳子；类内方法第一个参数必须是 `self`（类似 C++ 的 `this`，不能删）。
   - 用 **冒号 `:` + 4 空格缩进** 代替 C/C++ 的 `{ }`，行尾**不写分号 `;`**。
3. **动态类型与空值**：
   - 不需要也不能写 `int i, j` 声明类型，变量直接赋值即可。
   - Python **没有 `NULL`**（空值是 `None`），返回列表的函数兜底写 `return []`。
4. **字典与遍历**：
   - 创建空哈希表：`seen = {}`；存入：`seen[num] = i`；查询：`if need in seen:`；取值：`seen[need]`。
   - `for i, num in enumerate(nums):` 等价于 `for i in range(len(nums)): num = nums[i]`，同时需要下标和值时更 Pythonic。

---

### C++ 关键规则
1. **类与引用传递**：
   - `class Solution { public: ... };` 成员默认 `private`，必须写 `public:` 才能被外部调用；**右大括号 `}` 末尾必须加分号 `;`**。
   - `vector<int>& nums` 中的 `&` 是**引用（Reference）**而非取地址，直接给原数组起别名，避免整数组深拷贝。
2. **防止 `size_t` 无符号下溢**：
   - `nums.size()` 返回无符号整数 `size_t`。当数组为空时，`nums.size() - 1` 会下溢绕回 $2^{64}-1$ 导致越界。
   - 习惯提前转成有符号整数：**`int n = nums.size();`**。
3. **返回与列表初始化**：
   - C++11 支持直接 `return {i, j};` 构造 `vector<int>`；函数末尾兜底写 `return {};`。
4. **`unordered_map` 常用操作**：
   - 定义：`unordered_map<int, int> seen;`（哈希表平均 $O(1)$；区别于红黑树 `map` 的 $O(\log n)$）。
   - 查找：`auto it = seen.find(need);`（`auto` 自动推导迭代器类型）；`if (it != seen.end())` 判断是否找到（`end()` 为尾后哨兵）。
   - 访问成员：`it->first` 是 Key，`it->second` 是 Value（下标）。
   - 存入：`seen[nums[i]] = i;`。**口诀：存/改用 `[]`，只查用 `find()`**（避免 `[]` 查不到时偷偷插入 `{key: 0}`）。
5. **`reserve` 与 `resize` 的区别**：
   - `seen.reserve(n)`：**只预留底层容量/桶空间，不插入真元素**（调用后 `.size()` 仍为 0），可减少中途扩容（Rehash）；但在常早退的题目里按最大长度预留可能略增内存占用。
   - `resize(n)`（`vector` 有，`unordered_map` 无）：真正填充 `n` 个默认元素，`.size()` 变为 `n`。

---

### C 语言底层内存与 `uthash` 关键规则
1. **C/C++ 运行时内存四区**：
   - **栈区（Stack）**：局部变量、函数参数，函数 `return` 自动销毁。
   - **堆区（Heap）**：`malloc`/`calloc` 动态申请，需手动 `free` 释放。
   - **全局/静态区（Data/BSS）**：全局变量、`static` 变量，程序启动分配、退出释放。
   - **代码区（Text）**：编译后的只读机器指令。
2. **LeetCode 返回数组黄金模板**：
   - **不能返回局部数组 `int res[2]`**（栈内存销毁变悬空指针）；**也不能返回全局/`static` 数组**（LeetCode 后台会调用 `free(res)`，释放非堆内存会触发 `Invalid free` 崩溃）。
   - 正确写法：`malloc` 申请堆内存 + 给 `*returnSize` 赋值告知长度 + `return res;`；且 `malloc` 放在找到答案的 `if` 分支内，避免无解时泄漏。
   - 兜底写法：函数末尾加 `*returnSize = 0; return NULL;`，避免触发 `-Werror=return-type` 编译错误（`control reaches end of non-void function`）。
3. **`uthash.h` 哈希表模板（类比链表）**：
   - **节点结构体**：
     ```c
     typedef struct {
         int key;
         int val;
         UT_hash_handle hh;  // 固定字段名 hh，供 uthash 底层管理
     } HashEntry;
     ```
   - **空表初始化**：`HashEntry* seen = NULL;`（**必须初始化为 `NULL`**，否则野指针崩溃）。
   - **查找宏 `HASH_FIND_INT(seen, &need, item)`**：
     - 第 2 个参数必须传地址 `&need`：因为 C 没有模板，`uthash` 底层通用宏按 **「起始地址 + `sizeof(int)` 字节数」** 读取原始字节来计算哈希值与比对（**不是**对内存地址本身求哈希）。
     - 找到则 `item != NULL`（下标为 `item->val`），否则 `item == NULL`。
   - **插入宏 `HASH_ADD_INT(seen, key, node)`**：
     - 第 2 个参数 `key` 是结构体里的**成员变量名**（宏替换成字段位置），不是普通变量也不是字符串；若结构体字段改名为 `num`，此处也要改成 `num`。
     - 新节点必须在堆上 `malloc`（避免循环栈变量被覆盖）；且 `uthash` 不允许重复插入相同 key，插入前先用 `HASH_FIND_INT` 判重。
   - **安全释放 `HASH_ITER(hh, head, cur, tmp)`**：
     - 类比释放链表时用 `tmp` 提前保存 `cur->next` 防断链：循环内先 `HASH_DEL(head, cur);` 从表摘除，再 `free(cur);` 归还堆内存。

---

## 3. 踩坑记录与易错边界
- **C 编译报错**：`control reaches end of non-void function [-Werror=return-type]` → 非 `void` 函数所有分支（含循环外末尾）必须有 `return` 兜底。
- **Python 报错 1**：选成 `Python`（Python 2）导致类型注解报 `SyntaxError` → 必须切到 `Python3`。
- **Python 报错 2**：习惯性写了 `int i, j` 和 `return NULL` → Python 无需声明类型，空列表兜底写 `return []`。
- **C 内存泄漏细节**：暴力版最初把 `malloc` 写在循环前，无解走 `return NULL` 时未释放；优化后改为找到答案时再 `malloc`，并在 `return` 前用 `freeHash` 清理哈希表。

---

## 4. 一句话模板总结
- **遇到「找两个数满足某种和/差关系」→ 用哈希表存 `{已见过的数值: 下标}`，一次遍历「先查 `target - x`，再存 `x`」，把 $O(n^2)$ 降维成 $O(n)$。**
