//в этом файле вы прописываете сами функции

#include "Header.h"
HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);

void GoToXY(short x, short y) {
    SetConsoleCursorPosition(hStdOut, { x, y });
}


// Универсальная функция отрисовки и выбора пункта меню
int showMenu(const std::vector<std::string>& items, const std::string& title ) {
    int menu_color = 0b00001100, bkColor = 0b00010000;
    int active = 0;
    int count = items.size();

    std::system("cls");
    while (true) {
        GoToXY(0, 0);
        if (!title.empty()) {
            std::cout << "=== " << title << " ===" << std::endl;
        }

        for (int i = 0; i < count; i++) {
            if (i == active) {
                SetConsoleTextAttribute(hStdOut, bkColor | menu_color);
                std::cout << " > " << items[i] << "   " << std::endl;
                SetConsoleTextAttribute(hStdOut, 0x07);
            }
            else {
                std::cout << "   " << items[i] << "   " << std::endl;
            }
        }

        int point = _getch();
        if (point == 0 || point == 224) {
            point = _getch();
            if (point == 72) { // Стрелка вверх
                active = (active - 1 + count) % count;
            }
            else if (point == 80) { // Стрелка вниз
                active = (active + 1) % count;
            }
        }
        else if (point == 13) { // Клавиша Enter
            return active;
        }
    }
}

// Вложенное подменю Главное меню/Категории
void SubMenuCategories() {
    std::vector<std::string> subItems = {
        "Назад в главное меню",
        "ЛЕТНЯЯ ОДЕЖДА",
        "ЗИМНЯЯ ОДЕЖДА",
        "ДЕМИСЕЗОННАЯ ОДЕЖДА"
    };
    bool inSubMenu = true;

    while (inSubMenu) {
        int choice = showMenu(subItems, "КАТАЛОГ ТОВАРОВ");
        std::system("cls");

        switch (choice) {
        case 0:
            inSubMenu = false;
            break;
        case 1:
            std::cout << "ЛЕТНЯЯ ОДЕЖДА\n" << std::endl;


            std::cout << "\nНажмите любую клавишу для возврата";
            _getch();
            break;
        case 2:
            std::cout << "ЗИМНЯЯ ОДЕЖДА\n" << std::endl;

            std::cout << "\nНажмите любую клавишу для возврата";
            _getch();
            break;
        case 3:
            std::cout << "ДЕМИСЕЗОННАЯ ОДЕЖДА\n" << std::endl;

            std::cout << "\nНажмите любую клавишу для возврата";
            _getch();
            break;
        }
    }
}

void Goodsfromfile(std::vector<Good>& Goods, const std::string& filename) {
    std::ifstream fin;
    fin.open(filename);
    std::string item;
    Good oneItem;
   
    while (std::getline(fin, item)) {
        size_t n = item.find("|");
        if (n != std::string::npos) {
            oneItem.itemName = item.substr(0, n);
            item.erase(0, n + 1);

            n = item.find("|");
            oneItem.itemPrice = std::stod(item.substr(0, n));
            item.erase(0, n + 1);

            n = item.find("|");
            oneItem.itemPol = item.substr(0, n);
            item.erase(0, n + 1);

            n = item.find("|");
            oneItem.itemSize = item.substr(0, n);
            item.erase(0, n + 1);

            n = item.find("|");
            oneItem.itemCount = std::stoi(item.substr(0, n));
            item.erase(0, n + 1);

            n = item.find("|");
            oneItem.itemCategory = item.substr(0, n);

            Goods.push_back(oneItem);
        }
    }
    fin.close();
    std::cout << "Записан в вектор" << std::endl;
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    std::vector<std::string> mainItems = {
        "EXIT",
        "КАТАЛОГ ТОВАРОВ",
        "ПОЛЬЗОВАТЕЛЬ",
        "КОРЗИНА"
    };

    std::vector<Good> Goods; // вектор с товарами, его заполнить из файла maindata.txt
    Goodsfromfile(Goods, "Database/maindata.txt");
    bool run = true;

    while (run) {
        int active = showMenu(mainItems, "ГЛАВНОЕ МЕНЮ ");
        std::system("cls");

        switch (active) {
        case 0:
            run = false;
            std::cout << "Completed" << std::endl;
            break;
        case 1:
            SubMenuCategories();

            break;
        case 2: {
            std::cout << "Выбрана функция: ПОЛЬЗОВАТЕЛЬ" << std::endl;

            std::cout << "\nНажмите любую клавишу для возврата";
            _getch();
            break;
        }

        case 3:
            std::cout << "Выбрана функция: КОРЗИН" << std::endl;
            std::cout << "\nНажмите любую клавишу для возврата";
            _getch();
            break;
        }
    }

    return 0;
}