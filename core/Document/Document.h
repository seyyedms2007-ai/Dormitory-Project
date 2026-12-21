#ifndef DOCUMENT_H
#define DOCUMENT_H
#include <string>
class Student;
class Document {
public:
    virtual ~Document();
    virtual std::string getType() const = 0;
    virtual std::string describe() const = 0;
    virtual bool isValid(const Student& student) const = 0;
    virtual Document* clone() const = 0;
};
class NationalCard : public Document {
    std::string cardNumber;
public:
    explicit NationalCard(const std::string& number);
    std::string getType() const;
    std::string describe() const;
    bool isValid(const Student& student) const;
    Document* clone() const;
};
class Diploma : public Document {
    double average;
    int year;
public:
    Diploma(double average,int year);
    std::string getType() const;
    std::string describe() const;
    bool isValid(const Student& student) const;
    Document* clone() const;
};
#endif
