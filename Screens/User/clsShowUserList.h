#pragma once
#include <iostream>
#include <string>
#include "../../Core/clsBankUsers.h"
#include "../clsScreen.h"
#include "../../Core/clsMyFun.h"
#include"../../Lib/clsUtility.h"
#include <iomanip>

using namespace std;

class clsShowUserList : public clsScreen
{
private:
    static void _PrintUserRecordLine(clsBankUsers User)
    {

        cout << "| " << left << setw(15) << User.getUserName();
        cout << "| " << left << setw(20) << User.getFullName();
        cout << "| " << left << setw(25) << User.getEmail();
        cout << "| " << left << setw(15) << User.getPhone();
        cout << "| " << left << setw(15) << User.getPassword();
        cout << "| " << left << setw(15) << User.getPermissions();
    }


public:
    static void ShowAllUserList()
    {
        vector<clsBankUsers> vUser = clsBankUsers::GetUserList();

        string Title = "\t User List Screen";
        string SubTitle = "\t (" + to_string(vUser.size()) + ") User(s) \n";
        _DrowScreenHeader(Title, SubTitle);
        cout << "______________________________________________________________________________________________________________\n"
             << endl;
        cout << "| " << left << setw(15) << "User Name";
        cout << "| " << left << setw(20) << "Full Name";
        cout << "| " << left << setw(25) << "Email";
        cout << "| " << left << setw(15) << "Phone";
        cout << "| " << left << setw(15) << "Password";
        cout << "| " << left << setw(15) << "Permissions";
        cout << "\n______________________________________________________________________________________________________________\n"
             << endl;
        if (vUser.size() == 0)
            cout << "\n \t\tNo User Available is the System!\n";
        else
        {
            for (clsBankUsers User : vUser)
            {
                _PrintUserRecordLine(User);
                cout << endl;
            }
            cout << "\n______________________________________________________________________________________________________________\n"
                 << endl;
        }
    }
};
