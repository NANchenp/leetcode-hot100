#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int maxArea(vector<int>& height) {
        // 提前转成 int 再减 1，防止空数组时无符号 size_t 下溢
        int left = 0;
        int right = static_cast<int>(height.size()) - 1;
        int best = 0;

        // 推荐用 left < right（比 left != right 更安全）
        while (left < right) {
            // 进阶小优化：直接判断左右哪边更矮，顺手省去一次 std::min 调用，
            // 依然严格遵守「先算当前面积，再移动短板指针」的顺序
            if (height[left] < height[right]) {
                best = std::max(best, height[left] * (right - left));
                left++;
            } else {
                best = std::max(best, height[right] * (right - left));
                right--;
            }
        }

        return best;
    }
};
