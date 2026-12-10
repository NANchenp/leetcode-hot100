#include <stdlib.h>
#include "uthash.h"

/*
 * C 运行时内存四区速记：
 *   1. 栈区（Stack）：局部变量、函数参数，函数 return 自动销毁
 *   2. 堆区（Heap）：malloc/calloc 动态申请，需手动 free 释放
 *   3. 全局/静态区（Data/BSS）：全局变量、static 变量，程序结束才释放
 *   4. 代码区（Text）：编译后的只读机器指令
 */

// 1. 定义哈希表节点结构体（类比链表节点，LeetCode 环境已内置 uthash.h）
typedef struct {
    int key;            // 键：存数组里的数值 nums[i]
    int val;            // 值：存对应的下标 i
    UT_hash_handle hh;  // uthash 固定要求的句柄字段，名字必须叫 hh（相当于隐形 next 指针）
} HashEntry;

// 2. 释放整个哈希表的堆内存（类比释放链表：必须用 tmp 提前记住下一个节点，防止 free 后断链）
static void freeHash(HashEntry* head) {
    HashEntry *cur, *tmp;
    HASH_ITER(hh, head, cur, tmp) {
        HASH_DEL(head, cur);  // 先把 cur 从哈希表中摘除
        free(cur);            // 再归还 cur 占用的堆内存
    }
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    // 3. 创建空哈希表：指针必须初始化为 NULL（就像空链表 head = NULL），否则野指针崩溃
    HashEntry* seen = NULL;

    for (int i = 0; i < numsSize; i++) {
        int need = target - nums[i];  // 用减法代替加法，避免整数溢出

        // 4. 先查 need 是否已在哈希表中
        // 为什么传 &need（地址）？因为 C 没有模板，uthash 底层通用宏按「起始地址 + sizeof(int) 字节数」
        // 读取原始二进制字节来算哈希和比对（注意：不是对内存地址本身求哈希）
        HashEntry* item = NULL;
        HASH_FIND_INT(seen, &need, item);
        if (item != NULL) {
            // LeetCode C 返回数组黄金模板：
            // (1) 必须在堆上 malloc（不能返回栈区 int res[2] 会销毁，也不能返回全局/static 数组因后台会 free 导致崩溃）
            // (2) 放在 if 找到答案时再 malloc，避免无解时内存泄漏
            int* res = (int*)malloc(sizeof(int) * 2);
            res[0] = item->val;  // 结构体指针用 -> 访问成员
            res[1] = i;
            *returnSize = 2;     // C 指针不自带长度，通过解引用 *returnSize 通知判题机数组长度
            freeHash(seen);      // 返回前清理哈希表，做到零内存泄漏
            return res;
        }

        // 5. 没找到，把当前 {nums[i]: i} 存进哈希表
        // uthash 不允许重复 ADD 相同的 key，所以插入前先查重
        HashEntry* exist = NULL;
        HASH_FIND_INT(seen, &nums[i], exist);
        if (exist == NULL) {
            // 新节点必须在堆区 malloc（不能用循环栈变量，否则下次循环会被覆盖销毁）
            HashEntry* node = (HashEntry*)malloc(sizeof(HashEntry));
            node->key = nums[i];
            node->val = i;
            // 第 2 个参数 key 是结构体里作为哈希键的「成员变量名」（宏替换成字段偏移），
            // 不是普通变量也不是字符串；若结构体字段改名为 num，这里也需改为 num
            HASH_ADD_INT(seen, key, node);
        }
    }

    // 6. 兜底返回：防止非 void 函数走到结尾无 return 触发
    //    error: control reaches end of non-void function [-Werror=return-type]
    freeHash(seen);
    *returnSize = 0;
    return NULL;
}
