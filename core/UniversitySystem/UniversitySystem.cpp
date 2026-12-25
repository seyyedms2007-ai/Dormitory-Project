#include "UniversitySystem.h"
<<<<<<< HEAD
#include "../UniversityError/UniversityError.h"
#include <iostream>
#include <algorithm>
#include <utility>
UniversitySystem::UniversitySystem() : mjs{
    Major(11,"Computer Engineering",40),
    Major(12,"Electrical Engineering",40),
    Major(13,"Mechanical Engineering",30)
},sts(new Student*[10]),cnt(0),capacity(10),boys("Lavizan-Boys",Gender::M),girls("Lavizan-Girls",Gender::F) {}
UniversitySystem::UniversitySystem(const UniversitySystem& o)
    : mjs{o.mjs[0],o.mjs[1],o.mjs[2]},sts(new Student*[o.capacity]),cnt(o.cnt),capacity(o.capacity),boys(o.boys),girls(o.girls) {
    for(int i=0;i<cnt;++i) sts[i]=new Student(*o.sts[i]);
}
UniversitySystem& UniversitySystem::operator=(const UniversitySystem& o) {
    if(this!=&o) {
        for(int i=0;i<cnt;++i) delete sts[i];
        delete[] sts;
        for(int i=0;i<3;++i) mjs[i]=o.mjs[i];
        cnt=o.cnt; capacity=o.capacity; sts=new Student*[capacity];
        for(int i=0;i<cnt;++i) sts[i]=new Student(*o.sts[i]);
        boys=o.boys; girls=o.girls;
    }
    return *this;
}
UniversitySystem::~UniversitySystem() {
    for(int i=0;i<cnt;++i) delete sts[i];
    delete[] sts;
}
void UniversitySystem::grow() {
    int nc=capacity*2;
    Student** temp=new Student*[nc];
    for(int i=0;i<cnt;++i) temp[i]=sts[i];
    delete[] sts;
    sts=temp; capacity=nc;
}
int UniversitySystem::majorIndex(int code) const {
    for(int i=0;i<3;++i) if(mjs[i].getCode()==code) return i;
    return -1;
}
int UniversitySystem::findIndex(const std::string& id) const {
    for(int i=0;i<cnt;++i) if(sts[i]->getNationalId()==id) return i;
    return -1;
}
void UniversitySystem::registerStudent(const Student& s) {
    std::string id=s.getNationalId(),name=s.getFullName(),ph=s.getPhone();
    int m=majorIndex(s.getMajorCode());
    if(id.size()!=10 || id.find_first_not_of("0123456789")!=std::string::npos) throw InvalidInputError("National ID must contain exactly 10 digits.");
    if(findIndex(id)!=-1) throw OperationError("National ID already exists.");
    if(name.empty() || name.find(',')!=std::string::npos) throw InvalidInputError("Name is invalid.");
    if(ph.size()!=11 || ph.substr(0,2)!="09" || ph.find_first_not_of("0123456789")!=std::string::npos) throw InvalidInputError("Phone must contain 11 digits and start with 09.");
    if(s.getRank()<=0) throw InvalidInputError("Rank must be positive.");
    if(m==-1) throw InvalidInputError("Major code must be 11, 12 or 13.");
    int enrolled=0;
    for(int i=0;i<cnt;++i) if(sts[i]->getMajorCode()==s.getMajorCode() && sts[i]->getStatus()!=Status::Rejected) ++enrolled;
    if(enrolled>=mjs[m].getCapacity()) throw OperationError("Major capacity is full.");
    if(cnt==capacity) grow();
    sts[cnt++]=new Student(s);
}
void UniversitySystem::confirmStudent(const std::string& id) {
    int i=findIndex(id);
    if(i==-1) throw NotFoundError("Student not found.");
    sts[i]->confirm();
}
void UniversitySystem::rejectStudent(const std::string& id) {
    int i=findIndex(id);
    if(i==-1) throw NotFoundError("Student not found.");
    if(sts[i]->getStatus()==Status::Rejected) throw OperationError("Student is already rejected.");
    sts[i]->setStatus(Status::Rejected);
}
void UniversitySystem::addNationalCard(const std::string& id,const std::string& number) {
    int i=findIndex(id);
    if(i==-1) throw NotFoundError("Student not found.");
    if(sts[i]->getStatus()!=Status::Registered) throw OperationError("Documents can only be added to registered students.");
    if(number.size()!=10 || number.find_first_not_of("0123456789")!=std::string::npos) throw InvalidInputError("Card number must contain 10 digits.");
    sts[i]->addNationalCard(number);
}
void UniversitySystem::addDiploma(const std::string& id,double avg,int year) {
    int i=findIndex(id);
    if(i==-1) throw NotFoundError("Student not found.");
    if(sts[i]->getStatus()!=Status::Registered) throw OperationError("Documents can only be added to registered students.");
    if(avg<0 || avg>20) throw InvalidInputError("Average must be between 0 and 20.");
    sts[i]->addDiploma(avg,year);
}
const Student* UniversitySystem::searchStudent(const std::string& id) const {
    int i=findIndex(id);
    return i==-1?nullptr:sts[i];
}
void UniversitySystem::listStudents() const {
    if(!cnt) std::cout<<"No students.\n";
    for(int i=0;i<cnt;++i) std::cout<<*sts[i]<<'\n';
}
void UniversitySystem::buildSections(int mc) const {
    if(majorIndex(mc)==-1) throw InvalidInputError("Invalid major code.");
    Student** arr=new Student*[cnt?cnt:1];
    int n=0;
    for(int i=0;i<cnt;++i) if(sts[i]->getMajorCode()==mc && sts[i]->getStatus()==Status::Confirmed) arr[n++]=sts[i];
    if(!n) {
        std::cout<<"No confirmed students for this major.\n";
        delete[] arr;
        return;
    }
    for(int i=0;i<n-1;++i) for(int j=0;j<n-i-1;++j) if(arr[j+1]->getRank()<arr[j]->getRank()) std::swap(arr[j],arr[j+1]);
    int groups=(n+19)/20;
    Section* sections=new Section[groups];
    for(int i=0;i<groups;++i) sections[i]=Section(std::to_string(mc)+"-"+char('A'+i));
    for(int i=0;i<n;++i) sections[i%groups]+*arr[i];
    for(int i=0;i<groups;++i) {
        std::cout<<"\nSection "<<sections[i].getSectionId()<<'\n';
        for(int j=0;j<sections[i].getStudentCount();++j) std::cout<<sections[i].getStudent(j)<<'\n';
    }
    delete[] sections;
    delete[] arr;
}
void UniversitySystem::majorReport() const {
    for(int m=0;m<3;++m) {
        int n=0,best=0;
        double sum=0;
        for(int i=0;i<cnt;++i) if(sts[i]->getMajorCode()==mjs[m].getCode() && sts[i]->getStatus()==Status::Confirmed) {
            if(!n || sts[i]->getRank()<best) best=sts[i]->getRank();
            sum+=sts[i]->getRank(); ++n;
        }
        std::cout<<mjs[m].getCode()<<" - "<<mjs[m].getName()<<" | Confirmed: "<<n<<" | Average rank: "<<(n?sum/n:0)<<" | Best rank: "<<(n?best:0)<<'\n';
    }
}
void UniversitySystem::allocateDormitories() {
    boys.clear(); girls.clear();
    Student** male=new Student*[cnt?cnt:1];
    Student** female=new Student*[cnt?cnt:1];
    int nm=0,nf=0;
    for(int i=0;i<cnt;++i) if(sts[i]->getStatus()==Status::Confirmed && sts[i]->getWantsDorm()) {
        if(sts[i]->getGender()==Gender::M) male[nm++]=sts[i];
        else female[nf++]=sts[i];
    }
    for(int i=0;i<nm-1;++i) for(int j=0;j<nm-i-1;++j) if(male[j+1]->getRank()<male[j]->getRank()) std::swap(male[j],male[j+1]);
    for(int i=0;i<nf-1;++i) for(int j=0;j<nf-i-1;++j) if(female[j+1]->getRank()<female[j]->getRank()) std::swap(female[j],female[j+1]);
    for(int i=0;i<nm;++i) boys.addStudent(*male[i]);
    for(int i=0;i<nf;++i) girls.addStudent(*female[i]);
    delete[] male; delete[] female;
    showDormitories();
}
void UniversitySystem::showDormitories() const {
    const Dormitory* ds[2]={&boys,&girls};
    for(int d=0;d<2;++d) {
        std::cout<<"\n"<<ds[d]->getName()<<" - Accepted: "<<ds[d]->getResidentCount()<<" - Waiting: "<<ds[d]->getWaitingCount()<<'\n';
        for(int i=0;i<ds[d]->getResidentCount();++i) std::cout<<"Accepted: "<<ds[d]->getResident(i)<<'\n';
        for(int i=0;i<ds[d]->getWaitingCount();++i) std::cout<<"Waiting: "<<ds[d]->getWaiting(i)<<'\n';
=======
#include "UniversityError.h"
#include <iostream>
#include <algorithm>

using namespace std;
UniversitySystem::UniversitySystem() : mjs{
    Major(11, "Computer Engineering", 40),
    Major(12, "Electrical Engineering", 40),
    Major(13, "Mechanical Engineering", 30)
}, cnt(0) {}

int UniversitySystem::majorIndex(int code) const {
    for (int i = 0; i < 3; ++i)
        if (mjs[i].getCode() == code) return i;
    return -1;
}

int UniversitySystem::findIndex(const string& nid) const {
    for (int i = 0; i < cnt; ++i)
        if (sts[i].getNationalId() == nid) return i;
    return -1;
}

void UniversitySystem::registerStudent(const Student& stu) {
    const string id = stu.getNationalId();
    const string name = stu.getFullName();
    const string ph = stu.getPhone();
    int m = majorIndex(stu.getMajorCode());
    if (id.size() != 10 || id.find_first_not_of("0123456789") != string::npos)
        throw UniversityError("National ID must contain exactly 10 digits.");
    if (findIndex(id) != -1) throw UniversityError("National ID already exists.");
    if (name.empty() || name.find(',') != string::npos)
        throw UniversityError("Name is invalid.");
    if (ph.size() != 11 || ph.substr(0, 2) != "09" ||
        ph.find_first_not_of("0123456789") != string::npos)
        throw UniversityError("Phone must contain 11 digits and start with 09.");
    if (stu.getRank() <= 0) throw UniversityError("Rank must be positive.");
    if (m == -1) throw UniversityError("Major code must be 11, 12 or 13.");
    int enr = 0;
    for (int i = 0; i < cnt; ++i)
        if (sts[i].getMajorCode() == stu.getMajorCode() &&
            sts[i].getStatus() != Status::Rejected) ++enr;
    if (enr >= mjs[m].getCapacity()) throw UniversityError("Major cap is full.");
    if (cnt == 100) throw UniversityError("Student storage is full.");
    sts[cnt++] = stu;
}

void UniversitySystem::confirmStudent(const string& nid) {
    int i = findIndex(nid);
    if (i == -1) throw UniversityError("Student not found.");
    if (sts[i].getStatus() != Status::Registered)
        throw UniversityError("Only registered sts can be ok.");
    sts[i].confirm();
}

void UniversitySystem::rejectStudent(const string& nid) {
    int i = findIndex(nid);
    if (i == -1) throw UniversityError("Student not found.");
    if (sts[i].getStatus() == Status::Rejected)
        throw UniversityError("Student is already rejected.");
    sts[i].setStatus(Status::Rejected);
}

const Student* UniversitySystem::searchStudent(const string& nid) const {
    int i = findIndex(nid);
    return i == -1 ? nullptr : &sts[i];
}

void UniversitySystem::listStudents() const {
    if (!cnt) cout << "No sts.\n";
    for (int i = 0; i < cnt; ++i) cout << sts[i] << '\n';
}

void UniversitySystem::buildSections(int mc) const {
    Student arr[100];
    int n = 0;
    if (majorIndex(mc) == -1) throw UniversityError("Invalid mj code.");
    for (int i = 0; i < cnt; ++i)
        if (sts[i].getMajorCode() == mc &&
            sts[i].getStatus() == Status::Confirmed) arr[n++] = sts[i];
    if (!n) {
        cout << "No ok sts for this mj.\n";
        return;
    }
    for (int i = 0; i < n - 1; ++i)
        for (int j = 0; j < n - i - 1; ++j)
            if (arr[j + 1] < arr[j]) swap(arr[j], arr[j + 1]);
    int grp = (n + 19) / 20;
    Section secs[5];
    for (int i = 0; i < grp; ++i)
        secs[i] = Section(to_string(mc) + "-" + char('A' + i));
    for (int i = 0; i < n; ++i) secs[i % grp] + arr[i];
    for (int i = 0; i < grp; ++i) {
        cout << "\nSection " << secs[i].getSectionId() << '\n';
        for (int j = 0; j < secs[i].getStudentCount(); ++j)
            cout << secs[i].getStudent(j) << '\n';
    }
}

void UniversitySystem::majorReport() const {
    for (int m = 0; m < 3; ++m) {
        int n = 0, best = 0;
        double sum = 0;
        for (int i = 0; i < cnt; ++i)
            if (sts[i].getMajorCode() == mjs[m].getCode() &&
                sts[i].getStatus() == Status::Confirmed) {
                if (!n || sts[i].getRank() < best) best = sts[i].getRank();
                sum += sts[i].getRank();
                ++n;
            }
        cout << mjs[m].getCode() << " - " << mjs[m].getName()
                  << " | Confirmed: " << n << " | Average rk: "
                  << (n ? sum / n : 0) << " | Best rk: " << (n ? best : 0) << '\n';
>>>>>>> origin/Ali
    }
}
