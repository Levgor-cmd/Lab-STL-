// Вариант 4 (Горлинский Лев)
// Формат входного файла:
//     Ivanov_Ivan 2000-01-01 Manager 75000     //

#include <string>
#include <iostream>
#include <chrono>
#include <ctime>
#include <vector>
#include <list>
#include <fstream>
#include <sstream>
#include <format>

class Employee
{
private:
    std::string name;
    std::chrono::year_month_day admission_date;
    std::string post;
    double salary;
public:
    Employee() = default;

    Employee(const std::string& name,
        const std::chrono::year_month_day& admission_date,
        const std::string& post,
        const double& salary)
    {
        this->name = name;
        this->admission_date = admission_date;
        this->post = post;
        this->salary = salary;
    }

    ~Employee() = default;

    // Employee(const Employee&) = default;
    // Employee(Employee&&) = default;

    // Добавлять конструкторы копирования и перемещения нет необходимости,
    // поскольку компилятор сам сгенерирует их корректные версии.
    // Работы с сырыми указателями и динамической памятью, требующей
    // глубокого копирования / особого управления ресурсами нет.

    // По этой же причине нет необходимости определять
    // перегруженные операции присваивания с копированием и перемещением.

    friend std::ostream& operator<<(std::ostream&, const Employee&);

    Employee(std::istream& iss)
    {
        iss >> this->name;
        int y,m,d;
        char dash = '-';
        iss >> y >> dash >> m >> dash >> d;
        admission_date = std::chrono::year_month_day{std::chrono::year{y},
        std::chrono::month{static_cast<unsigned>(m)}, std::chrono::day{static_cast<unsigned>(d)}};
        iss >> this->post >> this->salary;
    };

    double getSalary() const
    {
        return this->salary;
    }

    bool operator<(const Employee& other) const { return  salary < other.salary; }
};

std::ostream& operator<<(std::ostream& out, const Employee& e)
{
    out << e.name << " " << std::format("{:%Y-%m-%d}", e.admission_date) << " " << e.post << " " << e.salary;
    return out;
}

int main()
{
    std::list<Employee> employees_list;
    std::ifstream file1("input.txt");
    if (!file1.is_open())
    {
        std::cout << "Error opening file 'input.txt'" << std::endl;
        return 0;
    }
    std::string line;
    while (std::getline(file1, line))
    {
        std::istringstream ss(line);
        Employee emp(ss);
        employees_list.push_back(emp);
    }

    std::vector<Employee> employees_vector;
    std::copy(employees_list.begin(), employees_list.end(),std::back_inserter(employees_vector));

    std::ofstream file2("output.txt");
    if (!file2.is_open())
    {
        std::cout << "Error opening file 'output.txt'" << std::endl;
        return 0;
    }
    for (const auto& employee : employees_list) {
        file2 << employee << std::endl;
    }
    file2 << std::endl;

    employees_list.sort();

    for (const auto& employee : employees_list)
    {
        file2 << employee << std::endl;
    }
    file2 << std::endl;
    for (const auto& employee : employees_vector)
    {
        file2 << employee << std::endl;
    }

    file1.close();
    file2.close();
}