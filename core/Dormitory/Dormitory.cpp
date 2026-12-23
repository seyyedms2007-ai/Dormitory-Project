#include "Dormitory.h"
#include "../UniversityError/UniversityError.h"

Dormitory::Dormitory(const std::string& n, Gender g, int cap)
    : name(n), gender(g), capacity(cap),
      residentCount(0), waitingCount(0), waitingCapacity(10) {

    if (capacity <= 0) {
        throw InvalidInputError("Invalid dormitory capacity");
    }

    residents = new Student*[capacity];
    waitingList = new Student*[waitingCapacity];
}

Dormitory::Dormitory(const Dormitory& other)
    : name(other.name), gender(other.gender),
      capacity(other.capacity),
      residentCount(other.residentCount),
      waitingCount(other.waitingCount),
      waitingCapacity(other.waitingCapacity) {

    residents = new Student*[capacity];
    waitingList = new Student*[waitingCapacity];

    for (int i = 0; i < residentCount; i++) {
        residents[i] = new Student(*other.residents[i]);
    }

    for (int i = 0; i < waitingCount; i++) {
        waitingList[i] = new Student(*other.waitingList[i]);
    }
}

Dormitory& Dormitory::operator=(const Dormitory& other) {
    if (this == &other) {
        return *this;
    }

    for (int i = 0; i < residentCount; i++) {
        delete residents[i];
    }

    for (int i = 0; i < waitingCount; i++) {
        delete waitingList[i];
    }

    delete[] residents;
    delete[] waitingList;

    name = other.name;
    gender = other.gender;
    capacity = other.capacity;
    residentCount = other.residentCount;
    waitingCount = other.waitingCount;
    waitingCapacity = other.waitingCapacity;

    residents = new Student*[capacity];
    waitingList = new Student*[waitingCapacity];

    for (int i = 0; i < residentCount; i++) {
        residents[i] = new Student(*other.residents[i]);
    }

    for (int i = 0; i < waitingCount; i++) {
        waitingList[i] = new Student(*other.waitingList[i]);
    }

    return *this;
}

Dormitory::~Dormitory() {
    for (int i = 0; i < residentCount; i++) {
        delete residents[i];
    }

    for (int i = 0; i < waitingCount; i++) {
        delete waitingList[i];
    }

    delete[] residents;
    delete[] waitingList;
}

void Dormitory::growWaitingList() {
    int newCapacity = waitingCapacity * 2;

    Student** temp = new Student*[newCapacity];

    for (int i = 0; i < waitingCount; i++) {
        temp[i] = waitingList[i];
    }

    delete[] waitingList;

    waitingList = temp;
    waitingCapacity = newCapacity;
}

void Dormitory::addStudent(const Student& student) {

    if (student.getGender() != gender) {
        throw InvalidInputError("Student gender does not match dormitory");
    }

    if (residentCount < capacity) {

        int i = residentCount;

        while (i > 0 &&
               residents[i - 1]->getRank() > student.getRank()) {

            residents[i] = residents[i - 1];
            i--;
        }

        residents[i] = new Student(student);
        residentCount++;
    }
    else {

        if (waitingCount == waitingCapacity) {
            growWaitingList();
        }

        int i = waitingCount;

        while (i > 0 &&
               waitingList[i - 1]->getRank() > student.getRank()) {

            waitingList[i] = waitingList[i - 1];
            i--;
        }

        waitingList[i] = new Student(student);
        waitingCount++;
    }
}

int Dormitory::getResidentCount() const {
    return residentCount;
}

int Dormitory::getWaitingCount() const {
    return waitingCount;
}

const Student& Dormitory::getResident(int index) const {
    if (index < 0 || index >= residentCount) {
        throw NotFoundError("Resident not found");
    }

    return *residents[index];
}

const Student& Dormitory::getWaitingStudent(int index) const {
    if (index < 0 || index >= waitingCount) {
        throw NotFoundError("Waiting student not found");
    }

    return *waitingList[index];
}

std::string Dormitory::getName() const {
    return name;
}
