#ifndef KXPRODUCT_H
#define KXPRODUCT_H

enum class ProductID : int
{
    MouseProduce = 1,
    KeyBoardProduce = 2
};

class KxProduct {
public:
    virtual ~KxProduct() = default;
    virtual void showProduct() = 0;
};

class KxProductMouse : public KxProduct {
public:
    void showProduct() override {
        std::cout << "create Mouse Product" << std::endl;
    }
};

class KxProductKeyBoard : public KxProduct {
public:
    void showProduct() override {
        std::cout << "create keyBoard Product" << std::endl;
    }
};

#endif // KXPRODUCT_H