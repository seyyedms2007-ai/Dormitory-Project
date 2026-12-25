<<<<<<< HEAD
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
=======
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
>>>>>>> origin/Ali
