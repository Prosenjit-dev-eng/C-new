#include<iostream>
using namespace std;
// 10.	Design a STUDENT class to store roll, name, course, admission date and marks in 5 subjects. Provide methods corresponding to admission (marks are not available then), receiving marks and preparing mark sheet. Support must be there to show the number of students who have taken admission.

class STUDENT{
    int roll;
    string name;
    string course;
    string admission_date;
    int marks[5];
    static int cnt;// bcz->the number of students who have taken admission.
    public:
    STUDENT(int r, string n, string c, string d){
        roll = r;
        name = n;
        course = c;
        admission_date = d;

        // (marks are not available then), we initialize it with -1
        for (int i = 0; i < 5; i++)
        {
            marks[i] = -1;
        }
        
        cnt++;
    }
    void receiveMarks();
    void marksSheet();
    static void noOfStudents(); 

};

int STUDENT::cnt = 0;
void STUDENT:: receiveMarks(){
    cout<<"Enter marks for student: "<<name<<endl;
    for (int i = 0; i < 5; i++)
    {
        cout<<"Subject: "<<i+1<<": ";
        cin>>marks[i];
    }
    
}
void STUDENT::marksSheet(){
        cout << "\n----- MARK SHEET -----\n";
        cout << "Roll No.: " << roll << endl;
        cout << "Name: " << name << endl;
        cout << "Course: " << course << endl;
        cout << "Admission Date: " << admission_date << endl;

        int total = 0;
        for (int i = 0; i < 5; i++)
        {
            total += marks[i];
        }
        // Total marks
        cout<<"Total marks: "<<total<<endl;
        // Average marks
        float av = (float)total/5.0;
        cout<<"Average marks: "<<av<<endl;

        if (av >= 90)
            cout << "Grade: A+\n";
        else if (av >= 75)
            cout << "Grade: A\n";
        else if (av >= 60)
            cout << "Grade: B\n";
        else if (av >= 45)
            cout << "Grade: C\n";
        else
            cout << "Grade: F\n";
}

void STUDENT::noOfStudents(){
    cout<<"Number of students are: "<<cnt<<endl;
}

int main(){
        STUDENT s1(1, "Rahul", "BSc", "06-10-2025");
    STUDENT s2(2, "Priya", "BA", "07-10-2025");

    STUDENT::noOfStudents();  // show number of students admitted

    s1.receiveMarks();
    s1.marksSheet();

    s2.receiveMarks();
    s2.marksSheet();
    return 0;
}