#pragma once
#include <iostream>
#include <string>
#include "clsSaveLoginRegisterToFile.h"
#include <iomanip>
#include "../clsScreen.h"

using namespace std;

class clsShowLoginList : public clsScreen
{
private:
    static void _PrintLoginRegisterLine(clsBankUsers::stLoginRegisterRecord LoginRegister)
    {

        cout << "| " << left << setw(25) << LoginRegister.DateTime;
        cout << "| " << left << setw(15) << LoginRegister.UserName;
        cout << "| " << left << setw(15) << LoginRegister.Permissions;
    }

public:
    static void ShowLoginRegisterList()
    {

        if (!CheckAccessRights(clsBankUsers::enPermissions::pLoginRegister))
        {
            return;
        }

        vector<clsBankUsers::stLoginRegisterRecord> vLoginRegister = clsBankUsers::GetLoginRegisterList();

        string Title = "\t Login Register List Screen";
        string SubTitle = "\t (" + to_string(vLoginRegister.size()) + ") User(s) \n";
        _DrowScreenHeader(Title, SubTitle);
        cout << "______________________________________________________________________________________________________________\n"
             << endl;
        cout << "| " << left << setw(25) << "Date Time";
        cout << "| " << left << setw(15) << "User Name";
        cout << "| " << left << setw(15) << "Permissions";
        cout << "\n______________________________________________________________________________________________________________\n"
             << endl;
        if (vLoginRegister.size() == 0)
            cout << "\n \t\tNo User Available is the System!\n";
        else
        {
            for (clsBankUsers::stLoginRegisterRecord Record : vLoginRegister)
            {
                _PrintLoginRegisterLine(Record);
                cout << endl;
            }
            cout << "\n______________________________________________________________________________________________________________\n"
                 << endl;
        }
    }
};
