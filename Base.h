#pragma once
#include <iostream>
#include <fstream>

class Base {
public:
    Base();
    Base(const Base& other);
    virtual ~Base();

    virtual void print(std::ostream& out) const = 0;
    virtual void input(std::istream& in) = 0;
    virtual void edit() = 0;
    virtual void saveToFile(std::ofstream& out) const = 0;
    virtual void loadFromFile(std::ifstream& in) = 0;
    virtual Base* clone() const = 0;
};
