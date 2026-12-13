#pragma once
//в этом файле вы пишите(объявляете) названия созданных функций (пример: int Average(int a,int b);), в коментариях прописываете что они делают
//также добавляете другие библиотеки, если надо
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
}; // Структура базового товара

int showMenu(const std::vector<std::string>& items, const std::string& title = ""); // ~/Главное меню передаются вектор пунктов меню и заголовок

void SubMenuCategories(); // Главное меню/Категория  Категория товаров первый пункт меню, добавить свои аргументы если понадобится

void basket(); // Главное меню/Корзина  Корзина товаров для покупки, добавить свои аргументы если понадобится

void userName(); // Главное меню/Пользователь  Имя пользователя или его другие данные, добавить свои аргументы если понадобится
void Goodsfromfile(const std::vector<Good>& Goods, const std::string& filename); //функция взятия из файла данных о товарах и запись в вектор, аргументы вектор и имя файла