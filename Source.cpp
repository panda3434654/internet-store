// в этом файле вы прописываете сами функции

#include "Header.h"
HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);

void GoToXY(short x, short y) {
    SetConsoleCursorPosition(hStdOut, { x, y });
}

// универсальная функция отрисовки и выбора пункта меню
int showMenu(const std::vector<std::string>& items, const std::string& title) {
    int menu_color = 0b00001100, bkColor = 0b00010000;
    int active = 0;
    int count = items.size();

    std::system("cls");
    while (true) {
        GoToXY(0, 0);
        if (!title.empty()) {
            std::cout << title << std::endl;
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
            if (point == 72) { // стрелка вверх
                active = (active - 1 + count) % count;
            }
            else if (point == 80) { // стрелка вниз
                active = (active + 1) % count;
            }
        }
        else if (point == 13) { // клавиша Enter
            return active;
        }
    }
}

// функция запроса пола
std::string askGender() {
    std::vector<std::string> genders = {
        "Мужской",
        "Женский",
        "Унисекс"
    };
    int choice = showMenu(genders, "ВЫБЕРИТЕ ПОЛ");
    return genders[choice];
}

// функция ввода размеров строкой (например: M, XS, S)
std::vector<std::string> askSizes() {
    std::vector<std::string> allSizes = { "XS", "S", "M", "L", "XL", "XXL" };
    std::vector<std::string> result;

    std::system("cls");
    std::cout << "Доступные размеры: XS, S, M, L, XL, XXL" << std::endl;
    std::cout << "Введите нужные размеры через запятую или пробел (например: M, XS, S)" << std::endl;
    std::cout << "(Или просто нажмите Enter, чтобы выбрать все размеры): ";

    std::string input;
    std::getline(std::cin, input);

    // если пользователь ничего не ввел и нажал Enter — возвращаем все размеры
    if (input.empty()) {
        return allSizes;
    }

    std::string current = "";
    for (int i = 0; i <= input.size(); i++) {
        if (i == input.size() || input[i] == ',' || input[i] == ' ') {
            if (!current.empty()) {
                for (int j = 0; j < current.size(); j++) {
                    current[j] = toupper(current[j]);
                }

                // проверяем, есть ли такой размер в списке доступных
                for (int j = 0; j < allSizes.size(); j++) {
                    if (current == allSizes[j]) {
                        result.push_back(current);
                        break;
                    }
                }
                current = "";
            }
        }
        else {
            current += input[i];
        }
    }

    // если ввели некорректный текст и ни один размер не подошел то выбираем все размеры
    if (result.empty()) {
        return allSizes;
    }

    return result;
}


// функция вывода товаров, подходящих по фильтру (выводим только если есть в наличии)
void printFilteredGoods(const std::vector<Good>& Goods, const std::string& category, const std::string& gender, const std::vector<std::string>& sizes) {
    std::system("cls");

    int number = 0;
    for (int i = 0; i < Goods.size(); i++) {
        // если товара нет в наличии - пропускаем его
        if (Goods[i].itemCount <= 0) {
            continue;
        }

        // проверяем категорию и пол
        if (Goods[i].itemCategory != category || Goods[i].itemPol != gender) {
            continue;
        }

        // проверяем обычным циклом, подходит ли размер товара под выбранные размеры
        bool isSizeOk = false;
        for (int j = 0; j < sizes.size(); j++) {
            if (Goods[i].itemSize == sizes[j]) {
                isSizeOk = true;
                break;
            }
        }

        if (isSizeOk) {
            number++;
            std::cout << number << ". " << Goods[i].itemName
                << " | Размер: " << Goods[i].itemSize
                << " | Цена: " << Goods[i].itemPrice << " руб." << std::endl;
        }
    }
}

// вложенное подменю (главное меню и категории)
void SubMenuCategories(const std::vector<Good>& Goods) {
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

        if (choice == 0) {
            inSubMenu = false;
            continue;
        }

        std::string category;
        if (choice == 1) {
            category = "Летний";
        }
        else if (choice == 2) {
            category = "Зимний";
        }
        else if (choice == 3) {
            category = "Демисезонный";
        }

        // запрашиваем пол и размеры, затем выводим товары
        std::string gender = askGender();
        std::vector<std::string> sizes = askSizes();
        printFilteredGoods(Goods, category, gender, sizes);

        std::cout << "\nНажмите любую клавишу для возврата";
        _getch();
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
            SubMenuCategories(Goods);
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
