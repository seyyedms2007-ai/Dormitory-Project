#include "Document.h"
#include "../student/Student.h"
#include <sstream>
Document::~Document() {}
NationalCard::NationalCard(const std::string& number) : cardNumber(number) {}
std::string NationalCard::getType() const { return "NationalCard"; }
std::string NationalCard::describe() const { return "National card: "+cardNumber; }
bool NationalCard::isValid(const Student& student) const { return cardNumber==student.getNationalId(); }
Document* NationalCard::clone() const { return new NationalCard(*this); }
Diploma::Diploma(double avg,int y) : average(avg),year(y) {}
std::string Diploma::getType() const { return "Diploma"; }
std::string Diploma::describe() const {
    std::ostringstream out;
    out<<"Diploma average: "<<average<<", year: "<<year;
    return out.str();
}
bool Diploma::isValid(const Student&) const { return average>=12 && average<=20 && (year==1404 || year==1405); }
Document* Diploma::clone() const { return new Diploma(*this); }
