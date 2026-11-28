#include<iostream>
using namespace std;
struct SqList
{
    int* data;
    int length;
    int capacity;
};//
void InitList(SqList& L, int capacity)//顺序表初始化
{
    L.data = new int[capacity] {};

    L.length = 0;

    L.capacity = capacity;
}
bool ListInsert(SqList& L, int n, int a)//在顺序表第n个位置(顺序表位置下标从1开始)插入a
{
    // 判断插入位置是否合法
    if (n < 1 || n > L.length + 1)
        return false;

    // 判断容量是否已满
    if (L.length >= L.capacity)
        return false;

    // 从后向前移动元素
    for (int i = L.length; i >= n; i--)
    {
        L.data[i] = L.data[i - 1];
    }

    // 插入元素
    L.data[n - 1] = a;

    // 更新实际元素数量
    L.length++;

    return true;
}
bool ListDlete(SqList& L, int n)//删除顺序表第n个元素
{
    // 判断删除位置是否合法
    if (n < 1 || n > L.length )
        return false;

    for (int i=n;i<L.length;i++)
    {
        L.data[i-1] = L.data[i];
    }

    

    // 更新实际元素数量
    L.length--;

    return true;
}
void ListTraverse(const SqList& L)//遍历顺序表所有元素
{
    if (L.data == nullptr)
        return;//直接退出当前函数，不返回具体值

    for (int i = 0; i < L.length; i++)
    {
        cout << L.data[i] << " ";
    }

    cout << endl;
}
int LocateElem(const SqList& L, int e)//查找元素
{
    for (int i = 0; i < L.length; i++)
    {
        if (L.data[i] == e)
        {
            return i + 1;
        }
    }

    return 0;
}
int main()
{
    SqList L{};//创建顺序表并初始化,但此时并没有申请实际的存储空间
    cout << "data: " << L.data << endl;
    cout << "length: " << L.length << endl;
    cout << "capacity: " << L.capacity << endl;//运行结果:空指针,0,0

    InitList(L, 10);
    cout << "data: " << L.data << endl;
    cout << "length: " << L.length << endl;
    cout << "capacity: " << L.capacity << endl;//运行结果:创建的动态数组的首地址,0,10

    for (int i = 0; i < L.capacity; i++)
    {
        cout << *(L.data + i) << " ";
    }
    cout << endl;
    //运行结果:十个0
 //至此完成了顺序表的创建

 ListInsert(L, 1, 5);
 cout << "data: " << L.data << endl;
 cout << "length: " << L.length << endl;
 cout << "capacity: " << L.capacity << endl;//运行结果:创建的动态数组的首地址,0,10
 for (int i = 0; i < L.capacity; i++)
 {
     cout << *(L.data + i) << " ";
 }
 cout<< endl;


}