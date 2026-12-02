#pragma once
#include "Base.h"
#include "CustomException.h"
#include <string>

class FamilyMember : public Base {
private:
    std::string fullName;
    std::string parents;
    std::string spouse;
    std::string* children;
    int childrenCount;
    std::string birthDate;
    std::string deathDate;
    int age;

    void clearChildren();
    void copyChildren(const std::string* src, int count);

public:
    FamilyMember();
    FamilyMember(const std::string& name, const std::string& parents, const std::string& spouse,
                 const std::string* childrenArr, int count, const std::string& bDate,
                 const std::string& dDate, int age);
    FamilyMember(const FamilyMember& other);
    ~FamilyMember() override;

    FamilyMember& operator=(const FamilyMember& other);

    // Getters & Setters
    std::string getFullName() const { return fullName; }
    void setFullName(const std::string& val);

    std::string getParents() const { return parents; }
    void setParents(const std::string& val) { parents = val; }

    std::string getSpouse() const { return spouse; }
    void setSpouse(const std::string& val) { spouse = val; }

    int getChildrenCount() const { return childrenCount; }
    void setChildren(const std::string* arr, int count);

    std::string getBirthDate() const { return birthDate; }
    void setBirthDate(const std::string& val);

    std::string getDeathDate() const { return deathDate; }
    void setDeathDate(const std::string& val) { deathDate = val; }

    int getAge() const { return age; }
    void setAge(int val);

    // Переопределение виртуальных методов
    void print(std::ostream& out) const override;
    void input(std::istream& in) override;
    void edit() override;
    void saveToFile(std::ofstream& out) const override;
    void loadFromFile(std::ifstream& in) override;
    Base* clone() const override;

    // Перегрузка операторов ввода/вывода
    friend std::ostream& operator<<(std::ostream& out, const FamilyMember& member);
    friend std::istream& operator>>(std::istream& in, FamilyMember& member);
};
