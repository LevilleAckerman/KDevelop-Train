C++中的工厂设计模式以及自动类型推导功能。

使用抽象工厂根据产品ID创建不同的产品对象
展示auto和decltype关键字的使用
通过抽象基类和虚函数实现运行时多态

## 类结构
- `KxProduct`: 抽象产品基类
- `KxProductMouse`: 具体鼠标产品类
- `KxProductKeyBoard`: 具体键盘产品类  
- `ProductFactory`: 产品工厂类

## 编译运行
```bash
mkdir build && cd build
cmake ..
make
./ProductFactoryDemo