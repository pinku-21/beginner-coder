#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdio>
#include <limits>

using namespace std;

//------------------------
// Structure
//------------------------

struct Student
{
    int roll;
    string name;
    int age;
    string course;
    float marks;
};

//------------------------
// Function Declaration
//------------------------

void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

//------------------------
// Main Function
//------------------------

int main()
{
    int choice;

    do
    {
        cout << "\n==============================================";
        cout << "\n       STUDENT MANAGEMENT SYSTEM";
        cout << "\n==============================================";

        cout << "\n1. Add Student";
        cout << "\n2. Display Students";
        cout << "\n3. Search Student";
        cout << "\n4. Update Student";
        cout << "\n5. Delete Student";
        cout << "\n6. Exit";

        cout << "\n==============================================";

        cout << "\nEnter Your Choice : ";
        cin >> choice;

        while(cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid Input! Enter Again : ";
            cin >> choice;
        }

        switch(choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                cout << "\nThank You For Using Student Management System.\n";
                break;

            default:
                cout << "\nInvalid Choice.\n";
        }

    }while(choice!=6);

    return 0;
}
//------------------------
// Add Student Function
//------------------------

void addStudent()
{
    Student s, temp;
    bool found = false;

    ifstream infile("students.txt");

    cout << "\nEnter Roll Number : ";
    cin >> s.roll;

    // Check duplicate roll number
    while(infile >> temp.roll)
    {
        infile.ignore();
        getline(infile, temp.name, '|');
        infile >> temp.age >> temp.course >> temp.marks;

        if(temp.roll == s.roll)
        {
            found = true;
            break;
        }
    }

    infile.close();

    if(found)
    {
        cout << "\nRoll Number Already Exists!\n";
        return;
    }

    cin.ignore();

    cout << "Enter Full Name : ";
    getline(cin, s.name);

    cout << "Enter Age : ";
    cin >> s.age;

    while(s.age <= 0)
    {
        cout << "Invalid Age! Enter Again : ";
        cin >> s.age;
    }

    cout << "Enter Course : ";
    cin >> s.course;

    cout << "Enter Marks : ";
    cin >> s.marks;

    while(s.marks < 0 || s.marks > 100)
    {
        cout << "Marks should be between 0 and 100.\n";
        cout << "Enter Again : ";
        cin >> s.marks;
    }

    ofstream outfile("students.txt", ios::app);

    outfile << s.roll << " ";
    outfile << s.name << "|";
    outfile << s.age << " ";
    outfile << s.course << " ";
    outfile << s.marks << endl;

    outfile.close();

    cout << "\n========================================";
    cout << "\nStudent Added Successfully!";
    cout << "\n========================================\n";
}
//------------------------
// Display Students Function
//------------------------

void displayStudents()
{
    Student s;

    ifstream infile("students.txt");

    if(!infile)
    {
        cout << "\nNo Student Records Found!\n";
        return;
    }

    cout << "\n================================================================================\n";
    cout << left
         << setw(10) << "Roll"
         << setw(30) << "Name"
         << setw(10) << "Age"
         << setw(15) << "Course"
         << setw(10) << "Marks";
    cout << "\n================================================================================\n";

    while(infile >> s.roll)
    {
        infile.ignore();

        getline(infile, s.name, '|');

        infile >> s.age >> s.course >> s.marks;

        cout << left
             << setw(10) << s.roll
             << setw(30) << s.name
             << setw(10) << s.age
             << setw(15) << s.course
             << setw(10) << s.marks
             << endl;
    }

    infile.close();

    cout << "================================================================================\n";

    cout << "\nPress Enter to Continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}
//------------------------
// Search Student Function
//------------------------

void searchStudent()
{
    Student s;
    int roll;
    bool found = false;

    ifstream infile("students.txt");

    if(!infile)
    {
        cout << "\nNo Student Records Found!\n";
        return;
    }

    cout << "\nEnter Roll Number to Search : ";
    cin >> roll;

    while(infile >> s.roll)
    {
        infile.ignore();

        getline(infile, s.name, '|');

        infile >> s.age >> s.course >> s.marks;

        if(s.roll == roll)
        {
            cout << "\n=========== STUDENT FOUND ===========\n";

            cout << "Roll Number : " << s.roll << endl;
            cout << "Name        : " << s.name << endl;
            cout << "Age         : " << s.age << endl;
            cout << "Course      : " << s.course << endl;
            cout << "Marks       : " << s.marks << endl;

            found = true;
            break;
        }
    }

    infile.close();

    if(!found)
    {
        cout << "\nStudent Not Found!\n";
    }

    cout << "\nPress Enter to Continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}
//------------------------
// Update Student Function
//------------------------

void updateStudent()
{
    Student s;
    int roll;
    bool found = false;

    ifstream infile("students.txt");
    ofstream outfile("temp.txt");

    cout << "\nEnter Roll Number to Update : ";
    cin >> roll;

    cin.ignore();

    while(infile >> s.roll)
    {
        infile.ignore();

        getline(infile, s.name, '|');

        infile >> s.age >> s.course >> s.marks;

        if(s.roll == roll)
        {
            found = true;

            cout << "\nEnter New Name : ";
            getline(cin, s.name);

            cout << "Enter New Age : ";
            cin >> s.age;

            cout << "Enter New Course : ";
            cin >> s.course;

            cout << "Enter New Marks : ";
            cin >> s.marks;

            cin.ignore();
        }

        outfile << s.roll << " "
                << s.name << "|"
                << s.age << " "
                << s.course << " "
                << s.marks << endl;
    }

    infile.close();
    outfile.close();

    remove("students.txt");
    rename("temp.txt","students.txt");

    if(found)
        cout << "\nStudent Updated Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";

    cout << "\nPress Enter to Continue...";
    cin.get();
}
//------------------------
// Delete Student Function
//------------------------

void deleteStudent()
{
    Student s;
    int roll;
    bool found = false;

    ifstream infile("students.txt");
    ofstream outfile("temp.txt");

    if(!infile)
    {
        cout << "\nNo Student Records Found!\n";
        return;
    }

    cout << "\nEnter Roll Number to Delete : ";
    cin >> roll;

    while(infile >> s.roll)
    {
        infile.ignore();

        getline(infile, s.name, '|');

        infile >> s.age >> s.course >> s.marks;

        if(s.roll == roll)
        {
            found = true;
            continue;
        }

        outfile << s.roll << " "
                << s.name << "|"
                << s.age << " "
                << s.course << " "
                << s.marks << endl;
    }

    infile.close();
    outfile.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if(found)
        cout << "\nStudent Deleted Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";

    cout << "\nPress Enter to Continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}