#include "FamilyMember.h"
#include <limits>

void FamilyMember::clearChildren() {
    delete[] children;
    children = nullptr;
    childrenCount = 0;
}

void FamilyMember::copyChildren(const std::string* src, int count) {
    if (count > 0 && src != nullptr) {
        childrenCount = count;
        children = new std::string[childrenCount];
        for (int i = 0; i < childrenCount; ++i) {
            children[i] = src[i];
        }
    } else {
        children = nullptr;
        childrenCount = 0;
    }
}

FamilyMember::FamilyMember() : Base(), fullName("Неизвестно"), parents("Нет данных"),
    spouse("Нет"), children(nullptr), childrenCount(0), birthDate("01.01.1900"),
    deathDate("Жив(а)"), age(0) {
    std::cout << "[LOG] Вызван конструктор по умолчанию FamilyMember\n";
}

FamilyMember::FamilyMember(const std::string& name, const std::string& parents, const std::string& spouse,
                           const std::string* childrenArr, int count, const std::string& bDate,
                           const std::string& dDate, int age) : Base(), children(nullptr), childrenCount(0) {
    std::cout << "[LOG] Вызван конструктор с параметрами FamilyMember\n";
    setFullName(name);
    setParents(parents);
    setSpouse(spouse);
    setChildren(childrenArr, count);
    setBirthDate(bDate);
    setDeathDate(dDate);
    setAge(age);
}

FamilyMember::FamilyMember(const FamilyMember& other) : Base(other), children(nullptr), childrenCount(0) {
    std::cout << "[LOG] Вызван конструктор копирования FamilyMember\n";
    fullName = other.fullName;
    parents = other.parents;
    spouse = other.spouse;
    birthDate = other.birthDate;
    deathDate = other.deathDate;
    age = other.age;
    copyChildren(other.children, other.childrenCount);
}

FamilyMember::~FamilyMember() {
    std::cout << "[LOG] Вызван деструктор FamilyMember (" << fullName << ")\n";
    clearChildren();
}

FamilyMember& FamilyMember::operator=(const FamilyMember& other) {
    if (this != &other) {
        clearChildren();
        fullName = other.fullName;
        parents = other.parents;
        spouse = other.spouse;
        birthDate = other.birthDate;
        deathDate = other.deathDate;
        age = other.age;
        copyChildren(other.children, other.childrenCount);
    }
    return *this;
}

void FamilyMember::setFullName(const std::string& val) {
    if (val.empty()) throw CustomException("Ошибка: ФИО не может быть пустым!");
    fullName = val;
}

void FamilyMember::setChildren(const std::string* arr, int count) {
    if (count < 0) throw CustomException("Ошибка: количество детей не может быть отрицательным!");
    clearChildren();
    copyChildren(arr, count);
}

void FamilyMember::setBirthDate(const std::string& val) {
    if (val.empty()) throw CustomException("Ошибка: дата рождения обязательна!");
    birthDate = val;
}

void FamilyMember::setAge(int val) {
    if (val < 0 || val > 150) throw CustomException("Ошибка: некорректный возраст (допустимо 0-150)!");
    age = val;
}

void FamilyMember::print(std::ostream& out) const {
    out << "ФИО: " << fullName << "\n"
        << "  Родители: " << parents << "\n"
        << "  Супруг(а): " << spouse << "\n"
        << "  Дети (" << childrenCount << "): ";
    if (childrenCount == 0) {
        out << "нет";
    } else {
        for (int i = 0; i < childrenCount; ++i) {
            out << children[i] << (i < childrenCount - 1 ? ", " : "");
        }
    }
    out << "\n  Дата рождения: " << birthDate
        << " | Дата смерти: " << deathDate
        << " | Возраст: " << age << "\n";
}

