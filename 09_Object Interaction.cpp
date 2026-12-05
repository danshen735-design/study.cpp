#include <iostream>
#include <string>

// 角色 1：ATM 机
class ATM
{
private: 
    int cash_pool = 10000; // ATM 机里的现金池（私有，外面不能随便拿）

public:
    // 对外服务窗口：吐钱
    bool dispense_cash(int amount)
    {
        if (amount <= cash_pool)
        {
            cash_pool -= amount;
            std::cout << "[ATM] 吐出现金: " << amount << " 元（机器剩余: " << cash_pool << " 元）\n";
            return true;
        }
        std::cout << "[ATM] 机器现金不足！\n";
        return false;
    }
};

// 角色 2：储户
class Person
{
private:
    std::string name;
    int wallet = 0; // 个人钱包（私有）

public:
    Person(std::string n) : name(n) {}

    //  核心交互：Person 和 ATM 临时交互一次
    // 注意参数是 ATM&（引用），因为取钱会真实减少 ATM 机里的 cash_pool
    void withdraw_from(ATM& machine, int amount)
    {
        std::cout << name << " 走到 ATM 机前准备取 " << amount << " 元...\n";

        // 通过调用 ATM 的 public 函数完成交互
        if (machine.dispense_cash(amount))
        {
            wallet += amount; // 自己钱包增加
            std::cout << name << " 取款成功！现在钱包里有: " << wallet << " 元\n";
        }
    }
};

int main()
{
    ATM street_atm;        // 街边的 ATM 机（独立对象）
    Person tom("Tom");     // 路人 Tom（独立对象）

    // 发生临时交互：Tom 使用这台 ATM 取 500 元
    tom.withdraw_from(street_atm, 500);

    return 0;
}
