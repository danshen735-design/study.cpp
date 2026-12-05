#include<iostream>
#include<vector>  

int add(int a, int b)
{
    return a + b;
}

int multiply(int a, int b)
{
    return a * b;
}

int main()
{
    int (*func)(int, int) = add;//定义函数指针func 并让func指向add这个函数    这里func可以随便换一个名字

    std::cout << func(3, 4) << '\n';

    func = multiply;//让函数指针func指向multiply这个函数

    std::cout << func(3, 4) << '\n';


    //用using起类型别名
    using MathFunc = int(*)(int, int); // 第一步：定义一种叫 MathFunc 的新类型
    MathFunc func1 = add;               // 第二步：像用 int 一样用 MathFunc 声明变量
    std::cout << func1(3, 4) << '\n';
    func1 = multiply;
    std::cout << func1(3, 4) << '\n';
}
