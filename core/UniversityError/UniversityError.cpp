#include "UniversityError.h"
UniversityError::UniversityError(const std::string& s) : msg(s) {}
UniversityError::~UniversityError() {}
std::string UniversityError::getMessage() const { return msg; }
InvalidInputError::InvalidInputError(const std::string& s) : UniversityError(s) {}
NotFoundError::NotFoundError(const std::string& s) : UniversityError(s) {}
OperationError::OperationError(const std::string& s) : UniversityError(s) {}
