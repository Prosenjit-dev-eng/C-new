#include<iostream>
using namespace std;
// 9.Create an APPLICANT class with application id (auto generated as last id +1), name and score. Support must be there to receive applicant data, show applicant details and to find out number of applicants.
class APPLICANT{
    string name;
    float score;
    int app_id;
    static int last_id;
    static int cnt;
    public:
    APPLICANT(){
        app_id = ++last_id;
        cnt++;
    }
    void receiveData(string n, float s);
    void showDetails();
    static void noOfApplicants();// static shold be declared
};
int APPLICANT::last_id = 0;
int APPLICANT::cnt = 0;
void APPLICANT :: receiveData(string n, float s){
    name = n;
    score = s;
}
void APPLICANT::showDetails(){
    cout<<"Name of the applicant: "<<name<<" is with id: "<<app_id
    <<" & score is: "<<score<<endl;
}
void APPLICANT:: noOfApplicants(){
    cout<<"NUmber of applicabnts: "<<cnt<<endl;
} 
int main()
{
    APPLICANT A,B,C;
    A.receiveData("Prosenjit",87.1);
    A.showDetails();
    B.receiveData("Satwik",98.5);
    B.showDetails();
    C.receiveData("Rohit",91.5);
    C.showDetails();

    APPLICANT :: noOfApplicants();
    return 0;
}