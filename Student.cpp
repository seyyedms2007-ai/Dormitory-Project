#include "Student.h"
using namespace std;

// مقداردهی اولیه شمارنده شماره دانشجویی هر رشته
int Student::sequenceNumbers[3] = {0, 0, 0};


// سازنده پیش فرض
Student::Student() {
    nationalId = "";
    fullName = "";
    phone = "";
    studentId = "";

    gender = Gender::M;
    rank = 0;
    majorCode = 0;
    status = Status::Registered;
}

// سازنده با دریافت اطلاعات دانشجو
Student::Student(const string& nationalId,
                 const string& fullName,
                 Gender gender,
                 const string& phone,
                 int rank,
                 int majorCode) {

    this->nationalId = nationalId;
    this->fullName = fullName;
    this->gender = gender;
    this->phone = phone;
    this->rank = rank;
    this->majorCode = majorCode;

    studentId = "";
    status = Status::Registered;
}

//  Getter

string Student::getNationalId() const {
    return nationalId;
}

string Student::getFullName() const {
    return fullName;
}

string Student::getPhone() const {
    return phone;
}

string Student::getStudentId() const {
    return studentId;
}

Gender Student::getGender() const {
    return gender;
}

int Student::getRank() const {
    return rank;
}

int Student::getMajorCode() const {
    return majorCode;
}

Status Student::getStatus() const {
    return status;
}


// Setter

void Student::setNationalId(const string& nationalId) {
    this->nationalId = nationalId;
}

void Student::setFullName(const string& fullName) {
    this->fullName = fullName;
}

void Student::setPhone(const string& phone) {
    this->phone = phone;
}

void Student::setGender(Gender gender) {
    this->gender = gender;
}

void Student::setRank(int rank) {
    this->rank = rank;
}

void Student::setMajorCode(int majorCode) {
    this->majorCode = majorCode;
}

// تغییر وضعیت دانشجو
void Student::setStatus(Status status) {

    // دانشجوی رد شده دیگر قابل تغییر نیست
    if (this->status == Status::Rejected) {
        return;
    }

    // تغییر وضعیت به رد شده
    if (status == Status::Rejected) {
        this->status = Status::Rejected;
    }
}

// تایید دانشجو و ساخت شماره دانشجویی
void Student::confirm() {

    // فقط دانشجوی ثبت نام شده قابل تایید است
    if (status != Status::Registered) {
        return;
    }

    // بررسی کد رشته
    if (majorCode < 11 || majorCode > 13) {
        return;
    }

    // پیدا کردن خانه مربوط به رشته در آرایه
    int index = majorCode - 11;

    // افزایش شمارنده رشته
    sequenceNumbers[index]++;

    // ساخت شماره دانشجویی
    studentId = "405" + to_string(majorCode);

    // اضافه کردن صفرهای لازم
    if (sequenceNumbers[index] < 10) {
        studentId += "00";
    }
    else if (sequenceNumbers[index] < 100) {
        studentId += "0";
    }

    // اضافه کردن شماره ترتیبی
    studentId += to_string(sequenceNumbers[index]);

    // تغییر وضعیت به تایید شده
    status = Status::Confirmed;
}

// مقایسه دو دانشجو بر اساس کد ملی
bool Student::operator==(const Student& other) const {
    return nationalId == other.nationalId;
}

// مقایسه دو دانشجو بر اساس رتبه کنکور
bool Student::operator<(const Student& other) const {
    return rank < other.rank;
}

// چاپ اطلاعات دانشجو
ostream& operator<<(ostream& out, const Student& student) {

    // چاپ شماره دانشجویی
    if (student.studentId == "") {
        out << "[--------]";
    }
    else {
        out << "[" << student.studentId << "]";
    }

    // چاپ نام دانشجو
    out << " " << student.fullName;

    // چاپ جنسیت
    if (student.gender == Gender::M) {
        out << " (M)";
    }
    else {
        out << " (F)";
    }

    // چاپ کد رشته و رتبه
    out << " | Major: " << student.majorCode;
    out << " | Rank: " << student.rank;

    // چاپ وضعیت دانشجو
    if (student.status == Status::Registered) {
        out << " | Registered";
    }
    else if (student.status == Status::Confirmed) {
        out << " | Confirmed";
    }
    else if (student.status == Status::Rejected) {
        out << " | Rejected";
    }

    return out;
}