void FamilyMember::input(std::istream& in) {
    std::string tempStr;
    int tempInt;

    std::cout << "Введите ФИО: ";
    std::getline(in >> std::ws, tempStr);
    setFullName(tempStr);

    std::cout << "Введите данные о родителях: ";
    std::getline(in, parents);

    std::cout << "Введите ФИО супруга(и) (или 'Нет'): ";
    std::getline(in, spouse);

    std::cout << "Введите количество детей: ";
    if (!(in >> tempInt) || tempInt < 0) {
        in.clear();
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw CustomException("Ошибка ввода количества детей!");
    }
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    clearChildren();
    if (tempInt > 0) {
        childrenCount = tempInt;
        children = new std::string[childrenCount];
        for (int i = 0; i < childrenCount; ++i) {
            std::cout << "  ФИО ребенка #" << (i + 1) << ": ";
            std::getline(in, children[i]);
        }
    }

    std::cout << "Введите дату рождения (ДД.ММ.ГГГГ): ";
    std::getline(in, tempStr);
    setBirthDate(tempStr);

    std::cout << "Введите дату смерти (или 'Нет' / 'Жив'): ";
    std::getline(in, deathDate);

    std::cout << "Введите возраст: ";
    if (!(in >> tempInt)) {
        in.clear();
        in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw CustomException("Ошибка: возраст должен быть числом!");
    }
    setAge(tempInt);
}

void FamilyMember::edit() {
    int choice;
    std::cout << "\nЧто изменить?\n"
              << "1. ФИО\n2. Родители\n3. Супруг(а)\n4. Дети\n"
              << "5. Дата рождения\n6. Дата смерти\n7. Возраст\nВыбор: ";
    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw CustomException("Некорректный выбор пункта меню!");
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::string strVal;
    int intVal;
    switch (choice) {
        case 1: std::cout << "Новое ФИО: "; std::getline(std::cin, strVal); setFullName(strVal); break;
        case 2: std::cout << "Новые родители: "; std::getline(std::cin, parents); break;
        case 3: std::cout << "Новый супруг(а): "; std::getline(std::cin, spouse); break;
        case 4: {
            std::cout << "Новое количество детей: ";
            std::cin >> intVal;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (intVal < 0) throw CustomException("Количество не может быть < 0!");
            std::string* arr = (intVal > 0) ? new std::string[intVal] : nullptr;
            for (int i = 0; i < intVal; ++i) {
                std::cout << "Ребенок #" << (i + 1) << ": ";
                std::getline(std::cin, arr[i]);
            }
            setChildren(arr, intVal);
            delete[] arr;
            break;
        }
        case 5: std::cout << "Новая дата рождения: "; std::getline(std::cin, strVal); setBirthDate(strVal); break;
        case 6: std::cout << "Новая дата смерти: "; std::getline(std::cin, deathDate); break;
        case 7: std::cout << "Новый возраст: "; std::cin >> intVal; setAge(intVal); break;
        default: throw CustomException("Неверный номер поля!");
    }
}

void FamilyMember::saveToFile(std::ofstream& out) const {
    out << fullName << "\n"
        << parents << "\n"
        << spouse << "\n"
        << childrenCount << "\n";
    for (int i = 0; i < childrenCount; ++i) {
        out << children[i] << "\n";
    }
    out << birthDate << "\n"
        << deathDate << "\n"
        << age << "\n";
}

void FamilyMember::loadFromFile(std::ifstream& in) {
    clearChildren();
    std::getline(in, fullName);
    std::getline(in, parents);
    std::getline(in, spouse);
    
    int count = 0;
    in >> count;
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    if (count > 0) {
        childrenCount = count;
        children = new std::string[childrenCount];
        for (int i = 0; i < childrenCount; ++i) {
            std::getline(in, children[i]);
        }
    }
    std::getline(in, birthDate);
    std::getline(in, deathDate);
    in >> age;
    in.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

Base* FamilyMember::clone() const {
    return new FamilyMember(*this);
}

std::ostream& operator<<(std::ostream& out, const FamilyMember& member) {
    member.print(out);
    return out;
}

std::istream& operator>>(std::istream& in, FamilyMember& member) {
    member.input(in);
    return in;
}
