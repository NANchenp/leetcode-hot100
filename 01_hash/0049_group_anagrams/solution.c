#include <stdlib.h>
#include <string.h>
#include "uthash.h"

// ① qsort 比较函数：按字符 ASCII 码升序
// 规则：qsort 为万能排序函数，规定参数固定为 const void*（万能只读指针，只有地址没有类型大小，
//       不能直接 *a 解引用，必须先强转成具体指针类型 (const char*) 再解引用）
int cmpChar(const void* a, const void* b) {
    int x = *(const char*)a;
    int y = *(const char*)b;
    // 返回 -1(x<y) / 0(x==y) / +1(x>y)；排 int 时写 (x > y) - (x < y) 可 100% 防止 x - y 整数溢出
    return (x > y) - (x < y);
}

// ② 定义哈希表节点结构体（相当于“一个分拣箱”）
typedef struct {
    char key[101];      // 箱子标签：排序后字符串（题目长度 <= 100，+1 留给 '\0'）
                        // 注意：写定长数组 char key[101] 才能直接用 HASH_ADD_STR（写 char* 指针不行）
    char** words;       // 货架（二级指针）：装多个 T 的动态数组指针为 T*，这里每格装 1 个单词 char*，故为 char**
    int size;           // 当前已装单词个数（同时也是下一个空位格子的下标）
    int cap;            // 当前货架总格子数（容量，装满时翻倍扩容）
    UT_hash_handle hh;  // uthash 固定要求的内部句柄字段，名字必须叫 hh
} GroupEntry;

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 *
 * 指针层数规律（每套一层数组多一颗 *）：
 *   char     -> 1 个字母
 *   char*    -> 1 个单词（如 "eat"）
 *   char**   -> 1 个小组（如 ["eat", "tea", "ate"]，输入 strs 也是该类型）
 *   char***  -> 所有小组的集合（返回值 res）
 * 输出参数规律（想修改外部的 T，参数传 T*）：
 *   int*  returnSize        -> 修改外部 int，告知共有多少组
 *   int** returnColumnSizes -> 修改外部 int*，指向每组各自长度的整数数组 colSizes
 */
char*** groupAnagrams(char** strs, int strsSize, int* returnSize, int** returnColumnSizes) {
    // ③ 创建空哈希表：表头指针必须初始化为 NULL
    GroupEntry* groups = NULL;

    // ④ 执行顺序：先拷贝并 qsort 算 key -> 查/建哈希表箱子 -> 必要时 realloc 扩容 -> 存入原单词
    for (int i = 0; i < strsSize; i++) {
        // 4.1 复印一份到临时字符数组 key 再排序，避免破坏原单词 strs[i]
        char key[101];
        strcpy(key, strs[i]);
        // qsort(首地址, 元素个数, 单元素字节数, 比较函数名不加括号)
        // 只排前 strlen(key) 个有效字母，绝不能把结尾 '\0' 一起排到前面！
        qsort(key, strlen(key), sizeof(char), cmpChar);

        // 4.2 用字符串键查表：item 是用来接收箱子地址的指针（不是新建哈希表）
        GroupEntry* item = NULL;
        HASH_FIND_STR(groups, key, item);

        // 4.3 仓库里还没这个箱子（item == NULL）：在堆区新建箱子并登记上架
        if (item == NULL) {
            item = (GroupEntry*)malloc(sizeof(GroupEntry));
            strcpy(item->key, key);  // 必须先填好 item->key，再 HASH_ADD_STR！
            item->size = 0;
            item->cap = 4;           // 初始给 4 格（经验值，减少小分组的扩容次数）
            // 对照 Day 1 的 (int*)malloc(sizeof(int) * 2)：这里把 int 换成 char*（每格存 1 个单词地址）
            item->words = (char**)malloc(sizeof(char*) * item->cap);
            // 第 2 个参数 key 是结构体里的字符数组字段名（不是字符串，也不是局部变量）
            HASH_ADD_STR(groups, key, item);
        }

        // 4.4 货架装满（size == cap）时手动扩容：容量翻倍（均摊 O(1)，避免每次 +1 退化为 O(n^2)）
        if (item->size == item->cap) {
            item->cap *= 2;
            // realloc 第 2 参数是扩容后的「新总字节数」；底层可能原地扩建或异地搬家并自动 free 旧块，
            // 所以必须用返回值重新覆盖 item->words，防止异地搬家后原指针变成野指针！
            item->words = (char**)realloc(item->words, sizeof(char*) * item->cap);
        }

        // 4.5 指针本体精髓：当 item != NULL 时，item 存的就是仓库 groups 中箱子本体的内存地址，
        //     直接通过 item->words 修改本体，groups 中对应箱子就同步合并进了 strs[i]！
        // 踩坑警示：务必写赋值「=」，千万别手滑写成判等「==」（否则 words 留垃圾值触发 SEGV）！
        item->words[item->size++] = strs[i];
    }

    // ⑤ 遍历整张哈希表，打包所有小组移交给 LeetCode
    int groupCount = HASH_COUNT(groups);  // 直接获取哈希表中小组总数
    char*** res = (char***)malloc(sizeof(char**) * groupCount);
    int* colSizes = (int*)malloc(sizeof(int) * groupCount);

    int idx = 0;
    GroupEntry *cur, *tmp;
    HASH_ITER(hh, groups, cur, tmp) {
        res[idx] = cur->words;       // 零拷贝移交货架指针给 res[idx]（由 LeetCode 负责释放）
        colSizes[idx] = cur->size;   // 必须填实际单词数 cur->size，绝不能填容量 cur->cap！
        idx++;

        HASH_DEL(groups, cur);       // 从哈希表注销该节点
        free(cur);                   // 只释放箱子外壳，绝不能 free(cur->words)（已交给 res！）
    }

    *returnSize = groupCount;
    *returnColumnSizes = colSizes;
    return res;
}
