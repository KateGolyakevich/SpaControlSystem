#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "models/Person.h"
#include <ostream>

class Employee : public Person {
private:
    std::string specialty;
    double salary_rate;

public:
    Employee();
    Employee(int id, const std::string& name, const std::string& phone_number,
             std::string specialty, double salary_rate);
    Employee(const Employee&) = default;
    Employee& operator=(const Employee&) = default;
    Employee(Employee&&) noexcept = default;
    Employee& operator=(Employee&&) noexcept = default;

    const std::string& get_specialty() const;
    double get_salary_rate() const;
    void set_specialty(const std::string& specialty);
    void set_salary_rate(double salary_rate);

    bool can_perform(const std::string& service_category) const;

    void print_info() const override;

    friend std::ostream& operator<<(std::ostream& os, const Employee& employee);
};

#endif //EMPLOYEE_H