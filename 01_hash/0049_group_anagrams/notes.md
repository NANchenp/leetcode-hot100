# 49. 字母异位词分组（Group Anagrams）

| 项目 | 内容 |
| :--- | :--- |
| **题目链接** | https://leetcode.cn/problems/group-anagrams/ |
| **所属专题** | 01. 哈希（Hash） |
| **完成日期** | 2026-12-11 |
| **掌握度** | 🟢 独立掌握（2026-12-15 复盘通关） |
| **实测耗时** | Python **14 ms** (62% / 内存 92%) / C++ **12 ms** (87% / 内存 94%) / C **18 ms** (74%) |

---

## 一、核心思路速览

### 1. 「快递分拣箱」分组模型

- **核心目标**：把字母组成完全相同的单词（如 `"eat"`、`"tea"`、`"ate"`）塞进同一个桶。
- **执行流程**：每拿一个单词 `s` → 算出它的**统一标签（Key）** → 没这个箱子就新建 → 把原单词 `s` 塞进对应箱子 → 最后把所有箱子打包成二维数组返回。

```text
输入：["eat", "tea", "tan", "ate", "nat", "bat"]

分拣后的哈希表 groups：
  "aet" ──▶ ["eat", "tea", "ate"]
  "ant" ──▶ ["tan", "nat"]
  "abt" ──▶ ["bat"]

输出（撕掉外层标签，只取所有箱子）：[["eat", "tea", "ate"], ["tan", "nat"], ["bat"]]
```

### 2. 两种 Key 设计方案对比

| 方案 | Key 构造方式 | 时间复杂度 | 空间复杂度 | 适用场景 |
| :--- | :--- | :---: | :---: | :--- |
| **方案 A：排序字符串（推荐）** | 把**单个单词的字母**按 `a~z` 排序（如 `"eat"` → `"aet"`） | $O(n \cdot k \log k)$ | $O(n \cdot k)$ | **三语言最通用、最简洁** |
| **方案 B：26 字母计数** | 统计 `a~z` 出现次数，Python 转 `tuple` 当 Key | $O(n \cdot (k + 26))$ | $O(n \cdot k)$ | 单词长度 $k$ 特别大时更快 |

> **注意**：排序是对**每个单词内部的字母**排，**不是**对 `groups` 的 Key 排（题目允许各组按任意顺序返回）；Python 中 `dict`/`list` 是可变对象不可当 Key（`unhashable type`），必须用不可变的 `str` 或 `tuple`。

---

## 二、三语言知识点速查

### 1. Python3 速查

#### (1) 遍历列表的 3 种标准写法

| 需求 | 标准写法 | 避坑 |
| :--- | :--- | :--- |
| **只要元素值** | `for s in strs:` | 本题无需下标，最简洁 |
| **只要下标** | `for i in range(len(strs)):` | — |
| **同时要下标和值** | `for i, num in enumerate(nums):` | `num` 只是变量名；**绝不能写 `for i, num in len(nums)`**（`len` 是单个整数不可遍历） |

#### (2) 本题核心操作

| 步骤 | 写法 | 说明 |
| :--- | :--- | :--- |
| **建空表** | `groups = {}` | 别漏等号 `=`；数据靠循环内赋值和 `.append()` 写入 |
| **算标签** | `key = "".join(sorted(s))` | `sorted("eat")` 返回 `['a','e','t']`，`"".join(...)` 拼回 `"aet"` |
| **入箱子** | `if key not in groups: groups[key] = []`<br>`groups[key].append(s)` | 首次见到该标签先建空列表，再追加原单词 |
| **打包返回** | `return list(groups.values())` | 取出全部 Value 小组并转成标准列表 |

---

### 2. C++ 速查

| 知识点 | 规则与写法 | 关键理解 |
| :--- | :--- | :--- |
| **分组哈希表** | `unordered_map<string, vector<string>> groups;` | Key 为标签 `string`，Value 为存原词的 `vector<string>` |
| **自动建空组** | `groups[key].push_back(s);` | `[]` 在 `key` 不存在时自动新建空 `vector`，省去 `if`；`push_back` 等价 Python `append` |
| **范围 `for` 与 `&`** | `for (const string& s : strs)`<br>`for (auto& p : groups)` | **看书 vs 复印书**：`int`/`char` 可传值，`string`/`vector`/`pair` **一律加 `&` 防拷贝**；只读加 `const` |
| **范围 `for` vs 迭代器** | 范围 `for` 是 `for (auto it = groups.begin(); it != groups.end(); ++it)` 的语法糖 | 迭代器 `it` 像指针 → **`it->second`**；<br>范围 `for` 的 `p` 是引用 → **`p.second`**；<br>不能写 `groups.find()` 遍历（`find(key)` 只精准查单个键） |
| **二维数组与 `std::move`** | `vector<vector<string>> res;`<br>`res.push_back(std::move(p.second));` | `std::move` 直接把小组“搬”进 `res` 避免深拷贝；Clang 要求写全名 `std::move` 防警告 |

---

### 3. C 语言核心难点速查

#### (1) 多级指针与输出参数规律（万能公式：装 `T` 的数组指针为 `T*`）

