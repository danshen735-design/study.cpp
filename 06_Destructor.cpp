#include<iostream>

//析构函数

struct Student
{ 
    int age;

    // 构造函数
    Student(int a) : age(a)
    {
        std::cout << "Student 创建\n";
    }

    // 析构函数
    ~Student()
    {
        std::cout << "Student 销毁\n";
    }
};

int main()
{
    Student s1(20);

    std::cout << "main 函数继续执行\n";

    return 0;
}
/*
析构函数有几个特点：
1. 名称是结构体名称前面加 ~。
2. 没有返回值，连 void 都不写。
3. 不接收参数。
4. 一个结构体只能有一个析构函数，不能重载
*/

//析构函数最重要的用途是：对象销毁时，执行必要的清理操作。 我们这里只是用文字去模拟销毁操作 实际上在{}里写需要执行的清理操作就行


/*
RAII（Resource Acquisition Is Initialization，资源获取即初始化）是现代 C++ 资源管理的绝对核心，其本质是将“外部资源的生命周期”与“栈对象的生命周期”死死绑定。

### 1. 核心机制（两步闭环）

* **获取即初始化（Constructor）**：在对象创建（构造函数执行）的那一瞬间，完成资源的申请（如分配堆内存、打开文件、获取多线程锁、建立网络连接）。
* **销毁即释放（Destructor）**：在对象生命周期结束（离开 `{}` 作用域触发析构函数）的那一瞬间，自动完成资源的释放与清理。

### 2. 为什么它不可替代？

* **100% 确定性释放**：只要栈对象成功构造，无论函数是正常走完、提前 `return`，还是中途抛出异常崩溃退出，C++ 编译器都**绝对保证**在离开作用域时自动调用其析构函数。
* **消除人为遗漏**：把“靠程序员脑子记住去 `delete` / `close`”变成了“编译器强制自动执行”，彻底消灭内存泄漏、文件句柄耗尽和死锁。

### 3. 日常开发中的两层用法

* **优先使用标准库现成 RAII 组件（Zero-Overhead / Rule of Zero）**：
* 堆内存 $\rightarrow$ `std::unique_ptr`、`std::shared_ptr`、`std::vector`、`std::string`
* 文件读写 $\rightarrow$ `std::ifstream` / `std::ofstream`
* 多线程锁 $\rightarrow$ `std::lock_guard` / `std::unique_lock`


* **封装底层 C 接口时手写 RAII 类**：只有对接裸指针、系统句柄、显卡显存等没有现代 C++ 包装的底层资源时，才自己写一个管理类，在构造函数里申请，在析构函数里释放。

### 一句话口诀

**不手写裸释放，把资源关进对象里；出生时拿，临死前自动还。**





*/
#include <iostream>
#include <memory>

struct Data
{
    ~Data()
    {
        std::cout << "Data 销毁\n";
    }
};

struct Manager
{
    std::unique_ptr<Data> ptr;

    Manager()
        : ptr(std::make_unique<Data>())
    {
        std::cout << "Manager 创建\n";
    }

    ~Manager()
    {
        std::cout << "Manager 析构函数执行\n";
    }
};

int main()
{
    {
        Manager m;

        std::cout << "使用资源\n";
    }

    std::cout << "内部作用域结束\n";

    return 0;
}
//当一个外层结构体/类包含另一个内层对象（直接作为成员变量，或通过 std::unique_ptr 等智能指针持有其所有权）时,
// C++ 编译器遵循严格的栈式对称原则（先进后出，LIFO）：先构造依赖项，后构造宿主；先析构宿主，后销毁依赖项。
