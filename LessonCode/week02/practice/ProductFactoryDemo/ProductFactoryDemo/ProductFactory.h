#ifndef PRODUCTFACTORY_H
#define PRODUCTFACTORY_H

#include "KxProduct.h"

class ProductFactory {
public:
    KxProduct* CreateProduct(ProductID id) {
        switch (id) {
        case ProductID::MouseProduce:
            return new KxProductMouse();
        case ProductID::KeyBoardProduce:
            return new KxProductKeyBoard();
        default:
            return nullptr;
        }
    }
};

#endif // PRODUCTFACTORY_H