| 类型 / 参数 | 星数 | 含义 | 例子 / 写法 |
| :--- | :---: | :--- | :--- |
| `char` | 0 | 1 个字母 | `'e'` |
| `char*` | 1 | **1 个单词** | `"eat"` |
| `char**` | 2 | **1 个小组**（装多个 `char*` 单词） | `item->words`、输入 `strs` |
| `char***` | 3 | **所有小组**（装多个 `char**` 小组） | 返回值 `res` |
| `int* returnSize` | 1 | 修改外部 `int`：告知**一共有几组** | `*returnSize = HASH_COUNT(groups);` |
| `int** returnColumnSizes` | 2 | 修改外部 `int*`：指向**每组长度数组** | `*returnColumnSizes = colSizes;` |

> **对照 Day 1 理解 `item->words` 的 `malloc`**：
> - Day 1 申请 2 个 `int`：`int* res = (int*)malloc(sizeof(int) * 2);`
> - Day 2 申请 4 个 `char*`：`char** words = (char**)malloc(sizeof(char*) * item->cap);`
> - 每格只存 8 字节的单词地址（`char*`），不重复拷贝单词内容！

#### (2) `void*` 万能指针与 `qsort`

| 知识点 | 规则与写法 | 避坑提醒 |
| :--- | :--- | :--- |
| **`void` 与 `void*`** | `void` 无类型不能定义变量，但 `void*` 可存任意类型地址 | “只有门牌号没有房间大小说明书”，使用前须强转回具体类型再解引用 |
| **`qsort` 调用** | `qsort(key, strlen(key), sizeof(char), cmpChar);` | 先 `strcpy` 复印防破坏原词；只排 `strlen(key)` 个有效字母，**不排 `'\0'`**；函数名不加 `()` |
| **防溢出比较器** | `int x = *(const char*)a, y = *(const char*)b;`<br>`return (x > y) - (x < y);` | `< 0` 排前、`0` 相等、`> 0` 排后；`(x > y) - (x < y)` 只返 `-1/0/1`，排 `int` 100% 防溢出 |

#### (3) `uthash(STR)` + 手写迷你 `vector`（`size`/`cap`/`realloc`）

| 知识点 | 核心规则 |
| :--- | :--- |
| **`HASH_ADD_STR(groups, key, item)`** | 1. 必须**先 `strcpy(item->key, key)` 再上架**，且上架后不可修改 `key`；<br>2. 第 2 参 `key` 是结构体成员名，**只认定长数组 `char key[101]`**（写 `char*` 须改用 `HASH_ADD_KEYPTR`）。 |
| **`size` 与 `cap` 配合** | `size` 既是已装单词数，也是**下一个空位下标**；`cap` 是总格子数（初始设 `4` 减少小分组扩容）。交货时 `colSizes[idx]` 必须填 **`cur->size`**（绝不能填 `cur->cap`！）。 |
| **`realloc` 翻倍扩容** | `item->cap *= 2;`<br>`item->words = (char**)realloc(item->words, sizeof(char*) * item->cap);`<br>- 第 2 参是扩容后的**新总字节数**；<br>- 底层可能「原地扩建」或「异地搬家 + 自动拷贝 + 自动 `free` 旧块」，**必须用返回值覆盖原指针**防野指针；<br>- 容量翻倍均摊 $O(1)$（每次 `+1` 会退化为 $O(n^2)$）。 |
| **指针修改本体原理** | 当 `item != NULL` 时，`HASH_FIND_STR` 把仓库 `groups` 中箱子**本体的内存地址**交给 `item`；执行 `item->words[item->size++] = strs[i]` 直接改内存本体，`groups` 同步更新，无需再 `HASH_ADD_STR`！ |
| **零拷贝交货与释放** | `HASH_ITER` 中 `res[idx] = cur->words;` 把货架所有权直接交给 LeetCode，随后**只 `free(cur)` 释放箱子外壳，绝不能 `free(cur->words)`**！ |

---

## 三、踩坑排错速查表

| 报错 / 问题 | 原因 | 解决方法 |
| :--- | :--- | :--- |
| Python `AttributeError: no attribute 'groupAnagrams'` | 修改了 LeetCode 默认函数名（如改成 `word`） | 保留原函数名 `groupAnagrams` |
| C++ `expected ';'` & `unqualified call to 'std::move'` | 切回 C++ 漏写行尾分号；裸写 `move(...)` | 补分号，并写全名 **`std::move(...)`** |
| C `AddressSanitizer: SEGV in _serialize_string` | 把赋值 `=` 手滑写成判等 **`==`**（`item->words[item->size++] == strs[i];`），导致 `words` 留未初始化垃圾地址 | 改为单等号 `=`；记住：报错在 `_serialize_string` 说明函数已返回，问题出在返回数组内容或 `colSizes` |

---

## 四、一句话模板总结

> **看到「按某种等价特征对元素分组」→ 把每个元素映射成唯一的标准指纹（排序字符串 / 频次元组）作哈希表 Key，Value 存同组元素列表，最后收集所有 Value 返回。**
