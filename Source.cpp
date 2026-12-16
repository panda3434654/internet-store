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
        std::string category;
        switch (choice) {

        case 0: {
            inSubMenu = false;
            continue;
        }
        case 1: {
            category = "Летний";
            break;
        }
        case 2:{
            category = "Зимний";
            break;
        }
        case 3: {
            category = "Демисезонный";
            break;
        }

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
            int realItemCount = Goods[realIndex].itemCount--;
            Cart.push_back(Goods[realIndex]);
            saveBasket();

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
        saveBasket(name, Cart);
        std::cout << "Покупка успешно оформлена! Спасибо за заказ, " << name << std::endl;
        Cart.clear(); // очищаем корзину после оплаты
        std::cout << "\nНажмите любую клавишу для возврата";
        _getch();
    }
}

void saveBasket(const std::string& username, const std::vector<Good>& Cart) 
{
    std::ofstream file("Database/basket.txt", std::ios::app); // дописываем в конец

    if (!file.is_open()) 
    {
        std::cerr << "Ошибка: не удалось открыть файл basket.txt" << std::endl;
        return;
    }

    // Собираем список покупок и цен через ';'
    std::string itemsStr;
    std::string pricesStr;
    double total = 0;

    for (size_t i = 0; i < Cart.size(); ++i) 
    {
        itemsStr += Cart[i].itemName;
        pricesStr += std::to_string(Cart[i].itemPrice);

        if (i + 1 < Cart.size()) 
        {
            itemsStr += ";";
            pricesStr += ";";
        }
        total += Cart[i].itemPrice;
    }

    // Формат: имя|покупки|стоимость каждой покупки|итого
    file << username << "|" << itemsStr << "|" << pricesStr
        << "|" << total << "\n";

    file.close();
}
void saveGoodsToFile(const std::vector<Good>& Goods, const std::string& filename) {
    std::ofstream fout(filename);
    if (!fout.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл " << filename << " для записи" << std::endl;
        return;
    }

    for (const auto& item : Goods) {
        fout << item.itemName << "|"
            << item.itemPrice << "|"
            << item.itemPol << "|"
            << item.itemSize << "|"
            << item.itemCount << "|"
            << item.itemCategory << "\n";
    }

    fout.close();
}
void userName(){
    std::string targetName;
    std::cout << "Введите имя пользователя для поиска: ";
    std::getline(std::cin >> std::ws, targetName);

    std::ifstream file("Database/basket.txt");
    if (!file.is_open())
    {
        std::cerr << "Ошибка: не удалось открыть файл basket.txt" << std::endl;
        return;
    }

    std::string line;
    bool found = false;
    int orderCount = 0;

    while (std::getline(file, line))
    {
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);

        if (p1 != std::string::npos && p2 != std::string::npos && p3 != std::string::npos)
        {
            std::string name = line.substr(0, p1);

            if (name == targetName)
            {
                found = true;
                orderCount++;

                std::string itemsStr = line.substr(p1 + 1, p2 - p1 - 1);
                std::string pricesStr = line.substr(p2 + 1, p3 - p2 - 1);
                std::string total = line.substr(p3 + 1);

                std::cout << "\n Заказ номер " << orderCount <<" - "<< name << "\n";

                // Разбираем товары и цены по разделителю ';'
                size_t itemStart = 0;
                size_t priceStart = 0;

                while (true)
                {
                    size_t itemEnd = itemsStr.find(';', itemStart);
                    size_t priceEnd = pricesStr.find(';', priceStart);

                    std::string item = itemsStr.substr(itemStart, itemEnd - itemStart);
                    std::string price = pricesStr.substr(priceStart, priceEnd - priceStart);

                    // Убираем дробную часть ".000000", если она есть
                    size_t dotPos = price.find('.');
                    if (dotPos != std::string::npos)
                    {
                        price = price.substr(0, dotPos);
                    }

                    std::cout << " - " << item << ": " << price << " руб.\n";

                    if (itemEnd == std::string::npos || priceEnd == std::string::npos)
                        break;

                    itemStart = itemEnd + 1;
                    priceStart = priceEnd + 1;
                }

                std::cout << "Итого по заказу: " << total << " руб.\n";
            }
        }
    }

    if (!found)
    {
        std::cout << "Заказы для пользователя \"" << targetName << "\" не найдены.\n";
        std::cout << "\nНажмите любую клавишу для возврата в меню...";
        _getch();
    }

    file.close();

    std::cout << "\nНажмите любую клавишу для возврата в меню...";
    _getch();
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
            saveGoodsToFile(Goods, "Database/maindata.txt");
            run = false;
            std::cout << "Completed" << std::endl;
            break;
        case 1:
            SubMenuCategories(Goods, Cart);
            break;
        case 2:
            userName();
            break;
        case 3:
            basket(Cart);
            break;
        }
    }
}
