#include<iostream>

//构造函数 constructor

/*
1.不含参数的构造函数
 
struct Student
{
    int age;

    Student()
    {
        age = 20;          //构造函数    名称必须与结构体名称相同  且没有返回值连void也不能写  {}里为执行内容   在之后每次创建对象时 会自动执行
    }
};

int main()
{
    Student s1;
    Student s2;

    std::cout << s1.age << '\n';
    std::cout << s2.age << '\n';

    return 0;
}
*/


/*
2.含参数的构造函数
struct Student
{
    int age;

    Student(int a)   这里： int a：构造函数接收一个整数参数。  age = a：把传入的参数赋值给成员变量 age。
    {
        age = a;
    }
};

int main()
{
    Student s1(20);
    Student s2(18);
    Student s3(22);

    std::cout << s1.age << '\n';
    std::cout << s2.age << '\n';
    std::cout << s3.age << '\n';

    return 0;
}


现代cpp更推荐这样写


struct Student
{
    int age;
    double score;

    Student(int a, double s) : age(a), score(s)
    {
    }
};

int main()
{
    Student s1(20, 95.5);
}

*/


/*
3.构造函数重载
#include <iostream>

struct Student
{
    int age;

    // 无参数构造函数
    Student() : age(18)
    {
    }

    // 带一个参数的构造函数
    Student(int a) : age(a)
    {
    }
};

int main()
{
    Student s1;
    Student s2(20);

    std::cout << s1.age << '\n';         18
    std::cout << s2.age << '\n';         20

    return 0;
}



*/
