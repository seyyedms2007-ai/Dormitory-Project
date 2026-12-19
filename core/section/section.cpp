#include "Section.h"
using namespace std;

// سازنده پیش فرض
Section::Section() {
    sectionId = "";
    studentCount = 0;
}

// سازنده با دریافت شناسه گروه
Section::Section(const string& sectionId) {
    this->sectionId = sectionId;
    studentCount = 0;
}

// دریافت شناسه گروه
string Section::getSectionId() const {
    return sectionId;
}

// دریافت تعداد دانشجویان گروه
int Section::getStudentCount() const {
    return studentCount;
}

// اضافه کردن دانشجو به گروه با عملگر +
Section& Section::operator+(const Student& student) {

    // بررسی ظرفیت گروه
    if (studentCount >= CAPACITY) {
        return *this;
    }

    // قرار دادن دانشجو در اولین خانه خالی آرایه
    students[studentCount] = student;
    studentCount++;

    // برگرداندن خود گروه
    return *this;
}

const Student& Section::getStudent(int index) const {
    return students[index];
}
