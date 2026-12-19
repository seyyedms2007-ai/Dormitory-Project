#ifndef UNIVERSITYERROR_H
#define UNIVERSITYERROR_H
#include <string>
class UniversityError {
    std::string msg;
public:
    explicit UniversityError(const std::string& msg);
    virtual ~UniversityError();
    std::string getMessage() const;
};
class InvalidInputError : public UniversityError {
public:
    explicit InvalidInputError(const std::string& msg);
};
class NotFoundError : public UniversityError {
public:
    explicit NotFoundError(const std::string& msg);
};
class OperationError : public UniversityError {
public:
    explicit OperationError(const std::string& msg);
};
#endif
