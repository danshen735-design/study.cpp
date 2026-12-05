#include <iostream>

struct Student
{
private: //  下面是私有禁区，外面绝对不能直接碰 
    int age = 0; 

public:  //  下面是公开窗口，对外提供安全的操作接口
    // 1. 只读接口（Getter）
    int get_age() const
    {
        return age;
    }

    void print_age() const
    {
        std::cout << "当前年龄: " << age << '\n';
    }

    // 2. 带安检的修改接口（Setter）
    void change_age(int new_age)
    {
        if (new_age < 0 || new_age > 150) // 拦截非法数据！
        {
            std::cout << "错误：年龄 " << new_age << " 不合法，修改被拒绝！\n";
            return;
        }
        age = new_age; // 只有合法数据才能放行写入
    }
};

int main()
{
    Student s1;

    // s1.age = 19;      //  编译直接报错！'age' 是 private 成员，外面禁止直接访问
    s1.change_age(-5);   // 输出: 错误：年龄 -5 不合法，修改被拒绝！
    s1.change_age(20);   // 合法，内部成员函数可以正常修改 private 的 age
    s1.print_age();      // 输出: 当前年龄: 20

    return 0;
}


/*
如果结构体不加public,private 那么默认它里面的成员都是public


*/
