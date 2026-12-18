#include <array>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(p.size());
        if (n < m) {
            return {};
        }

        // 建空结果数组：vector<int> res;（绝不能写成 int res = []，C++ 里 [] 是 Lambda 匿名函数开头！）
        vector<int> res;

        // 26 格记分牌（array<int, 26> 开在栈上零堆分配；也可用 vector<int> p_cnt(26, 0), w_cnt(26, 0);）
        // 两者均直接支持用 == 比较 26 个元素是否完全一致（O(26) = O(1)）
        array<int, 26> p_cnt{}, w_cnt{};

        // C++ 中 char 本身可直接相减转成 0~25 下标（无需 Python 的 ord()）
        for (char ch : p) {
            p_cnt[ch - 'a']++;
        }

        for (int right = 0; right < n; right++) {
            // ① 右边新字符进窗
            w_cnt[s[right] - 'a']++;

            // ② 窗口超宽时，踢出左边滑出去的字符 s[right - m]
            if (right >= m) {
                w_cnt[s[right - m] - 'a']--;
            }

            // ③ 频次数组完全一致 -> 记录左端点下标（C++ 追加元素是 push_back，不是 Python 的 append！）
            if (w_cnt == p_cnt) {
                res.push_back(right - m + 1);
            }
        }

        return res;
    }
};
