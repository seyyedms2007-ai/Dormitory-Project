#ifndef SECTION_H
#define SECTION_H
#include <string>
#include "../student/Student.h"
class Section {
    std::string sectionId;
    static const int CAPACITY=20;
    Student students[CAPACITY];
    int studentCount;
public:
    Section();
    explicit Section(const std::string& sectionId);
    std::string getSectionId() const;
    int getStudentCount() const;
    const Student& getStudent(int index) const;
    Section& operator+(const Student& student);
};
#endif
