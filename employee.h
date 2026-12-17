#ifndef LAB6_EMPLOYEE_H_
#define LAB6_EMPLOYEE_H_

#include <memory>
#include <string>
#include <vector>

namespace lab6 {

class Employee {
public:
	explicit Employee(const std::string& name);
	virtual ~Employee();
	const std::string& getName() const;
	virtual double value() const = 0;
	virtual void print() const = 0;

protected:
	static void CheckPositive(double x);

private:
	std::string name_;
};

class SalariedEmployee : public Employee {
public:
	SalariedEmployee(const std::string& name, double salary, double bonus);
	double value() const override;
	void print() const override;

private:
	double salary_;
	double bonus_;
};

class HourlyEmployee : public Employee {
public:
	HourlyEmployee(const std::string& name, double hours, double rate);
	double value() const override;
	void print() const override;

private:
	double hours_;
	double rate_;
};

class PieceworkEmployee : public Employee {
public:
	PieceworkEmployee(const std::string& name, int quantity, double price);
	double value() const override;
	void print() const override;

private:
	int quantity_;
	double price_;
};

using Employees = std::vector<std::unique_ptr<Employee>>;

void ShowEmployee(const Employee& employee);
void ShowPayroll(const Employees& employees);

}  // namespace lab6

#endif  // LAB6_EMPLOYEE_H_
