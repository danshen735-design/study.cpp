/*   
void func() 
{
    int* p = new int(10);

    // 忘记 delete
}
函数执行结束后，局部指针变量 p 不再存在。

但是，new 创建的整数对象并不会因为 p 消失而自动释放。

这就造成了内存泄漏。

如果一个大型工程中有很多这样的代码，就很容易出现内存泄漏问题。

因此，我们希望：

能不能创建动态对象之后，让 C++ 自动帮我们释放内存，而不需要每次手动写 delete？

这就是智能指针要解决的问题。

*/

/*
#include <iostream>
#include <memory>      引入智能指针的头文件

int main()
{
    std::unique_ptr<int> p = std::make_unique<int>(10);
    创建一个动态整数对象，值为 10。创建一个 unique_ptr 对象 p。让 p 负责管理这个整数对象。main 函数结束，
    栈上的局部对象 p 生命周期到期，自动调用 ~unique_ptr() 析构函数，将堆上的 10 安全释放 暂时理解为他可以自动释放


    std::cout << *p << '\n';

    return 0;
}

unique_ptr 最重要的特点是：一个动态对象只能由一个 unique_ptr 独占管理

std::unique_ptr<int> p = std::make_unique<int>(10);//此时申请的这个动态对象由p唯一管理, 不可以也让q也管理这个动态对象
std::unique_ptr<int> q = std::move(p);//把管理权移交给q 此时q管理这个动态对象 p为空指针

*/

/*
std::shared_ptr（共享智能指针）


int main()
{
    std::shared_ptr<int> p = std::make_shared<int>(100);

    std::cout << p.use_count() << '\n';  // 1

    std::shared_ptr<int> q = p;

    std::cout << p.use_count() << '\n';  // 2

    *q = 200;

    std::cout << *p << '\n';             // 200

    p.reset();

    std::cout << q.use_count() << '\n';  // 1

    q.reset();  // 最后一个所有者放弃所有权，对象被销毁

    return 0;
}
```

解释：

1. std::make_shared<int>(100)：创建一个值为 100 的动态整数对象。
2. std::shared_ptr<int> p：定义共享智能指针 p，拥有该对象。
3. std::shared_ptr<int> q = p：复制共享所有权，p 和 q 共同管理同一个对象，引用计数变为 2。
4. use_count()：查看当前强引用计数。
5. *q = 200：通过 q 修改对象，p 也能看到修改结果，因为它们管理的是同一个对象。
6. reset()：当前智能指针放弃所有权，引用计数减 1。

核心： 多个 shared_ptr 可以共同拥有同一个动态对象。当最后一个 shared_ptr 放弃所有权时，对象自动销毁。
*/


/*
std::weak_ptr（弱引用智能指针）


int main()
{
    std::shared_ptr<int> p = std::make_shared<int>(100);

    std::weak_ptr<int> w = p;

    std::cout << p.use_count() << '\n';  // 1

    std::shared_ptr<int> q = w.lock();

    if (q != nullptr)
    {
        std::cout << *q << '\n';         // 100
    }

    std::cout << p.use_count() << '\n';  // 2

    p.reset();
    q.reset();

    std::shared_ptr<int> r = w.lock();

    if (r == nullptr)
    {
        std::cout << "对象已经销毁\n";
    }

    return 0;
}
解释：

1. weak_ptr<int> w = p：w 观察 p 管理的对象，但不拥有对象，不增加强引用计数。
2. w.lock(`：尝试获取一个 shared_ptr。如果对象存在，返回有效的 shared_ptr；否则返回空指针。
3. expired()：判断对象是否已经销毁。
4. reset()：放弃当前弱引用。

核心：shared_ptr` 负责拥有对象，weak_ptr 只负责观察对象，不延长对象的生命周期。

*/

/*
#include <iostream>
#include <memory>

struct Node
{
    int data;
    std::shared_ptr<Node> next;
};//创建一个结构体Node 里面有两个成员    第一个普通 int 变量，用来保存数据  第二个一个能够管理 Node 对象的共享智能指针

int main()
{
    std::shared_ptr<Node> A = std::make_shared<Node>();//创建一个动态Node,让A管理这个Node
    std::shared_ptr<Node> B = std::make_shared<Node>();//创建一个动态Node,让B管理这个Node

    A->data = 10;//A管理的Node data为10
    B->data = 20;//B管理的Node data为20

    A->next = B;//A管理的Node next为B; 相当于这个A的next也管理 B管理的Node

    std::cout << A->next->data << '\n';//输出B管理的Node

    return 0;
}
*/

/*
#include <iostream>
#include <memory>

struct Node
{
    std::shared_ptr<Node> next;
    std::shared_ptr<Node> prev;
};            

int main()
{
    std::shared_ptr<Node> A = std::make_shared<Node>();//在heap上创建对象1, 由satck中的A管理
    std::shared_ptr<Node> B = std::make_shared<Node>();//在heap上创建对象2 由stack中的B管理

    A->next = B;//让对象1的next也管理对象2
    B->prev = A;//让对象2的prev也管理对象1
    return 0;
}
退出主函数后,位于stack中的智能指针变量 A,B销毁,但此时
对象1仍被对象2的prev 拥有, 对象2仍被对象1的next拥有(对象2的prev,对象1的next都是位于heap上的 他们在退出主程序后不会自动销毁),
于是对象1,对象2的计数为1 ,二者不会自动销毁 于是对象1,2一直存在于heap之中

*/

/*
#include <iostream>
#include <memory>

struct Node
{
    std::shared_ptr<Node> next;
    std::weak_ptr<Node> prev;
};

int main()
{
    
    std::shared_ptr<Node> A= std::make_shared<Node>();
    std::shared_ptr<Node> B = std::make_shared<Node>();
    A->next = B;
    B->prev = A;
    return 0;
}

*/
