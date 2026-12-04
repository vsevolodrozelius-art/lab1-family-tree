#include "Keeper.h"
#include <fstream>

void Keeper::resize() {
    int newCap = (capacity == 0) ? 2 : capacity * 2;
    Base** newItems = new Base*[newCap];
    for (int i = 0; i < size; ++i) {
        newItems[i] = items[i];
    }
    delete[] items;
    items = newItems;
    capacity = newCap;
}

void Keeper::clear() {
    for (int i = 0; i < size; ++i) {
        delete items[i];
    }
    delete[] items;
    items = nullptr;
    size = 0;
    capacity = 0;
}

Keeper::Keeper() : items(nullptr), size(0), capacity(0) {
    std::cout << "[LOG] Вызван конструктор по умолчанию Keeper\n";
}

Keeper::Keeper(int initCapacity) : size(0) {
    std::cout << "[LOG] Вызван конструктор с параметрами Keeper\n";
    if (initCapacity <= 0) throw CustomException("Вместимость контейнера должна быть > 0!");
    capacity = initCapacity;
    items = new Base*[capacity];
}

Keeper::Keeper(const Keeper& other) : size(other.size), capacity(other.capacity) {
    std::cout << "[LOG] Вызван конструктор копирования Keeper\n";
    if (capacity > 0) {
        items = new Base*[capacity];
        for (int i = 0; i < size; ++i) {
            items[i] = other.items[i]->clone();
        }
    } else {
        items = nullptr;
    }
}

Keeper::~Keeper() {
    std::cout << "[LOG] Вызван деструктор Keeper\n";
    clear();
}

void Keeper::add(Base* item) {
    if (!item) throw CustomException("Попытка добавить пустой указатель!");
    if (size >= capacity) resize();
    items[size++] = item;
}

void Keeper::remove(int index) {
    if (index < 0 || index >= size) {
        throw CustomException("Ошибка удаления: индекс вне диапазона!");
    }
    delete items[index];
    for (int i = index; i < size - 1; ++i) {
        items[i] = items[i + 1];
    }
    --size;
}

void Keeper::printAll() const {
    if (size == 0) {
        std::cout << "Фамильное дерево пусто.\n";
        return;
    }
    std::cout << "\n=== ФАМИЛЬНОЕ ДЕРЕВО (Всего записей: " << size << ") ===\n";
    for (int i = 0; i < size; ++i) {
        std::cout << "[" << i + 1 << "] ";
        items[i]->print(std::cout);
        std::cout << "-----------------------------------------\n";
    }
}

void Keeper::editItem(int index) {
    if (index < 0 || index >= size) {
        throw CustomException("Ошибка редактирования: неверный индекс!");
    }
    items[index]->edit();
}

void Keeper::save(const std::string& filename) const {
    std::ofstream out(filename);
    if (!out.is_open()) {
        throw CustomException("Не удалось открыть файл для записи: " + filename);
    }
    out << size << "\n";
    for (int i = 0; i < size; ++i) {
        items[i]->saveToFile(out);
    }
    out.close();
    std::cout << "Данные успешно сохранены в файл " << filename << "\n";
}

void Keeper::load(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        throw CustomException("Не удалось открыть файл для чтения: " + filename);
    }
    int fileSize = 0;
    if (!(in >> fileSize) || fileSize < 0) {
        throw CustomException("Файл поврежден или имеет неверный формат!");
    }
    in.ignore(10000, '\n');

    clear();
    for (int i = 0; i < fileSize; ++i) {
        Base* member = new FamilyMember();
        member->loadFromFile(in);
        add(member);
    }
    in.close();
    std::cout << "Данные успешно загружены из файла " << filename << "\n";
}

Keeper& Keeper::operator+=(Base* item) {
    add(item);
    return *this;
}

Keeper& Keeper::operator-=(int index) {
    remove(index);
    return *this;
}

Base* Keeper::operator[](int index) const {
    if (index < 0 || index >= size) {
        throw CustomException("Индекс вышел за границы массива!");
    }
    return items[index];
}
