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
};

void mainMenu();

