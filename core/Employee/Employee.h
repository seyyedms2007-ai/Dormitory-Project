#ifndef EMPLOYEE_H
#define EMPLOYEE_H
#include "../Person/Person.h"
class Employee : public Person {
    std::string employeeCode;
    std::string password;
public:
    Employee();
    Employee(const std::string& id,const std::string& name,const std::string& phone,const std::string& code,const std::string& pass);
    std::string getEmployeeCode() const;
    bool login(const std::string& code,const std::string& pass) const;
    std::string getRole() const;
};
#endif
