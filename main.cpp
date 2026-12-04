#include <iostream>
#include <windows.h>
#include <limits>
#include "Keeper.h"
#include "FamilyMember.h"
#include "CustomException.h"

void showMenu() {
    std::cout << "\n--- МЕНЮ: ФАМИЛЬНОЕ ДЕРЕВО ---\n"
              << "1. Добавить члена семьи\n"
              << "2. Удалить члена семьи\n"
              << "3. Показать всех членов семьи\n"
              << "4. Редактировать данные члена семьи\n"
              << "5. Сохранить дерево в файл\n"
              << "6. Загрузить дерево из файла\n"
              << "7. Проверить конструктор копирования\n"
              << "0. Выход\n"
              << "Выберите действие: ";
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    ;
    Keeper familyTree;
    int choice = -1;

    while (choice != 0) {
        showMenu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка: введите целое число!\n";
            continue;
        }

        try {
            switch (choice) {
                case 1: {
                    FamilyMember* member = new FamilyMember();
                    std::cin >> *member;
                    familyTree += member; // Использование перегруженного +=
                    std::cout << "Запись добавлена!\n";
                    break;
                }
                case 2: {
                    familyTree.printAll();
                    if (familyTree.getSize() > 0) {
                        int idx;
                        std::cout << "Введите номер записи для удаления: ";
                        std::cin >> idx;
                        familyTree -= (idx - 1); // Использование перегруженного -=
                        std::cout << "Запись удалена!\n";
                    }
                    break;
                }
                case 3:
                    familyTree.printAll();
                    break;
                case 4: {
                    familyTree.printAll();
                    if (familyTree.getSize() > 0) {
                        int idx;
                        std::cout << "Введите номер записи для редактирования: ";
                        std::cin >> idx;
                        familyTree.editItem(idx - 1);
                        std::cout << "Данные обновлены!\n";
                    }
                    break;
                }
                case 5: {
                    std::string filename;
                    std::cout << "Введите имя файла для сохранения (например, tree.txt): ";
                    std::cin >> filename;
                    familyTree.save(filename);
                    break;
                }
                case 6: {
                    std::string filename;
                    std::cout << "Введите имя файла для загрузки: ";
                    std::cin >> filename;
                    familyTree.load(filename);
                    break;
                }
                case 7: {
                    std::cout << "Создание копии дерева...\n";
                    Keeper copyTree(familyTree);
                    copyTree.printAll();
                    std::cout << "Выход из области видимости копии (вызов деструкторов)...\n";
                    break;
                }
                case 0:
                    std::cout << "Завершение работы...\n";
                    break;
                default:
                    std::cout << "Неизвестная команда!\n";
            }
        } catch (const CustomException& ex) {
            std::cerr << "\n[ИСКЛЮЧЕНИЕ]: " << ex.what() << "\n";
        } catch (...) {
            std::cerr << "\n[КРИТИЧЕСКАЯ ОШИБКА]: Неизвестное исключение!\n";
        }
    }

    return 0;
}
