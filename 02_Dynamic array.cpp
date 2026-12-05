#include<iostream>
#include<vector>
#include<algorithm> 
int main()
{
	std::vector<int>data;//创建一个动态数组data,但此时没有元素
	
	int a=data.size();//当前元素数量
	std::cout << a << std::endl;

	int b = data.capacity();//当前分配的存储空间最多容纳多少元素
	std::cout << b << std::endl;

	std::cout << data.empty() << std::endl;//empty() 用来检查容器当前内部元素个数是否为0。它的返回类型是 bool,如果容器为空（size() == 0），返回 true

	data.reserve(10);//让分配的存储空间知道可以容纳10个元素
	std::cout << data.capacity() << std::endl;

	data.resize(10);//改变元素数量   如果原来元素个数小于10,则会补充0   如果原来元素个数大于10,则会将多余的元素销毁(销毁后面的)

	
	
	//如何访问vector中的元素
	std::cout << data[0] << std::endl;//这种访问一定要访问的位置是有元素的  std::cout << data[11] << std::endl;这样就有问题 因为当前vector只有10个元素
	std::cout << data.at(0) << std::endl;//这种访问可以访问的位置没有元素 系统会进行报错指导 std::cout << data.at(10) << std::endl;
	std::cout << data.front() << std::endl;//访问第一个元素
	std::cout << data.back() << std::endl;//访问最后一个元素
	int* p = data.data();//要求vector是非空的 指针指向第一个元素   但要注意给vector增加新元素时,vector在内存中整体位置可能发生变换,此时指针指向的不一定还是第一个元素
	
	//vector的一些基本操作
	data.push_back(10);//添加元素
	data.insert(data.begin() + 1, 100);//在第一个元素后面插入100
	data.pop_back();//删掉最后一个元素
	data.erase(data.begin() + 1);//删掉第一个元素后面的元素
	data.clear();//清空所有元素


	//vector经常与算法库一起使用  #include<algorithm>
	std::vector<int>c{ 5,2,8,1,9 };
	std::sort(c.begin(), c.end());
	return 0;

}
