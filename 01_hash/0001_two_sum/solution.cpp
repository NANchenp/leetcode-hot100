#include <unordered_map>
#include <vector>

using namespace std;

// LeetCode 为「核心代码模式」：输入通过参数传入，输出直接 return
class Solution {
public:  // class 成员默认 private，必须写 public: 才能被 LeetCode 后台调用
    // vector<int>& nums 中的「&」是引用（别名），不是取地址，避免把整个数组深拷贝一份
    vector<int> twoSum(vector<int>& nums, int target) {
        // unordered_map<Key类型, Value类型>：底层哈希表，平均增删改查 O(1)
        // （区别于红黑树 map 的 O(log n)）
        unordered_map<int, int> seen;

        // 可选优化说明：seen.reserve(nums.size()) 可提前预留桶空间、减少中途扩容(rehash)
        // 注意 reserve 只预留容量不放元素（size 仍为 0），不同于 vector::resize 会填满默认值；
        // 本题常提前 return，不加 reserve 反而更省内存。

        // nums.size() 返回无符号整数 size_t；提前转成有符号 int n，
        // 可防止空数组做 nums.size() - 1 时发生无符号下溢（绕回极大正数导致越界）
        int n = nums.size();

        for (int i = 0; i < n; i++) {
            int need = target - nums[i];

            // 只查询时优先用 find()，避免用 seen[need] 在查不到时偷偷插入 {need: 0}
            // auto 自动推导迭代器类型（省去写 unordered_map<int, int>::iterator）
            auto it = seen.find(need);

            // seen.end() 是尾后哨兵（类似 C 的 NULL），it != seen.end() 表示找到了
            if (it != seen.end()) {
                // 迭代器类似结构体指针：it->first 是 Key（数值），it->second 是 Value（下标）
                // {it->second, i} 是 C++11 列表初始化，自动构造 vector<int> 返回
                return {it->second, i};
            }

            // 存/改键值对直接用 []：不存在则新增，存在则更新
            seen[nums[i]] = i;
        }

        // 兜底返回空 vector，防止编译器报 control reaches end of non-void function 错误
        return {};
    }
};  // 注意：C++ 的 class/struct 定义末尾右大括号后必须加分号「;」
