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
std::vector<int> printFilteredGoods(const std::vector<Good>& Goods, const std::string& category, const std::string& gender, const std::vector<std::string>& sizes) {
    std::system("cls");
    std::vector<int> filteredIndices;

    int number = 0;
    for (int i = 0; i < Goods.size(); i++) {
        // если товара нет в наличии - пропускаем его
        if (Goods[i].itemCount <= 0) {
            continue;
        }

        if (Goods[i].itemCategory != category || Goods[i].itemPol != gender) {
            continue;
        }

        bool isSizeOk = false;
        for (int j = 0; j < sizes.size(); j++) {
            if (Goods[i].itemSize == sizes[j]) {
                isSizeOk = true;
                break;
            }
        }

        if (isSizeOk) {
            number++;
            filteredIndices.push_back(i); // сохраняем реальный индекс товара
            std::cout << number << ". " << Goods[i].itemName
                << " | Размер: " << Goods[i].itemSize
                << " | Цена: " << Goods[i].itemPrice << " руб."
                << " | В наличии: " << Goods[i].itemCount << " шт." << std::endl;
        }
    }

    return filteredIndices;
}

// вложенное подменю (главное меню и категории)
void SubMenuCategories(std::vector<Good>& Goods, std::vector<Good>& Cart) {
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
        bool buying = true;
        while (buying) {
            std::vector<int> filteredIndices = printFilteredGoods(Goods, category, gender, sizes);

            if (filteredIndices.empty()) {
                std::cout << "Подходящих товаров в наличии не осталось." << std::endl;
                std::cout << "\nНажмите любую клавишу для возврата";
                _getch();
                break;
            }

            // запросить у пользователя номер товара
            int itemNum = 0;
            std::cout << "\nВведите номер товара для добавления в корзину (0 - отмена): ";
            std::cin >> itemNum;
            std::cin.ignore(); // очищаем буфер, чтобы std::getline в askSizes не сломался позже

            if (itemNum == 0) {
                break;
            }
            if (itemNum < 1 || itemNum > filteredIndices.size()) {
                std::cout << "Неверный номер товара! Нажмите любую клавишу...";
                _getch();
                continue;
            }

            // уменьшаем количество на складе и добавляем в корзину
            int realIndex = filteredIndices[itemNum - 1];
            Goods[realIndex].itemCount--;
            Cart.push_back(Goods[realIndex]);

            // вывод сообщения о добавлении
            std::cout << "\nТОВАР " << Goods[realIndex].itemName << " ДОБАВЛЕН В КОРЗИНУ!" << std::endl;
            std::cout << "Нажмите любую клавишу...";
            _getch();

            // продолжить покупку или перейти к оплате
            std::vector<std::string> nextActions = {
                "Продолжить покупку",
                "Перейти к оплате (в корзину)"
            };
            int action = showMenu(nextActions, "ЧТО ДЕЛАЕМ ДАЛЬШЕ?");

            if (action == 1) {
                basket(Cart);
                buying = false;
            }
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

void basket(std::vector<Good>& Cart) {
    std::system("cls");

    if (Cart.empty()) {
        std::cout << "Корзина\nВаша корзина пуста" << std::endl;
        std::cout << "\nНажмите любую клавишу для возврата";
        _getch();
        return;
    }
    
    std::string cartInfo = "Корзина\n\n";
    double total = 0;

    for (int i = 0; i < Cart.size(); i++) {
        cartInfo += std::to_string(i + 1) + ". " + Cart[i].itemName
            + " | Размер: " + Cart[i].itemSize
            + " | Цена: " + std::to_string((int)Cart[i].itemPrice) + " руб.\n";
        total += Cart[i].itemPrice;
    }
    cartInfo += "\nИтого к оплате: " + std::to_string((int)total) + " руб.\n";

    std::vector<std::string> cartActions = {
        "Подтвердить покупку",
        "Вернуться в меню"
    };

    int choice = showMenu(cartActions, cartInfo);

    if (choice == 0) {
        std::system("cls");
        std::string name;
        std::cout << "Введите ваше имя для оформления заказа: "; std::getline(std::cin, name);
        std::cout << "Покупка успешно оформлена! Спасибо за заказ, " << name << std::endl;
        Cart.clear(); // очищаем корзину после оплаты
        std::cout << "\nНажмите любую клавишу для возврата";
        _getch();
    }
}

void showUserPurchases(const std::string& filename) {

    std::string targetUser;
    std::cout << "Введите имя пользователя: ";
    std::getline(std::cin, targetUser);

    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Ошибка: не удалось открыть файл " << filename << "\n";
        return;
    }

    std::vector<Good> userPurchases;
    std::string line;

    // Читаем файл построчно: пользователь/товар/размер/стоимость
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        size_t pos1 = line.find('/');
        size_t pos2 = line.find('/', pos1 + 1);
        size_t pos3 = line.find('/', pos2 + 1);

        if (pos1 != std::string::npos && pos2 != std::string::npos && pos3 != std::string::npos) {
            std::string user = line.substr(0, pos1);

            if (user == targetUser) {
                Good temp{};
                temp.itemName = line.substr(pos1 + 1, pos2 - pos1 - 1);
                temp.itemSize = line.substr(pos2 + 1, pos3 - pos2 - 1);

                std::string priceStr = line.substr(pos3 + 1);
                temp.itemPrice = static_cast<float>(std::stoi(priceStr));
                temp.itemCount = 1;

                userPurchases.push_back(temp);
            }
        }
    }
    file.close();

    // Вывод результатов
    if (userPurchases.empty()) {
        std::cout << "\nПокупки для пользователя \"" << targetUser << "\" не найдены.\n";
    }
    else {
        int totalSum = 0;
        std::cout << "\nСписок покупок (" << targetUser << "):\n";

        for (size_t i = 0; i < userPurchases.size(); ++i) {
            std::cout << "Товар: " << userPurchases[i].itemName
                << " | Размер: " << userPurchases[i].itemSize
                << " | Стоимость: " << static_cast<int>(userPurchases[i].itemPrice) << " руб.\n";
            totalSum += static_cast<int>(userPurchases[i].itemPrice);
        }

        std::cout << "Общая сумма: " << totalSum << " руб.\n";
    }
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
    std::vector<Good> Cart; // корзина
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
            SubMenuCategories(Goods, Cart);
            break;
        case 2:
            std::cout << "Выбрана функция: ПОЛЬЗОВАТЕЛЬ" << std::endl;
            std::cout << "\nНажмите любую клавишу для возврата";
            _getch();
            break;
        case 3:
            basket(Cart);
            break;
        }
    }
}
