#include <algorithm>
#include <unordered_set>
#include <vector>

using namespace std;

class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        // 1. 用迭代器区间一步构造去重哈希集合 unordered_set（只存 Key，不存 Value，适合去重/查存在）
        //    习惯：传区间/参数用圆括号 (...)，直接列举元素 {1, 2, 3} 时用花括号 {...}
        //    （避免混淆 vector<int> v(5, 1)「5 个 1」与 v{5, 1}「两个元素 5 和 1」）
        unordered_set<int> num_set(nums.begin(), nums.end());

        int best = 0;  // 初始为 0，空数组自动返回 0（C++ 变量必须显式声明类型 int）

        // 2. 遍历去重后的集合（不是原数组 nums）：
        //    unordered_set 的元素是单个 int，可直接写 for (int x : num_set)（int 很小无需加 &）
        //    区别：unordered_map 的元素是 pair<const K, V>，不可写 for (int x : seen)，
        //          须写 for (const auto& p : seen) 或 C++17 的 for (auto [k, v] : seen)
        for (int x : num_set) {
            // 只从连续序列的「龙头（起点）」开始数：x - 1 不在集合里才是起点
            // count(k) 存在返回 1、不存在返回 0（等价于 find(k) == num_set.end()）
            if (!num_set.count(x - 1)) {
                int cur = x;  // cur 表示当前往后走到的「数字」
                while (num_set.count(cur + 1)) {
                    cur++;
                }
                // 放在 while 外面、if 里面统一结算：
                // 长度是 cur - x + 1（不是末尾数字 cur 本身！）
                best = max(best, cur - x + 1);
            }
        }

        return best;
    }
};
