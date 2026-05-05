#include <iostream>
using namespace std;

typedef struct DNode {
    char data;
    struct DNode* prior;
    struct DNode* next;
} DNode, * DLinkList;

void InitList(DLinkList& L) {
    L = new DNode;      // 创建头结点
    L->prior = NULL;    // 头结点的前驱指向 NULL
    L->next = NULL;     // 头结点的后继指向 NULL
}

bool ListEmpty(DLinkList L) {
    return L->next == NULL;
}

int ListLength(DLinkList L) {
    int len = 0;
    DNode* p = L->next;  // 指向第一个结点
    while (p != NULL) {
        len++;
        p = p->next;
    }
    return len;
}

bool GetElem(DLinkList L, int i, char& e) {
    if (i < 1) return false;

    DNode* p = L->next;  // 指向第一个结点
    int j = 1;
    while (p != NULL && j < i) {
        p = p->next;
        j++;
    }

    if (p == NULL) return false;

    e = p->data;
    return true;
}

int LocateElem(DLinkList L, char e) {
    DNode* p = L->next;
    int pos = 1;
    while (p != NULL && p->data != e) {
        p = p->next;
        pos++;
    }

    if (p == NULL) return 0;  // 未找到
    return pos;                // 返回位置（从1开始）
}

bool ListInsert(DLinkList& L, int i, char e) {
    if (i < 1) return false;

    DNode* p = L;  // p指向头结点
    int j = 0;

    // 找到第 i-1 个结点（前驱结点）
    while (p != NULL && j < i - 1) {
        p = p->next;
        j++;
    }

    if (p == NULL) return false;  // i超出范围

    // 创建新结点
    DNode* s = new DNode;
    s->data = e;
    s->prior = p;
    s->next = p->next;

    // 修改后继结点的前驱指针
    if (p->next != NULL) {
        p->next->prior = s;
    }
    p->next = s;

    return true;
}

bool ListDelete(DLinkList& L, int i, char& e) {
    if (i < 1) return false;

    DNode* p = L;  // p指向头结点
    int j = 0;

    // 找到第 i-1 个结点（前驱结点）
    while (p != NULL && j < i - 1) {
        p = p->next;
        j++;
    }

    if (p == NULL || p->next == NULL) return false;  // i超出范围

    DNode* q = p->next;  // q指向要删除的结点
    e = q->data;

    // 修改指针
    p->next = q->next;
    if (q->next != NULL) {
        q->next->prior = p;
    }

    delete q;  // 释放内存
    return true;
}

void PrintList(DLinkList L) {
    DNode* p = L->next;  // 跳过头结点
    while (p != NULL) {
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}

void CreateList_Tail(DLinkList& L, int n) {
    InitList(L);  // 初始化带头结点的空双链表

    DNode* tail = L;  // tail始终指向尾结点
    char x;

    for (int i = 0; i < n; i++) {
        cin >> x;

        DNode* s = new DNode;
        s->data = x;
        s->prior = tail;
        s->next = NULL;

        tail->next = s;
        tail = s;  // tail指向新的尾结点
    }
}

void DestroyList(DLinkList& L) {
    DNode* p = L;
    DNode* q;
    while (p != NULL) {
        q = p->next;
        delete p;
        p = q;
    }
    L = NULL;  // 头指针置空
}


int main() {
    // 初始化双链表 L
    DLinkList L;
    InitList(L);

    // 插入 abcde
    ListInsert(L, 1, 'a');
    ListInsert(L, 2, 'b');
    ListInsert(L, 3, 'c');
    ListInsert(L, 4, 'd');
    ListInsert(L, 5, 'e');

    // 输出链表
    cout << "双链表中的元素: ";
    PrintList(L);

    // 求长度
    cout << "双链表的长度为：" << ListLength(L) << endl;

    // 判空
    if (ListEmpty(L))
        cout << "双链表为空" << endl;
    else
        cout << "双链表不为空" << endl;

    // 获取第三个元素
    char thirdElem;
    GetElem(L, 3, thirdElem);
    cout << "双链表第三个元素为：" << thirdElem << endl;

    // 查找元素 'a' 的位置
    int pos = LocateElem(L, 'a');
    if (pos != 0)
        cout << "元素 'a' 的位置是: " << pos << endl;
    else
        cout << "未找到元素 'a'！" << endl;

    // 在第4个位置插入 'f'
    ListInsert(L, 4, 'f');
    cout << "插入 'f' 后的双链表: ";
    PrintList(L);

    // 删除第三个元素
    char deletedElem;
    ListDelete(L, 3, deletedElem);
    cout << "删除第三个元素后的双链表: ";
    PrintList(L);

    // 销毁双链表
    DestroyList(L);

    return 0;
}