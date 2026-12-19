#ifndef MAJOR_H
#define MAJOR_H
#include <string>

class Major {
    int code;
    std::string name;
    int cap;
public:
    Major();
    Major(int code,const std::string& name,int cap);
    int getCode() const;
    std::string getName() const;
    int getCapacity() const;
};

#endif
