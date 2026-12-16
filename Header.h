#pragma once
// в этом файле вы пишите(объявляете) названия созданных функций (пример: int Average(int a,int b);), в коментариях прописываете что они делают
// также добавляете другие библиотеки, если надо
#include <iostream>
#include <fstream>
#include <conio.h>
#include <Windows.h>
#include <vector>
#include <string>

struct Good {
	float itemPrice;
	int itemCount;
	std::string itemName;
	std::string itemPol;
	std::string itemSize;
	std::string itemCategory;
}; // структура базового товара

int showMenu(const std::vector<std::string>& items, const std::string& title = ""); //  меню передаются вектор пунктов меню и заголовок

void SubMenuCategories(std::vector<Good>& Goods, std::vector<Good>& Cart); // главное меню/категория  категория товаров первый пункт меню

std::string askGender(); // запрос пола у пользователя

std::vector<std::string> askSizes(); // запрос размеров (можно выбрать несколько через пробел)

std::vector<int> printFilteredGoods(const std::vector<Good>& Goods, const std::string& category, const std::string& gender, const std::vector<std::string>& sizes); // вывод подходящих товаров в наличии

void basket(std::vector<Good>& Cart); // главное меню/корзина  корзина товаров для покупки

void saveBasket(const std::string& username, const std::vector<Good>& Cart);

void userName(); // главное меню/пользователь  имя пользователя или его другие данные

void Goodsfromfile(std::vector<Good>& Goods, const std::string& filename); // функция взятия из файла данных о товарах и запись в вектор

void saveGoodsToFile(const std::vector<Good>& Goods, const std::string& filename); //сохранить файл maindata.txt