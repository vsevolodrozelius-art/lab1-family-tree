#include "Base.h"

Base::Base() {
    std::cout << "[LOG] Вызван конструктор по умолчанию Base\n";
}

Base::Base(const Base& other) {
    std::cout << "[LOG] Вызван конструктор копирования Base\n";
}

Base::~Base() {
    std::cout << "[LOG] Вызван деструктор Base\n";
}
