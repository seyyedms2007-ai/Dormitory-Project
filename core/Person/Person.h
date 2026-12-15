#ifndef PERSON_H
#define PERSON_H
#include <string>
class Person {
protected:
    std::string nationalId;
    std::string fullName;
    std::string phone;
public:
    Person();
    Person(const std::string& id,const std::string& name,const std::string& phone);
    virtual ~Person();
    std::string getNationalId() const;
    std::string getFullName() const;
    std::string getPhone() const;
    void setNationalId(const std::string& id);
    void setFullName(const std::string& name);
    void setPhone(const std::string& phone);
    virtual std::string getRole() const = 0;
};
#endif
