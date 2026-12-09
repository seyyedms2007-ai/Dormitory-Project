#include "Major.h"

using namespace std;
Major::Major() : code(0), cap(0) {}
Major::Major(int code, const string& name, int cap) : code(code), name(name), cap(cap) {}
int Major::getCode() const { return code; }
string Major::getName() const { return name; }
int Major::getCapacity() const { return cap; }
