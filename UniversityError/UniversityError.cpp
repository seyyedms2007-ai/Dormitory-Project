#include "UniversityError.h"

using namespace std;
UniversityError::UniversityError(const string& msg) : msg(msg) {}
string UniversityError::getMessage() const { return msg; }
