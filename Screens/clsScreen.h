#pragma once

#include <iostream>
#include <string>
#include"../Core/clsBankUsers.h"
#include "../Global.h"
#include "../Lib/clsDate.h"
using namespace std;

class clsScreen
{
protected:
    static void _DrowScreenHeader(string Title, string SubTitle = "")
    {
        PrintDateToHerder();
        cout << "=======================================================================================\n";
        cout << "\t\t\t" << Title << endl;
        if (SubTitle != "")
        {
            cout << "\t\t\t " << SubTitle;
        }
        cout << "=======================================================================================\n";
    }

    static bool CheckAccessRights(clsBankUsers::enPermissions Permissions)
    {
        if (!CurrentUser.CheckAccessPermission(Permissions))
        {
            cout << "=======================================================================================\n";
            cout << "\t\t Access Denied! Contact Your Admin\n";
            cout << "=======================================================================================\n";
            return false;
        }
        else
            return true;
    }

    static void PrintDateToHerder()
    {
        cout << "_______________________________________________________________________________________\n";
        cout << " User : " << CurrentUser.getUserName() << endl;
        cout << " Date : " << clsDate::DateToString(clsDate::GetSystemDate())<<endl;
        cout << "_______________________________________________________________________________________\n";
    }
};
