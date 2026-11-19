#pragma once
#include <iostream>
#include"clsPerson.h"
using namespace std;

class clsEmployee : public clsPerson
{
private:
    string _Title;
    string _Department;
    int _Salary;

public:
    clsEmployee( string FirstName, string LastName, string Email, string Phone, string Title, string Department, int Salary)
        : clsPerson( FirstName, LastName, Email, Phone)
    {
        _Title = Title;
        _Department = Department;
        _Salary = Salary;
    }

    void setTitle(const string &Title)
    {
        _Title = Title;
    }
    string Title()
    {
        return _Title;
    }

    void setSalary(int Salary)
    {
        _Salary = Salary;
    }
    int Salary()
    {
        return _Salary;
    }

    void setDepartment(const string &Department)
    {
        _Department = Department;
    }
    string Department()
    {
        return _Department;
    }

    void Print()
    {
        cout << "\n Info : \n";
        cout << "_____________________________\n";
        cout << " First Name : " << getFirstName() << endl;
        cout << " Last Name  : " << getLastName() << endl;
        cout << " Full Name  : " << getFullName() << endl;
        cout << " Email      : " << getEmail() << endl;
        cout << " Phone      : " << getPhone() << endl;

        cout << " Title      : " << _Title << endl;
        cout << " Salary     : " << _Salary << endl;
        cout << " Department : " << _Department << endl;
        cout << "_____________________________\n\n";
    }
};