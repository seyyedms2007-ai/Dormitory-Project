#include "section.h"
Section::Section() : studentCount(0) {}
Section::Section(const std::string& id) : sectionId(id),studentCount(0) {}
std::string Section::getSectionId() const { return sectionId; }
int Section::getStudentCount() const { return studentCount; }
const Student& Section::getStudent(int i) const { return students[i]; }
Section& Section::operator+(const Student& s) {
    if(studentCount<CAPACITY) students[studentCount++]=s;
    return *this;
}
