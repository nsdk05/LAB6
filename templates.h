#ifndef LAB6_TEMPLATES_H_
#define LAB6_TEMPLATES_H_

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "Input.h"

namespace lab6 {

template <typename T>
std::size_t countEqual(const std::vector<T>& values, const T& x) {
	std::size_t count = 0;
	for (const T& value : values) {
		if (value == x) {
			++count;
		}
	}
	return count;
}

struct Record {
	int id;
	std::string name;

	bool operator==(const Record& other) const { return id == other.id; }
	bool operator<(const Record& other) const { return id < other.id; }

	friend std::ostream& operator<<(std::ostream& out, const Record& record) {
		return out << '(' << record.id << ", " << record.name << ')';
	}
};

template <typename T>
class UniqueList {
public:
	UniqueList() = default;

	std::size_t size() const { return items_.size(); }
	bool empty() const { return items_.empty(); }

	bool contains(const T& x) const {
		return std::find(items_.begin(), items_.end(), x) != items_.end();
	}

	void add(const T& x) {
		if (!contains(x)) {
			items_.push_back(x);
		}
	}

	void remove(const T& x) {
		auto it = std::find(items_.begin(), items_.end(), x);
		if (it != items_.end()) {
			items_.erase(it);
		}
	}

	void print() const {
		std::cout << '[';
		for (std::size_t i = 0; i < size(); ++i) {
			if (i > 0) {
				std::cout << ", ";
			}
			std::cout << items_[i];
		}
		std::cout << "]\n";
	}

private:
	std::vector<T> items_;
};

template <typename T>
void DemoCount(const std::vector<T>& values, const T& x) {
	std::cout << "Ищем " << x << " в [";
	for (std::size_t i = 0; i < values.size(); ++i) {
		if (i > 0) {
			std::cout << ", ";
		}
		std::cout << values[i];
	}
	std::cout << "] — совпадений " << countEqual(values, x) << '\n';
}

template <typename T>
void TestCount(const std::string& type, const T& x, const T& y) {
	input::PrintTitle(type);
	DemoCount({}, x);
	DemoCount({x}, x);
	DemoCount({y}, x);
	DemoCount({x, y, x, x, y}, x);
}

template <typename T>
void DemoList(const std::string& type, const std::vector<T>& values,
	const T& target) {
	input::PrintTitle(type);
	UniqueList<T> list;
	list.remove(target);
	std::cout << "Список пуст? " << (list.empty() ? "Да" : "Нет") << '\n';
	list.print();

	for (const T& value : values) {
		std::cout << "Добавляем " << value << " → ";
		list.add(value);
		list.print();
	}

	std::cout << "Размер списка " << list.size() << '\n'
		<< "Есть " << target << "? "
		<< (list.contains(target) ? "Да" : "Нет") << '\n';
	list.remove(target);
	std::cout << "После удаления → ";
	list.print();
	std::cout << "Есть " << target << "? "
		<< (list.contains(target) ? "Да" : "Нет") << '\n';
	list.remove(target);
	std::cout << "После повторного удаления → ";
	list.print();
}

}  // namespace lab6

#endif  // LAB6_TEMPLATES_H_
