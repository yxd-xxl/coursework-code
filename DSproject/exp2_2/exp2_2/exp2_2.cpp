#include <iostream>
using namespace std;

// 单链表节点
typedef struct LNode {
    char data;
    struct LNode* next;
} LNode, * LinkList;

// 1 初始化
bool InitList(LinkList& h) {
    h = new LNode;
    h->next = NULL;
    return true;
}

// 2 尾插
bool InsertRear(LinkList& h, char e) {
    LNode* p = new LNode;
    p->data = e;
    p->next = NULL;
    LNode* r = h;
    while (r->next) r = r->next;
    r->next = p;
    return true;
}

// 3 输出
void PrintList(LinkList h) {
    LNode* p = h->next;
    while (p) {
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}

// 4 求长度
int GetLength(LinkList h) {
    int len = 0;
    LNode* p = h->next;
    while (p) len++, p = p->next;
    return len;
}

// 5 判断是否空
bool IsEmpty(LinkList h) {
    return h->next == NULL;
}

// 6 取第i个元素
bool GetElem(LinkList h, int i, char& e) {
    LNode* p = h->next;
    int j = 1;
    while (p && j < i) p = p->next, j++;
    if (!p) return false;
    e = p->data;
    return true;
}

// 7 查找元素位置
int LocateElem(LinkList h, char e) {
    LNode* p = h->next;
    int pos = 1;
    while (p) {
        if (p->data == e) return pos;
        p = p->next; pos++;
    }
    return 0;
}

// 8 第i位插入
bool ListInsert(LinkList& h, int i, char e) {
    LNode* p = h;
    int j = 0;
    while (p && j < i - 1) p = p->next, j++;
    if (!p) return false;
    LNode* s = new LNode;
    s->data = e;
    s->next = p->next;
    p->next = s;
    return true;
}

// 9 删除第i位
bool ListDelete(LinkList& h, int i) {
    LNode* p = h;
    int j = 0;
    while (p->next && j < i - 1) p = p->next, j++;
    if (!p->next) return false;
    LNode* q = p->next;
    p->next = q->next;
    delete q;
    return true;
}

// 10 释放链表
void DestroyList(LinkList& h) {
    LNode* p = h, * q;
    while (p) {
        q = p;
        p = p->next;
        delete q;
    }
    h = NULL;
}

int main() {
    LinkList h;
    char e;
    int pos;

    // (1) 初始化
    InitList(h);

    // (2) 插入a b c d e
    InsertRear(h, 'a');
    InsertRear(h, 'b');
    InsertRear(h, 'c');
    InsertRear(h, 'd');
    InsertRear(h, 'e');

    // (3) 输出
    PrintList(h);

    // (4) 输出长度
    cout << GetLength(h) << endl;

    // (5) 判断是否为空
    cout << "是否为空：" << (IsEmpty(h) ? "是" : "否") << endl;

    // (6) 输出第3个元素
    GetElem(h, 3, e);
    cout << "第3个元素：" << e << endl;

    // (7) 输出a的位置
    pos = LocateElem(h, 'a');
    cout << "a的位置：" << pos << endl;

    // (8) 第4位插入f
    ListInsert(h, 4, 'f');

    // (9) 输出
    PrintList(h);

    // (10) 删除第3位
    ListDelete(h, 3);

    // (11) 输出
    PrintList(h);

    // (12) 释放
    DestroyList(h);

    return 0;
}