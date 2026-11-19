#pragma once
#include <iostream>
#include <string>
#include "../../Core/clsBankUsers.h"
#include "../clsScreen.h"
#include "../../Core/clsMyFun.h"

using namespace std;

class clsDeleteUser : public clsScreen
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
    static void DeleteUser()
    {
        string Title = "\t  Delete User Screen";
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

        char Answer;
        cout << " Are you sure you want delete this User ? [ Yes (Y or y) : No (N or n) ] : ";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            if (User.Delete())
            {
                cout << "\n User Deleted Successfully :-)\n";
                _PrintUser(User);
            }
            else
            {
                cout << "\n Error User Was Not Deleted \n";
            }
        }
    }
};
