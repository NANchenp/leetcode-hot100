#include <algorithm>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        // 写法 1：unordered_map<char, int> 哈希映射版（与 Python dict 一一对应）
        unordered_map<char, int> seen;  // {字符: 上次出现的下标}
        int left = 0;
        int best = 0;
        int n = static_cast<int>(s.size());

        // 直接用 right 做循环变量（无需再单独维护一个相等的 i）
        for (int right = 0; right < n; right++) {
            char ch = s[right];

            // 只查 1 次哈希表（不要先 seen.count 再 seen.find 重复查找！）
            // 注意：seen.find(ch) 返回的是「迭代器（像指针）」，不是 int，不能写 (int)seen.find(ch)！
            // 取出里面的旧下标（Value）必须写 it->second，且加 1 用 + 1（别写成 += 1）
            auto it = seen.find(ch);
            if (it != seen.end() && it->second >= left) {
                left = it->second + 1;
            }

            seen[ch] = right;
            best = max(best, right - left + 1);
        }

        return best;
    }
};

/*
 * 写法 2（面试 0ms 极速加分版）：ASCII 128 定长数组代替哈希表！
 * 题目字符均为 ASCII（0 ~ 127），char 可直接当数组下标，零哈希开销；
 * 全部初始化为 -1，因 left >= 0，未出现时 last[ch] == -1 < left 天然不触发，连判存在都省了！
 *
 * int lengthOfLongestSubstring(string s) {
 *     vector<int> last(128, -1);  // 复习：圆括号构造 128 个 -1
 *     int left = 0, best = 0, n = static_cast<int>(s.size());
 *     for (int right = 0; right < n; right++) {
 *         char ch = s[right];
 *         if (last[ch] >= left) {
 *             left = last[ch] + 1;
 *         }
 *         last[ch] = right;
 *         best = max(best, right - left + 1);
 *     }
 *     return best;
 * }
 */
