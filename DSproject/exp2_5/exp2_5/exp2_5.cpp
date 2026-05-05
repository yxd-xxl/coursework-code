#include <iostream>
using namespace std;

typedef struct LNode {
    char data;
    struct LNode* next;
} LNode, * LinkList;

void InitList(LinkList& L) {
    L = new LNode;      // 创建头结点
    L->next = L;        // 头结点的 next 指向自己（循环）
}

bool ListEmpty(LinkList L) {
    return L->next == L;  // 头结点指向自己即为空
}

int ListLength(LinkList L) {
    int len = 0;
    LNode* p = L->next;  // 指向第一个结点
    while (p != L) {     // 循环结束条件：回到头结点
        len++;
        p = p->next;
    }
    return len;
}

bool GetElem(LinkList L, int i, char& e) {
    if (i < 1) return false;

    LNode* p = L->next;  // 指向第一个结点
    int j = 1;
    while (p != L && j < i) {  // 注意循环条件
        p = p->next;
        j++;
    }

    if (p == L) return false;  // 没找到

    e = p->data;
    return true;
}

int LocateElem(LinkList L, char e) {
    LNode* p = L->next;
    int pos = 1;
    while (p != L && p->data != e) {
        p = p->next;
        pos++;
    }

    if (p == L) return 0;  // 未找到
    return pos;            // 返回位置（从1开始）
}

bool ListInsert(LinkList& L, int i, char e) {
    if (i < 1) return false;

    LNode* p = L;  // p指向头结点
    int j = 0;

    // 找到第 i-1 个结点（前驱结点）
    while (p->next != L && j < i - 1) {  // 注意循环条件
        p = p->next;
        j++;
    }

    // 如果 i 超过长度+1，需要特殊处理
    if (j != i - 1 && i != ListLength(L) + 1) return false;

    // 创建新结点
    LNode* s = new LNode;
    s->data = e;
    s->next = p->next;
    p->next = s;

    return true;
}

bool ListDelete(LinkList& L, int i, char& e) {
    if (i < 1 || ListEmpty(L)) return false;

    LNode* p = L;  // p指向头结点
    int j = 0;

    // 找到第 i-1 个结点（前驱结点）
    while (p->next != L && j < i - 1) {
        p = p->next;
        j++;
    }

    if (p->next == L || j != i - 1) return false;  // i超出范围

    LNode* q = p->next;  // q指向要删除的结点
    e = q->data;
    p->next = q->next;
    delete q;  // 释放内存

    return true;
}

void PrintList(LinkList L) {
    if (ListEmpty(L)) {
        cout << "空链表" << endl;
        return;
    }

    LNode* p = L->next;  // 跳过头结点
    while (p != L) {     // 遍历直到回到头结点
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}

void CreateList_Tail(LinkList& L, int n) {
    InitList(L);  // 初始化带头结点的空循环单链表

    LNode* tail = L;  // tail始终指向尾结点（初始为头结点）
    char x;

    for (int i = 0; i < n; i++) {
        cin >> x;

        LNode* s = new LNode;
        s->data = x;
        s->next = L;    // 新结点的 next 指向头结点（循环）

        tail->next = s;
        tail = s;       // tail指向新的尾结点
    }
}

void DestroyList(LinkList& L) {
    if (L == NULL) return;

    LNode* p = L->next;
    LNode* q;

    // 释放所有数据结点
    while (p != L) {
        q = p->next;
        delete p;
        p = q;
    }

    // 释放头结点
    delete L;
    L = NULL;
}


int main() {
    // 初始化循环单链表 L
    LinkList L;
    InitList(L);

    // 插入 abcde
    ListInsert(L, 1, 'a');
    ListInsert(L, 2, 'b');
    ListInsert(L, 3, 'c');
    ListInsert(L, 4, 'd');
    ListInsert(L, 5, 'e');

    // 输出链表
    cout << "循环单链表中的元素: ";
    PrintList(L);

    // 求长度
    cout << "循环单链表的长度为：" << ListLength(L) << endl;

    // 判空
    if (ListEmpty(L))
        cout << "循环单链表为空" << endl;
    else
        cout << "循环单链表不为空" << endl;

    // 获取第三个元素
    char thirdElem;
    GetElem(L, 3, thirdElem);
    cout << "循环单链表第三个元素为：" << thirdElem << endl;

    // 查找元素 'a' 的位置
    int pos = LocateElem(L, 'a');
    if (pos != 0)
        cout << "元素 'a' 的位置是: " << pos << endl;
    else
        cout << "未找到元素 'a'！" << endl;

    // 在第4个位置插入 'f'
    ListInsert(L, 4, 'f');
    cout << "插入 'f' 后的循环单链表: ";
    PrintList(L);

    // 删除第三个元素
    char deletedElem;
    ListDelete(L, 3, deletedElem);
    cout << "删除第三个元素后的循环单链表: ";
    PrintList(L);

    // 销毁循环单链表
    DestroyList(L);

    return 0;
}