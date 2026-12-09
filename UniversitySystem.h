#ifndef UNIVERSITYSYSTEM_H
#define UNIVERSITYSYSTEM_H
#include "Student.h"
#include "Major.h"
#include "Section.h"

class UniversitySystem {
    Major mjs[3];
    Student sts[100];
    int cnt;
    int majorIndex(int code) const;
    int findIndex(const std::string& nid) const;
public:
    UniversitySystem();
    void registerStudent(const Student& stu);
    void confirmStudent(const std::string& nid);
    void rejectStudent(const std::string& nid);
    const Student* searchStudent(const std::string& nid) const;
    void listStudents() const;
    void buildSections(int mc) const;
    void majorReport() const;
};
#endif
