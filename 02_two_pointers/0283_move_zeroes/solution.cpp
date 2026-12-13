#include <utility>
#include <vector>

using namespace std;

class Solution {
public:
    // vector<int>& nums 传引用：原地修改原数组，返回值 void 无需 return
    void moveZeroes(vector<int>& nums) {
        int slow = 0;         // 慢指针：指向下一个该放非零数的空位
        int n = nums.size();  // 提前转成有符号 int，避免与无符号 size_t 混比

        // C++ 传统 for 循环三段必须用「分号 ;」分隔（不要与 Python range 的逗号混淆）：
        // 1. 初始化：int fast = 0（直接定义在 for 内部最干净）
        // 2. 继续条件：fast < n（必须是比较条件，绝不能只写一个数字 n）
        // 3. 每轮更新：fast++
        for (int fast = 0; fast < n; fast++) {
            // 访问数组下标必须用方括号 []（写成 nums(fast) 会被当成函数调用报错）
            if (nums[fast] != 0) {
                // 标准库一行原地交换（加 fast != slow 可跳过开头连续非零时的自交换）
                if (fast != slow) {
                    swap(nums[slow], nums[fast]);
                }
                slow++;
            }
        }
    }
};
