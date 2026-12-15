#ifndef STUDENT_H
#define STUDENT_H
#include "../Person/Person.h"
#include <string>
#include <iostream>
class Document;
enum class Gender { M, F };
enum class Status { Registered, Confirmed, Rejected };
class Student : public Person {
    std::string studentId;
    Gender gender;
    int rank;
    int majorCode;
    Status status;
    bool wantsDorm;
    Document* docs[2];
    static int sequenceNumbers[3];
    void copyDocuments(const Student& other);
public:
    Student();
    Student(const std::string& nationalId,const std::string& fullName,Gender gender,const std::string& phone,int rank,int majorCode,bool wantsDorm=false);
    Student(const Student& other);
    Student& operator=(const Student& other);
    ~Student();
    std::string getStudentId() const;
    Gender getGender() const;
    int getRank() const;
    int getMajorCode() const;
    Status getStatus() const;
    bool getWantsDorm() const;
    void setGender(Gender gender);
    void setRank(int rank);
    void setMajorCode(int majorCode);
    void setStatus(Status status);
    void setWantsDorm(bool value);
    void addNationalCard(const std::string& number);
    void addDiploma(double average,int year);
    bool hasDocuments() const;
    bool documentsValid() const;
    std::string documentsInfo() const;
    void confirm();
    std::string getRole() const;
    bool operator==(const Student& other) const;
    bool operator<(const Student& other) const;
    friend std::ostream& operator<<(std::ostream& out,const Student& student);
};
#endif
