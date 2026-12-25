#ifndef UNIVERSITYSYSTEM_H
#define UNIVERSITYSYSTEM_H
<<<<<<< HEAD
#include "../student/Student.h"
#include "../Major/Major.h"
#include "../section/section.h"
#include "../Dormitory/Dormitory.h"
class UniversitySystem {
    Major mjs[3];
    Student** sts;
    int cnt;
    int capacity;
    Dormitory boys;
    Dormitory girls;
    int majorIndex(int code) const;
    int findIndex(const std::string& nid) const;
    void grow();
public:
    UniversitySystem();
    UniversitySystem(const UniversitySystem& other);
    UniversitySystem& operator=(const UniversitySystem& other);
    ~UniversitySystem();
    void registerStudent(const Student& stu);
    void confirmStudent(const std::string& nid);
    void rejectStudent(const std::string& nid);
    void addNationalCard(const std::string& nid,const std::string& number);
    void addDiploma(const std::string& nid,double average,int year);
=======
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
>>>>>>> origin/Ali
    const Student* searchStudent(const std::string& nid) const;
    void listStudents() const;
    void buildSections(int mc) const;
    void majorReport() const;
<<<<<<< HEAD
    void allocateDormitories();
    void showDormitories() const;
=======
>>>>>>> origin/Ali
};
#endif
