#include "Person.h"
Person::Person() {}
Person::Person(const std::string& id,const std::string& name,const std::string& ph) : nationalId(id),fullName(name),phone(ph) {}
Person::~Person() {}
std::string Person::getNationalId() const { return nationalId; }
std::string Person::getFullName() const { return fullName; }
std::string Person::getPhone() const { return phone; }
void Person::setNationalId(const std::string& id) { nationalId=id; }
void Person::setFullName(const std::string& name) { fullName=name; }
void Person::setPhone(const std::string& ph) { phone=ph; }
