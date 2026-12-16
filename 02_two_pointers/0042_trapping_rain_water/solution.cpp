#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int trap(vector<int>& height) {
        int n = static_cast<int>(height.size());
        // C++ 多变量声明规则（注意与 Python 元组解包区分！）：
        // ❌ 不能写 int left_max, right_max = 0, 0;（报语法错）
        // ❌ 也别写 int left_max, right_max = 0;（会导致 left_max 未初始化留垃圾值！）
        // ✅ 必须每个变量后面各自紧跟 = 初值
        int left = 0, right = n - 1;
        int left_max = 0, right_max = 0;
        int ans = 0;

        while (left < right) {
            left_max = max(left_max, height[left]);
            right_max = max(right_max, height[right]);

            if (left_max < right_max) {
                ans += left_max - height[left];
                left++;
            } else {
                ans += right_max - height[right];
                // 踩坑警示：右指针是往左收缩，务必写 right--！
                // 误写成 right++ 会越界读到堆内存垃圾值（如 1094795587）并触发 signed integer overflow！
                right--;
            }
        }

        return ans;
    }
};
