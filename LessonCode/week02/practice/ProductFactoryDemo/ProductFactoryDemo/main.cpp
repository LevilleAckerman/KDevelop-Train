#include <iostream>
#include <memory>
#include "KxProduct.h"
#include "ProductFactory.h"

// 自动类型推导示例函数
void autoTypeDeductionDemo() {
    std::cout << "\n=== 自动类型推导示例 ===" << std::endl;

    // auto 关键字自动推导类型
    auto mouse = KxProductMouse();  // 推导为 KxProductMouse
    auto keyboard = KxProductKeyBoard();  // 推导为 KxProductKeyBoard

    std::cout << "auto 推导鼠标类型: ";
    mouse.showProduct();

    std::cout << "auto 推导键盘类型: ";
    keyboard.showProduct();

    // decltype 类型推导
    decltype(mouse) anotherMouse;  // 推导为 KxProductMouse
    std::cout << "decltype 推导类型: ";
    anotherMouse.showProduct();

    // auto 与智能指针结合
    auto smartMouse = std::make_unique<KxProductMouse>();
    std::cout << "智能指针auto推导: ";
    smartMouse->showProduct();
}

int main() {
    ProductFactory factory;

    // 创建鼠标产品
    std::cout << "=== 工厂模式示例 ===" << std::endl;
    KxProduct* product1 = factory.CreateProduct(ProductID::MouseProduce);
    if (product1) {
        product1->showProduct();
        delete product1;
    }

    // 创建键盘产品
    KxProduct* product2 = factory.CreateProduct(ProductID::KeyBoardProduce);
    if (product2) {
        product2->showProduct();
        delete product2;
    }

    // 演示自动类型推导
    autoTypeDeductionDemo();

    return 0;
}