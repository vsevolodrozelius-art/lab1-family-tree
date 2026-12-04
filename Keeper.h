#pragma once
#include "Base.h"
#include "FamilyMember.h"
#include "CustomException.h"
#include <string>

class Keeper {
private:
    Base** items;
    int size;
    int capacity;

    void resize();
    void clear();

public:
    Keeper();
    explicit Keeper(int initCapacity);
    Keeper(const Keeper& other);
    ~Keeper();

    int getSize() const { return size; }

    void add(Base* item);
    void remove(int index);
    void printAll() const;
    void editItem(int index);

    void save(const std::string& filename) const;
    void load(const std::string& filename);

    // Перегрузка операторов
    Keeper& operator+=(Base* item);
    Keeper& operator-=(int index);
    Base* operator[](int index) const;
};
