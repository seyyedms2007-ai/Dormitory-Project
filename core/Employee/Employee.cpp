#include "Employee.h"
Employee::Employee() : password("admin") {}
Employee::Employee(const std::string& id,const std::string& name,const std::string& ph,const std::string& code,const std::string& pass) : Person(id,name,ph),employeeCode(code),password(pass) {}
std::string Employee::getEmployeeCode() const { return employeeCode; }
bool Employee::login(const std::string& code,const std::string& pass) const { return (employeeCode.empty() || employeeCode==code) && password==pass; }
std::string Employee::getRole() const { return "Employee"; }
