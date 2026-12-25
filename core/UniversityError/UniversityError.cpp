#include "UniversityError.h"
<<<<<<< HEAD

using namespace std;
UniversityError::UniversityError(const string& msg) : msg(msg) {}
string UniversityError::getMessage() const { return msg; }
=======
UniversityError::UniversityError(const std::string& s) : msg(s) {}
UniversityError::~UniversityError() {}
std::string UniversityError::getMessage() const { return msg; }
InvalidInputError::InvalidInputError(const std::string& s) : UniversityError(s) {}
NotFoundError::NotFoundError(const std::string& s) : UniversityError(s) {}
OperationError::OperationError(const std::string& s) : UniversityError(s) {}
>>>>>>> origin/Ali
