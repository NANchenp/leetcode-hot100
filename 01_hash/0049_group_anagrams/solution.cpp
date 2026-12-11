#include <algorithm>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        // 分组哈希表：Key 为排序后的标签 string，Value 为存原单词的动态数组 vector<string>
        unordered_map<string, vector<string>> groups;

        // C++11 范围 for 循环（类似 Python 的 for s in strs）：
        // - &（引用）：不拷贝整个字符串，直接看原元素（小类型 int 可传值，大对象 string/vector 一律加 &）
        // - const：承诺循环内只读不改 s
        for (const string& s : strs) {
            string key = s;                // 拷贝一份用来排序，避免破坏原单词 s
            sort(key.begin(), key.end());  // 原地按字母升序排序，得到统一标签

            // C++ unordered_map 的 [] 在 key 不存在时会自动新建一个空 vector<string>，
            // 所以连 if 判空都省了，直接 push_back(s) 追加即可（等价于 Python 的 .append(s)）
            groups[key].push_back(s);
        }

        // 二维动态数组：装着若干个小组（vector<string>）
        vector<vector<string>> res;
        res.reserve(groups.size());

        // 遍历整张哈希表（范围 for 本质上是 begin()/end()/++it 迭代器循环的语法糖）：
        // - auto& 自动推导为 pair<const string, vector<string>>&，加 & 避免拷贝整个小组
        // - 注意：p 是元素引用，用点号 p.second；若用迭代器 it，则用箭头 it->second
        // - 不能写 groups.find()，因为 find(key) 是按指定键精准搜寻单个元素
        for (auto& p : groups) {
            // std::move 把小组直接“搬”进 res 避免深拷贝（新版 Clang 要求写全名 std::move 防警告）
            res.push_back(std::move(p.second));
        }

        return res;
    }
};
