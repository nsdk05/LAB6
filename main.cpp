#include <iomanip>
#include <iostream>
#include <memory>
#include <string>

#include "Input.h"
#include "employee.h"
#include "templates.h"

namespace {

void Task1() {
	input::PrintTitle("Задание 1. Наследование");
	lab6::SalariedEmployee anna("Анна", 50000, 7500);
	lab6::HourlyEmployee ivan("Иван", 155.5, 400);
	lab6::PieceworkEmployee olga("Ольга", 240, 250);
	lab6::ShowEmployee(anna);
	lab6::ShowEmployee(ivan);
	lab6::ShowEmployee(olga);
}

void Task2() {
	input::PrintTitle("Задание 2. Абстрактные классы и полиморфизм");
	lab6::Employees employees;
	employees.push_back(
		std::make_unique<lab6::SalariedEmployee>("Анна", 50000, 7500));
	employees.push_back(
		std::make_unique<lab6::SalariedEmployee>("Павел", 60000, 10000));
	employees.push_back(
		std::make_unique<lab6::HourlyEmployee>("Иван", 155.5, 400));
	employees.push_back(
		std::make_unique<lab6::HourlyEmployee>("Мария", 140, 500));
	employees.push_back(
		std::make_unique<lab6::PieceworkEmployee>("Ольга", 240, 250));
	employees.push_back(
		std::make_unique<lab6::PieceworkEmployee>("Денис", 0, 300));
	lab6::ShowPayroll(employees);

	employees.clear();
	input::PrintTitle("После очистки");
	lab6::ShowPayroll(employees);
}

void Task3() {
	input::PrintTitle("Задание 3. Шаблонная функция countEqual");
	lab6::TestCount<int>("int", 2, 5);
	lab6::TestCount<double>("double", 1.25, 2.5);
	lab6::TestCount<std::string>("std::string", "кот", "пёс");
}

void Task4() {
	input::PrintTitle("Задание 4. Шаблонный класс UniqueList");
	lab6::DemoList<int>("int", {4, 8, 2, 8, 5, 3}, 8);
	lab6::DemoList<std::string>("std::string",
		{"кот", "пёс", "ёж", "кот", "лев", "тигр"}, "кот");
	lab6::DemoList<lab6::Record>("Record (сравнение по id)",
		{{1, "Анна"}, {2, "Иван"}, {3, "Олег"},
		{2, "Мария"}, {4, "Лев"}, {5, "Ирина"}},
		{2, "Мария"});
}

void PrintMenu() {
	std::cout << "\nВыберите задание\n";
	std::cout << "1: Задание 1. Наследование\n";
	std::cout << "2: Задание 2. Абстрактные классы и полиморфизм\n";
	std::cout << "3: Задание 3. Шаблонная функция countEqual\n";
	std::cout << "4: Задание 4. Шаблонный класс UniqueList\n";
	std::cout << "5: Выполнить все задания\n";
	std::cout << "0: Выход\n";
}

}  // namespace

int main() {
	std::cout << std::fixed << std::setprecision(2);
	while (true) {
		PrintMenu();
		const int choice = input::ReadIntInRange("Ваш выбор: ", 0, 5);

		switch (choice) {
			case 1:
				Task1();
				break;
			case 2:
				Task2();
				break;
			case 3:
				Task3();
				break;
			case 4:
				Task4();
				break;
			case 5:
				Task1();
				Task2();
				Task3();
				Task4();
				break;
			default:
				return 0;
		}
	}
}
