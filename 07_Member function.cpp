//member function 结构体里面的函数

#include<iostream>

struct student
{ 
	int age;
	void print_age()const    //只读不改
    {
		std::cout << age << '\n';
	}
	void change_age(int a)    //可读可改
	{
		age = a;
		
	}
};


int main()
{
	student s1;
	s1.age = 19;
	s1.print_age();
	s1.change_age(20);
	s1.print_age();




	return 0;

}



