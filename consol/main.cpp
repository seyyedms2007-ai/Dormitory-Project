#include "../core/UniversitySystem/UniversitySystem.h"
#include "../core/UniversityError/UniversityError.h"
#include "../core/Employee/Employee.h"
#include <iostream>
#include <limits>
#include <string>
int main() {
    UniversitySystem sys;
    Employee employee("","Administrator","","0001","admin");
    std::string code,password;
    std::cout<<"Employee code: ";
    std::cin>>code;
    std::cout<<"Password: ";
    std::cin>>password;
    if(!employee.login(code,password)) {
        std::cout<<"Login failed.\n";
        return 0;
    }
    int ch=0;
    do {
        std::cout<<"\n=== SRTTU Lavizan - University Intake System (405) ===\n1. Register Student\n2. Confirm / Reject Student\n3. Search & List Students\n4. Build & Show Sections\n5. Major Report\n6. Add Document\n7. Allocate Lavizan Dorms\n0. Exit\nChoice: ";
        if(!(std::cin>>ch)) {
            if(std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
            std::cout<<"Invalid choice.\n";
            continue;
        }
        try {
            if(ch==1) {
                std::string id,name,phone;
                char gender,dorm;
                int rank,major;
                std::cout<<"National ID: "; std::cin>>id;
                std::cout<<"Full name: "; std::cin>>std::ws; std::getline(std::cin,name);
                std::cout<<"Gender (M/F): "; std::cin>>gender;
                std::cout<<"Phone: "; std::cin>>phone;
                std::cout<<"Rank: "; std::cin>>rank;
                std::cout<<"Major code (11/12/13): "; std::cin>>major;
                std::cout<<"Wants dorm (Y/N): "; std::cin>>dorm;
                if(!std::cin || (gender!='M' && gender!='F') || (dorm!='Y' && dorm!='y' && dorm!='N' && dorm!='n'))
                    throw InvalidInputError("Invalid input.");
                sys.registerStudent(Student(id,name,gender=='M'?Gender::M:Gender::F,phone,rank,major,dorm=='Y'||dorm=='y'));
                std::cout<<"Student registered.\n";
            } else if(ch==2) {
                std::string id;
                char action;
                std::cout<<"National ID: "; std::cin>>id;
                std::cout<<"Confirm or Reject (C/R): "; std::cin>>action;
                if(action=='C'||action=='c') sys.confirmStudent(id);
                else if(action=='R'||action=='r') sys.rejectStudent(id);
                else throw InvalidInputError("Invalid action.");
                std::cout<<"Operation completed.\n";
            } else if(ch==3) {
                int mode;
                std::cout<<"1. Search  2. List: "; std::cin>>mode;
                if(mode==1) {
                    std::string id;
                    std::cout<<"National ID: "; std::cin>>id;
                    const Student* s=sys.searchStudent(id);
                    if(s) std::cout<<*s<<'\n';
                    else std::cout<<"Student not found.\n";
                } else if(mode==2) sys.listStudents();
                else throw InvalidInputError("Invalid option.");
            } else if(ch==4) {
                int major;
                std::cout<<"Major code (11/12/13): "; std::cin>>major;
                sys.buildSections(major);
            } else if(ch==5) sys.majorReport();
            else if(ch==6) {
                std::string id;
                int type;
                std::cout<<"National ID: "; std::cin>>id;
                std::cout<<"1. National Card  2. Diploma: "; std::cin>>type;
                if(type==1) {
                    std::string number;
                    std::cout<<"Card number: "; std::cin>>number;
                    sys.addNationalCard(id,number);
                } else if(type==2) {
                    double average;
                    int year;
                    std::cout<<"Average: "; std::cin>>average;
                    std::cout<<"Graduation year: "; std::cin>>year;
                    if(!std::cin) throw InvalidInputError("Invalid diploma data.");
                    sys.addDiploma(id,average,year);
                } else throw InvalidInputError("Invalid document type.");
                std::cout<<"Document added.\n";
            } else if(ch==7) sys.allocateDormitories();
            else if(ch!=0) throw InvalidInputError("Invalid choice.");
        } catch(const UniversityError& e) {
            std::cout<<"Error: "<<e.getMessage()<<'\n';
        }
    } while(ch!=0);
    return 0;
}
