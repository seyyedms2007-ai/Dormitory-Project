#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iostream>

// Enumes
//جنسیت
enum class Gender {
    M,
    F
};
//ثبت نام
enum class Status {
    Registered,
    Confirmed,
    Rejected
};

class Student {
private:
    // Student information
    std::string nationalId;
    std::string fullName;
    std::string phone;
    std::string studentId;

    Gender gender;
    int rank;
    int majorCode;
    Status status;

    // Static counter for each major
    static int sequenceNumbers[3];

public:
    // Constructors
    Student();

    Student(const std::string& nationalId,
            const std::string& fullName,
            Gender gender,
            const std::string& phone,
            int rank,
            int majorCode);

    // Getters
    std::string getNationalId() const;
    std::string getFullName() const;
    std::string getPhone() const;
    std::string getStudentId() const;

    Gender getGender() const;
    int getRank() const;
    int getMajorCode() const;
    Status getStatus() const;

    // Setters
    void setNationalId(const std::string& nationalId);
    void setFullName(const std::string& fullName);
    void setPhone(const std::string& phone);

    void setGender(Gender gender);
    void setRank(int rank);
    void setMajorCode(int majorCode);
    void setStatus(Status status);

    // تایید دانشجو
    void confirm();

    // Operator overloading
    bool operator==(const Student& other) const;
    bool operator<(const Student& other) const;

    friend std::ostream& operator<<(std::ostream& out,
                                    const Student& student);
};

#endif