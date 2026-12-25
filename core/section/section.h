#ifndef SECTION_H
#define SECTION_H
<<<<<<< HEAD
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
=======

#include <string>
#include "Student.h"

class Section {
private:
    //شناسه گروه 
    std::string sectionId;

    // حداکثر ظرفیت گروه
    static const int CAPACITY = 20;

    // آرایه ثابت دانشجویان
    Student students[CAPACITY];

    // تعداد دانشجویان فعلی
    int studentCount;

public:
    // سازنده
    Section();

    Section(const std::string& sectionId);

    // Getter
    std::string getSectionId() const;
    int getStudentCount() const;
    const Student& getStudent(int index) const;

    // اضافه کردن دانشجو با عملگر +
    Section& operator+(const Student& student);
};

#endif 
>>>>>>> origin/Ali
