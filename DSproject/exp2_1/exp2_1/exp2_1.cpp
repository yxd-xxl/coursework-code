#include <iostream>
using namespace std;

const int MAXSIZE = 100;

class SqList
{
private:
    char data[MAXSIZE];
    int length;

public:
    SqList()
    {
        length = 0;
    }

    bool InsertRear(char e)
    {
        if (length >= MAXSIZE)
            return false;
        data[length] = e;
        length++;
        return true;
    }

    void PrintList()
    {
        for (int i = 0; i < length; i++)
        {
            cout << data[i] << " ";
        }
        cout << endl;
    }

    int GetLength()
    {
        return length;
    }

    bool IsEmpty()
    {
        return length == 0;
    }

    bool GetElem(int i, char& e)
    {
        if (i < 1 || i > length)
            return false;
        e = data[i - 1];
        return true;
    }

    int LocateElem(char e)
    {
        for (int i = 0; i < length; i++)
        {
            if (data[i] == e)
                return i + 1;
        }
        return 0;
    }

    bool ListInsert(int i, char e)
    {
        if (i < 1 || i > length + 1 || length >= MAXSIZE)
            return false;

        for (int j = length; j >= i; j--)
        {
            data[j] = data[j - 1];
        }

        data[i - 1] = e;
        length++;
        return true;
    }

    bool ListDelete(int i)
    {
        if (i < 1 || i > length)
            return false;

        for (int j = i; j < length; j++)
        {
            data[j - 1] = data[j];
        }

        length--;
        return true;
    }
};

int main()
{
    SqList L;

    L.InsertRear('a');
    L.InsertRear('b');
    L.InsertRear('c');
    L.InsertRear('d');
    L.InsertRear('e');

    cout << "初始顺序表：";
    L.PrintList();

    char e;
    L.GetElem(3, e);
    cout << "第3个元素：" << e << endl;

    cout << "元素a的位置：" << L.LocateElem('a') << endl;

    L.ListInsert(4, 'f');
    cout << "在第4位插入f后：";
    L.PrintList();

    L.ListDelete(3);
    cout << "删除第3位后：";
    L.PrintList();

    return 0;
}
