#include "UniversitySystem.h"
#include "UniversityError.h"
#include <iostream>
#include <algorithm>

using namespace std;
UniversitySystem::UniversitySystem() : mjs{
    Major(11, "Computer Engineering", 40),
    Major(12, "Electrical Engineering", 40),
    Major(13, "Mechanical Engineering", 30)
}, cnt(0) {}

int UniversitySystem::majorIndex(int code) const {
    for (int i = 0; i < 3; ++i)
        if (mjs[i].getCode() == code) return i;
    return -1;
}

int UniversitySystem::findIndex(const string& nid) const {
    for (int i = 0; i < cnt; ++i)
        if (sts[i].getNationalId() == nid) return i;
    return -1;
}

void UniversitySystem::registerStudent(const Student& stu) {
    const string id = stu.getNationalId();
    const string name = stu.getFullName();
    const string ph = stu.getPhone();
    int m = majorIndex(stu.getMajorCode());
    if (id.size() != 10 || id.find_first_not_of("0123456789") != string::npos)
        throw UniversityError("National ID must contain exactly 10 digits.");
    if (findIndex(id) != -1) throw UniversityError("National ID already exists.");
    if (name.empty() || name.find(',') != string::npos)
        throw UniversityError("Name is invalid.");
    if (ph.size() != 11 || ph.substr(0, 2) != "09" ||
        ph.find_first_not_of("0123456789") != string::npos)
        throw UniversityError("Phone must contain 11 digits and start with 09.");
    if (stu.getRank() <= 0) throw UniversityError("Rank must be positive.");
    if (m == -1) throw UniversityError("Major code must be 11, 12 or 13.");
    int enr = 0;
    for (int i = 0; i < cnt; ++i)
        if (sts[i].getMajorCode() == stu.getMajorCode() &&
            sts[i].getStatus() != Status::Rejected) ++enr;
    if (enr >= mjs[m].getCapacity()) throw UniversityError("Major cap is full.");
    if (cnt == 100) throw UniversityError("Student storage is full.");
    sts[cnt++] = stu;
}

void UniversitySystem::confirmStudent(const string& nid) {
    int i = findIndex(nid);
    if (i == -1) throw UniversityError("Student not found.");
    if (sts[i].getStatus() != Status::Registered)
        throw UniversityError("Only registered sts can be ok.");
    sts[i].confirm();
}

void UniversitySystem::rejectStudent(const string& nid) {
    int i = findIndex(nid);
    if (i == -1) throw UniversityError("Student not found.");
    if (sts[i].getStatus() == Status::Rejected)
        throw UniversityError("Student is already rejected.");
    sts[i].setStatus(Status::Rejected);
}

const Student* UniversitySystem::searchStudent(const string& nid) const {
    int i = findIndex(nid);
    return i == -1 ? nullptr : &sts[i];
}

void UniversitySystem::listStudents() const {
    if (!cnt) cout << "No sts.\n";
    for (int i = 0; i < cnt; ++i) cout << sts[i] << '\n';
}

void UniversitySystem::buildSections(int mc) const {
    Student arr[100];
    int n = 0;
    if (majorIndex(mc) == -1) throw UniversityError("Invalid mj code.");
    for (int i = 0; i < cnt; ++i)
        if (sts[i].getMajorCode() == mc &&
            sts[i].getStatus() == Status::Confirmed) arr[n++] = sts[i];
    if (!n) {
        cout << "No ok sts for this mj.\n";
        return;
    }
    for (int i = 0; i < n - 1; ++i)
        for (int j = 0; j < n - i - 1; ++j)
            if (arr[j + 1] < arr[j]) swap(arr[j], arr[j + 1]);
    int grp = (n + 19) / 20;
    Section secs[5];
    for (int i = 0; i < grp; ++i)
        secs[i] = Section(to_string(mc) + "-" + char('A' + i));
    for (int i = 0; i < n; ++i) secs[i % grp] + arr[i];
    for (int i = 0; i < grp; ++i) {
        cout << "\nSection " << secs[i].getSectionId() << '\n';
        for (int j = 0; j < secs[i].getStudentCount(); ++j)
            cout << secs[i].getStudent(j) << '\n';
    }
}

void UniversitySystem::majorReport() const {
    for (int m = 0; m < 3; ++m) {
        int n = 0, best = 0;
        double sum = 0;
        for (int i = 0; i < cnt; ++i)
            if (sts[i].getMajorCode() == mjs[m].getCode() &&
                sts[i].getStatus() == Status::Confirmed) {
                if (!n || sts[i].getRank() < best) best = sts[i].getRank();
                sum += sts[i].getRank();
                ++n;
            }
        cout << mjs[m].getCode() << " - " << mjs[m].getName()
                  << " | Confirmed: " << n << " | Average rk: "
                  << (n ? sum / n : 0) << " | Best rk: " << (n ? best : 0) << '\n';
    }
}
