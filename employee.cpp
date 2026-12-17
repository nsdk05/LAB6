#include "employee.h"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

namespace lab6 {

Employee::Employee(const std::string& name) : name_(name) {
	if (name.find_first_not_of(" \t\r\n") == std::string::npos) {
		throw std::invalid_argument(
			"Имя сотрудника не может быть пустым");
	}
}

Employee::~Employee() = default;

const std::string& Employee::getName() const { return name_; }

void Employee::CheckPositive(double x) {
	if (!std::isfinite(x) || x <= 0) {
		throw std::invalid_argument(
			"Ожидается конечное положительное число");
	}
}

SalariedEmployee::SalariedEmployee(
	const std::string& name, double salary, double bonus)
	: Employee(name), salary_(salary), bonus_(bonus) {
	CheckPositive(salary);
	CheckPositive(bonus);
}

double SalariedEmployee::value() const { return salary_ + bonus_; }

void SalariedEmployee::print() const {
	std::cout << getName() << " (окладник), оклад " << salary_
		<< " руб., премия " << bonus_ << " руб.";
}

HourlyEmployee::HourlyEmployee(
	const std::string& name, double hours, double rate)
	: Employee(name), hours_(hours), rate_(rate) {
	CheckPositive(hours);
	CheckPositive(rate);
}

double HourlyEmployee::value() const { return hours_ * rate_; }

void HourlyEmployee::print() const {
	std::cout << getName() << " (почасовой), часов " << hours_
		<< ", ставка " << rate_ << " руб./ч";
}

PieceworkEmployee::PieceworkEmployee(
	const std::string& name, int quantity, double price)
	: Employee(name), quantity_(quantity), price_(price) {
	if (quantity < 0) {
		throw std::invalid_argument(
			"Количество изделий не может быть отрицательным");
	}
	CheckPositive(price);
}

double PieceworkEmployee::value() const { return quantity_ * price_; }

void PieceworkEmployee::print() const {
	std::cout << getName() << " (сдельщик), изделий " << quantity_
		<< ", ставка " << price_ << " руб./шт.";
}

void ShowEmployee(const Employee& employee) {
	employee.print();
	std::cout << " — зарплата " << employee.value() << " руб.\n";
}

void ShowPayroll(const Employees& employees) {
	if (employees.empty()) {
		std::cout << "Список сотрудников пуст. Сумма зарплат 0.00 руб.\n";
		return;
	}

	double total = 0;
	const Employee* best = employees.front().get();
	for (const auto& employee : employees) {
		ShowEmployee(*employee);
		total += employee->value();
		if (employee->value() > best->value()) {
			best = employee.get();
		}
	}

	std::cout << "Сумма зарплат " << total << " руб.\n"
		<< "Средняя зарплата " << total / employees.size() << " руб.\n"
		<< "Максимальная зарплата у первого из лидеров — "
		<< best->getName() << ", " << best->value() << " руб.\n";
}

}  // namespace lab6
