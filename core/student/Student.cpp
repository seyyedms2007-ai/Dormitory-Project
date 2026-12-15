#include "Student.h"
#include "../Document/Document.h"
#include "../UniversityError/UniversityError.h"
int Student::sequenceNumbers[3]={0,0,0};
Student::Student() : gender(Gender::M),rank(0),majorCode(0),status(Status::Registered),wantsDorm(false) {
    docs[0]=nullptr;
    docs[1]=nullptr;
}
Student::Student(const std::string& id,const std::string& name,Gender g,const std::string& ph,int r,int mc,bool dorm)
    : Person(id,name,ph),gender(g),rank(r),majorCode(mc),status(Status::Registered),wantsDorm(dorm) {
    docs[0]=nullptr;
    docs[1]=nullptr;
}
void Student::copyDocuments(const Student& other) {
    for(int i=0;i<2;++i) docs[i]=other.docs[i]?other.docs[i]->clone():nullptr;
}
Student::Student(const Student& other)
    : Person(other.nationalId,other.fullName,other.phone),studentId(other.studentId),gender(other.gender),rank(other.rank),majorCode(other.majorCode),status(other.status),wantsDorm(other.wantsDorm) {
    copyDocuments(other);
}
Student& Student::operator=(const Student& other) {
    if(this!=&other) {
        Person::operator=(other);
        studentId=other.studentId;
        gender=other.gender;
        rank=other.rank;
        majorCode=other.majorCode;
        status=other.status;
        wantsDorm=other.wantsDorm;
        for(int i=0;i<2;++i) { delete docs[i]; docs[i]=nullptr; }
        copyDocuments(other);
    }
    return *this;
}
Student::~Student() { delete docs[0]; delete docs[1]; }
std::string Student::getStudentId() const { return studentId; }
Gender Student::getGender() const { return gender; }
int Student::getRank() const { return rank; }
int Student::getMajorCode() const { return majorCode; }
Status Student::getStatus() const { return status; }
bool Student::getWantsDorm() const { return wantsDorm; }
void Student::setGender(Gender g) { gender=g; }
void Student::setRank(int r) { rank=r; }
void Student::setMajorCode(int mc) { majorCode=mc; }
void Student::setStatus(Status s) { if(status!=Status::Rejected && s==Status::Rejected) status=s; }
void Student::setWantsDorm(bool value) { wantsDorm=value; }
void Student::addNationalCard(const std::string& number) { delete docs[0]; docs[0]=new NationalCard(number); }
void Student::addDiploma(double average,int year) { delete docs[1]; docs[1]=new Diploma(average,year); }
bool Student::hasDocuments() const { return docs[0] && docs[1]; }
bool Student::documentsValid() const {
    if(!hasDocuments()) return false;
    for(int i=0;i<2;++i) if(!docs[i]->isValid(*this)) return false;
    return true;
}
std::string Student::documentsInfo() const {
    std::string s;
    for(int i=0;i<2;++i) {
        if(docs[i]) s+=docs[i]->describe()+"; ";
        else s+=(i==0?"National card missing; ":"Diploma missing; ");
    }
    return s;
}
void Student::confirm() {
    if(status!=Status::Registered) throw OperationError("Only registered students can be confirmed.");
    if(!documentsValid()) throw OperationError("Student documents are missing or invalid.");
    if(majorCode<11 || majorCode>13) throw InvalidInputError("Invalid major code.");
    int i=majorCode-11;
    ++sequenceNumbers[i];
    studentId="405"+std::to_string(majorCode);
    if(sequenceNumbers[i]<10) studentId+="00";
    else if(sequenceNumbers[i]<100) studentId+="0";
    studentId+=std::to_string(sequenceNumbers[i]);
    status=Status::Confirmed;
}
std::string Student::getRole() const { return "Student"; }
bool Student::operator==(const Student& other) const { return nationalId==other.nationalId; }
bool Student::operator<(const Student& other) const { return rank<other.rank; }
std::ostream& operator<<(std::ostream& out,const Student& s) {
    out<<"["<<(s.studentId.empty()?"--------":s.studentId)<<"] "<<s.fullName<<" ("<<(s.gender==Gender::M?'M':'F')<<") | Major: "<<s.majorCode<<" | Rank: "<<s.rank<<" | Dorm: "<<(s.wantsDorm?"Yes":"No")<<" | ";
    if(s.status==Status::Registered) out<<"Registered";
    else if(s.status==Status::Confirmed) out<<"Confirmed";
    else out<<"Rejected";
    return out;
}
