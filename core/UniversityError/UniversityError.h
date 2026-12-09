#ifndef UNIVERSITYERROR_H
#define UNIVERSITYERROR_H
#include <string>

class UniversityError {
    std::string msg;
public:
    explicit UniversityError(const std::string& msg);
    std::string getMessage() const;
};
#endif
