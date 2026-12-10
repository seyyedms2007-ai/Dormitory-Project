#include "../core/UniversitySystem/UniversitySystem.h"
#include "../core/UniversityError/UniversityError.h"
#include <iostream>
#include <limits>
#include <string>
using namespace std;
int main(){
    UniversitySystem sys;
    int ch;
    do{
        cout<<"\n=== SRTTU Lavizan - University Intake System (405) ===\n1. Register Student\n2. Confirm / Reject Student\n3. Search & List Students\n4. Build & Show Sections\n5. Major Report\n0. Exit\nChoice: ";
        if(!(cin>>ch)){if(cin.eof())break;cin.clear();cin.ignore(numeric_limits<streamsize>::max(),'\n');cout<<"Invalid choice.\n";continue;}
        try{
            if(ch==1){
                string id,nm,ph;char g;int rk,mj;
                cout<<"National ID: ";cin>>id;
                cout<<"Full name: ";cin>>ws;getline(cin,nm);
                cout<<"Gender (M/F): ";cin>>g;
                cout<<"Phone: ";cin>>ph;
                cout<<"Rank: ";cin>>rk;
                cout<<"Major code (11/12/13): ";cin>>mj;
                if(!cin||(g!='M'&&g!='F'))throw UniversityError("Invalid input.");
                sys.registerStudent(Student(id,nm,g=='M'?Gender::M:Gender::F,ph,rk,mj));
                cout<<"Student registered.\n";
            }else if(ch==2){
                string id;char a;
                cout<<"National ID: ";cin>>id;
                cout<<"Confirm or Reject (C/R): ";cin>>a;
                if(a=='C'||a=='c')sys.confirmStudent(id);
                else if(a=='R'||a=='r')sys.rejectStudent(id);
                else throw UniversityError("Invalid act.");
                cout<<"Operation completed.\n";
            }else if(ch==3){
                int md;cout<<"1. Search  2. List: ";cin>>md;
                if(md==1){
                    string id;cout<<"National ID: ";cin>>id;
                    const Student* st=sys.searchStudent(id);
                    if(st)cout<<*st<<'\n';else cout<<"Student not found.\n";
                }else if(md==2)sys.listStudents();
                else throw UniversityError("Invalid option.");
            }else if(ch==4){int cd;cout<<"Major code (11/12/13): ";cin>>cd;sys.buildSections(cd);}
            else if(ch==5)sys.majorReport();
            else if(ch!=0)throw UniversityError("Invalid choice.");
        }catch(const UniversityError& e){cout<<"Error: "<<e.getMessage()<<'\n';}
    }while(ch!=0);
    return 0;
}
