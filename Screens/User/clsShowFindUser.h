#pragma once
#include <iostream>
#include <string>
#include "../clsScreen.h"
#include "../../Core/clsMyFun.h"
#include"../../Core/clsBankUsers.h"
using namespace std;

class clsFindUser : public clsScreen
{
private:

    static void _PrintUser(clsBankUsers User)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << User.getFirstName();
        cout << "\nLastName    : " << User.getLastName();
        cout << "\nFull Name   : " << User.getFullName();
        cout << "\nEmail       : " << User.getEmail();
        cout << "\nPhone       : " << User.getPhone();
        cout << "\nUser Name   : " << User.getUserName();
        cout << "\nPassword    : " << User.getPassword();
        cout << "\nPermissions : " << User.getPermissions();
        cout << "\n___________________\n";
    }

public:
    static void ShowFindUser()
    {
        string Title = "\t  Find User Screen";
        _DrowScreenHeader(Title);

        string UserName = "";
        UserName = clsMyFun::ReadString(" Pleas Enter User Name : ");

        while (!clsBankUsers::IsUserExits(UserName))
        {
            cout << "\n User Name Is Already User, choose another one : \n";
            UserName = clsMyFun::ReadString(" Pleas Enter User Name : ");
        }
        clsBankUsers User = clsBankUsers::Find(UserName);
        _PrintUser(User);
    }
};
