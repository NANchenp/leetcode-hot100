#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        vector<vector<int>> res;
        // 1. C++ 排序是独立函数 sort(begin, end)，原地修改无返回值（不是 nums.sorted{...}，前面不写 nums =）
        sort(nums.begin(), nums.end());

        int n = nums.size();  // 提前转成有符号 int，防 n < 2 时 n - 2 无符号下溢

        for (int i = 0; i < n - 2; i++) {
            // 2. 剪枝：排序后若最小的 nums[i] > 0，三个正数之和必 > 0，直接 break 结束循环
            //    注意：是严格 > 0（不会误杀 [0, 0, 0]）；且用 break 而非 return {}，保留已找到的 res
            if (nums[i] > 0) {
                break;
            }

            // 3. 外层去重：continue 跳过本轮剩余代码，直接执行 i++ 进入下一轮
            if (i > 0 && nums[i] == nums[i - 1]) {
                continue;
            }

            // 4. 内层相向左右双指针
            int left = i + 1;
            int right = n - 1;
            while (left < right) {
                int total = nums[i] + nums[left] + nums[right];
                if (total < 0) {
                    left++;
                } else if (total > 0) {
                    right--;
                } else {
                    // C++11 列表初始化：把三个数打包成 vector<int> 塞进 res（返回空 vector 也用 {} 不是 []）
                    res.push_back({nums[i], nums[left], nums[right]});

                    // 内层去重口诀：「指针往哪边走，就提前往哪边看」
                    // left 往右走看 left + 1；right 往左走看 right - 1（写反会跳漏答案甚至越界！）
                    while (left < right && nums[left + 1] == nums[left]) {
                        left++;
                    }
                    while (left < right && nums[right - 1] == nums[right]) {
                        right--;
                    }

                    // 跨过重复值，双向收缩继续寻找同一 nums[i] 的其他解
                    left++;
                    right--;
                }
            }
        }

        return res;
    }
};
