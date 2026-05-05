#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

// 定义职工结构体
struct Emp {
    int no;          // 工号
    char name[20];   // 姓名
    int depno;       // 部门号
    double salary;   // 工资
};

// 定义链表结点
struct Node {
    Emp data;
    Node* next;
};

// 1. 从文件读取并创建链表
Node* createListFromFile() {
    Node* head = new Node; // 头结点
    head->next = nullptr;
    Node* tail = head;

    ifstream infile("emp.dat", ios::binary);
    if (!infile) {
        cout << "文件打开失败！" << endl;
        return head;
    }

    Emp emp;
    while (infile.read((char*)&emp, sizeof(Emp))) {
        Node* newNode = new Node;
        newNode->data = emp;
        newNode->next = nullptr;
        tail->next = newNode;
        tail = newNode;
    }
    infile.close();
    return head;
}

// 2. 插入一个职工记录
void insertEmp(Node* head, Emp emp) {
    Node* newNode = new Node;
    newNode->data = emp;
    newNode->next = nullptr;

    Node* tail = head;
    while (tail->next != nullptr) {
        tail = tail->next;
    }
    tail->next = newNode;
}

// 3. 显示所有职工记录
void showAllEmp(Node* head) {
    Node* p = head->next;
    if (p == nullptr) {
        cout << "链表为空！" << endl;
        return;
    }
    cout << "工号\t姓名\t部门号\t工资" << endl;
    while (p != nullptr) {
        cout << p->data.no << "\t"
            << p->data.name << "\t"
            << p->data.depno << "\t"
            << p->data.salary << endl;
        p = p->next;
    }
}

// 4. 按工号递增排序
void sortByNo(Node* head) {
    if (head->next == nullptr || head->next->next == nullptr) return;
    Node* p, * q;
    Emp temp;
    for (p = head->next; p != nullptr; p = p->next) {
        for (q = p->next; q != nullptr; q = q->next) {
            if (p->data.no > q->data.no) {
                temp = p->data;
                p->data = q->data;
                q->data = temp;
            }
        }
    }
}

// 5. 按部门号递增排序
void sortByDepno(Node* head) {
    if (head->next == nullptr || head->next->next == nullptr) return;
    Node* p, * q;
    Emp temp;
    for (p = head->next; p != nullptr; p = p->next) {
        for (q = p->next; q != nullptr; q = q->next) {
            if (p->data.depno > q->data.depno) {
                temp = p->data;
                p->data = q->data;
                q->data = temp;
            }
        }
    }
}

// 6. 按工资递增排序
void sortBySalary(Node* head) {
    if (head->next == nullptr || head->next->next == nullptr) return;
    Node* p, * q;
    Emp temp;
    for (p = head->next; p != nullptr; p = p->next) {
        for (q = p->next; q != nullptr; q = q->next) {
            if (p->data.salary > q->data.salary) {
                temp = p->data;
                p->data = q->data;
                q->data = temp;
            }
        }
    }
}

// 7. 删除指定工号的职工记录
void deleteEmpByNo(Node* head, int no) {
    Node* p = head;
    while (p->next != nullptr && p->next->data.no != no) {
        p = p->next;
    }
    if (p->next == nullptr) {
        cout << "未找到该工号的职工！" << endl;
        return;
    }
    Node* delNode = p->next;
    p->next = delNode->next;
    delete delNode;
    cout << "删除成功！" << endl;
}

// 8. 删除所有记录
void deleteAllEmp(Node* head) {
    Node* p = head->next;
    Node* q;
    while (p != nullptr) {
        q = p->next;
        delete p;
        p = q;
    }
    head->next = nullptr;
    cout << "所有记录已删除！" << endl;
}

// 9. 将链表存储到文件
void saveToFile(Node* head) {
    ofstream outfile("emp.dat", ios::binary | ios::trunc);
    if (!outfile) {
        cout << "文件打开失败！" << endl;
        return;
    }
    Node* p = head->next;
    while (p != nullptr) {
        outfile.write((char*)&p->data, sizeof(Emp));
        p = p->next;
    }
    outfile.close();
    cout << "数据已保存到文件！" << endl;
}

// 主函数
int main() {
    Node* head = createListFromFile();
    int choice;
    Emp emp;
    int no;

    while (true) {
        cout << "\n===== 职工管理系统 =====" << endl;
        cout << "1. 插入职工记录" << endl;
        cout << "2. 显示所有职工" << endl;
        cout << "3. 按工号排序" << endl;
        cout << "4. 按部门号排序" << endl;
        cout << "5. 按工资排序" << endl;
        cout << "6. 删除指定工号职工" << endl;
        cout << "7. 删除全部记录" << endl;
        cout << "8. 保存到文件" << endl;
        cout << "0. 退出" << endl;
        cout << "请输入选择：";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "请输入工号、姓名、部门号、工资：";
            cin >> emp.no >> emp.name >> emp.depno >> emp.salary;
            insertEmp(head, emp);
            break;
        case 2:
            showAllEmp(head);
            break;
        case 3:
            sortByNo(head);
            cout << "按工号排序完成！" << endl;
            break;
        case 4:
            sortByDepno(head);
            cout << "按部门号排序完成！" << endl;
            break;
        case 5:
            sortBySalary(head);
            cout << "按工资排序完成！" << endl;
            break;
        case 6:
            cout << "请输入要删除的工号：";
            cin >> no;
            deleteEmpByNo(head, no);
            break;
        case 7:
            deleteAllEmp(head);
            break;
        case 8:
            saveToFile(head);
            break;
        case 0:
            saveToFile(head); // 退出前保存
            deleteAllEmp(head); // 释放内存
            delete head;
            cout << "退出程序！" << endl;
            return 0;
        default:
            cout << "输入错误，请重新选择！" << endl;
        }
    }
}