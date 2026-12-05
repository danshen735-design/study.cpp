# C++ 学习笔记与代码记录 (`study.cpp`)

记录从基础语法过渡到现代 C++（Modern C++）的日常练习代码与核心知识点总结。

## 📚 学习目录

| 进度 | 代码文件 | 核心主题 | 关键知识点笔记 |
| :--- | :--- | :--- | :--- |
| **01** | [01_pointer.cpp](01_pointer.cpp) | 指针基础与函数指针 | 内存地址、解引用、回调机制 |
| **02** | [02_Dynamic array.cpp](02_Dynamic%20array.cpp) | 动态数组与标准容器 | 告别裸 `new[]`/`delete[]`，使用 `std::vector` 与 `<algorithm>` |
| **03** | [03_Smart Pointer.cpp](03_Smart%20Pointer.cpp) | 智能指针与 RAII | `unique_ptr` 独占、`shared_ptr` 共享、`weak_ptr` 解决循环引用死锁 |
| **04** | [04_constructor.cpp](04_constructor.cpp) | 结构体与构造函数 | 默认构造、带参构造、初始化列表、函数重载与对象生命周期 |

---

## 💡 核心编码规范备忘

1. **内存管理**：默认使用 `std::make_unique`，需要多处共享所有权时使用 `std::make_shared`，双向引用使用 `std::weak_ptr` 打破循环。
2. **容器选择**：动态数组优先使用 `std::vector`，安全访问使用 `.at()`，遍历与查找优先调用 `<algorithm>` 标准库算法。
3. **类型定义**：纯数据集合使用 `struct`（默认 `public`），需要封装保护内部状态的实体使用 `class`（默认 `private`）。
4. **对象初始化**：优先使用构造函数的**成员初始化列表**赋初值。

---

## 🛠️ 开发环境

* **IDE**: Visual Studio (Windows)
* **标准**: C++17 / C++20
