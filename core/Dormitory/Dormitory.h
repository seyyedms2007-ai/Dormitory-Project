#ifndef DORMITORY_H
#define DORMITORY_H

#include <string>
#include "../student/Student.h"

class Dormitory {
private:
    std::string name;
    Gender gender;
    int capacity;

    Student** residents;
    int residentCount;

    Student** waitingList;
    int waitingCount;
    int waitingCapacity;

    void growWaitingList();

public:
    Dormitory(const std::string& name, Gender gender, int capacity = 20);

    Dormitory(const Dormitory& other);
    Dormitory& operator=(const Dormitory& other);
    ~Dormitory();

    void addStudent(const Student& student);

    int getResidentCount() const;
    int getWaitingCount() const;

    const Student& getResident(int index) const;
    const Student& getWaitingStudent(int index) const;

    std::string getName() const;
};

#endif