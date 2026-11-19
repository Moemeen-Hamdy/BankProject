#pragma once
#include <iostream>
#include <string>
#include "../../Core/clsBankUsers.h"
#include "../clsScreen.h"
#include "../../Core/clsMyFun.h"
using namespace std;

class clsUpdateUser : public clsScreen
{
private:
    static void _ReadUserInfo(clsBankUsers &User)
    {

        User.setFirstName(clsMyFun::ReadString(" Enter First Name : "));

        User.setLastName(clsMyFun::ReadString(" Enter Last Name : "));

        User.setEmail(clsMyFun::ReadString(" Enter Email : "));

        User.setPhone(clsMyFun::ReadString(" Enter Phone : "));

        User.setPassword(clsMyFun::ReadString(" Enter Password : "));

        User.setPermissions(_ReadPermissionsToSet());
    }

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

    static int _ReadPermissionsToSet()
    {
        char Answer = 'n';
        short Permissions = 0;

        cout << "\n Do you want to give Full Access ? [ Yes (Y or y) : No (N or n) ] : ";
        cin >> Answer;
        if (toupper(Answer) == 'Y')

            Permissions |= clsBankUsers::enPermissions::pAll;

        else
        {
            cout << "\n Show Client List ? [ Yes (Y or y) : No (N or n) ] : ";
            cin >> Answer ;
            if (toupper(Answer) == 'Y')
                Permissions |= clsBankUsers::enPermissions::pListClient;

            cout << "\n Add New Client ? [ Yes (Y or y) : No (N or n) ] : ";
            cin >> Answer;
            if (toupper(Answer) == 'Y')
                Permissions |= clsBankUsers::enPermissions::pAddClient;

            cout << "\n Delete Client ? [ Yes (Y or y) : No (N or n) ] : ";
            cin >> Answer;
            if (toupper(Answer) == 'Y')
                Permissions |= clsBankUsers::enPermissions::pDeleteClient;

            cout << "\n Update Client ? [ Yes (Y or y) : No (N or n) ] : ";
            cin >> Answer;
            if (toupper(Answer) == 'Y')
                Permissions |= clsBankUsers::enPermissions::pUpdateClient;

            cout << "\n Fiend Client ? [ Yes (Y or y) : No (N or n) ] : ";
            cin >> Answer;
            if (toupper(Answer) == 'Y')
                Permissions |= clsBankUsers::enPermissions::pFindClient;

            cout << "\n Transactions ? [ Yes (Y or y) : No (N or n) ] : ";
            cin >> Answer;
            if (toupper(Answer) == 'Y')
                Permissions |= clsBankUsers::enPermissions::pTransactions;

            cout << "\n Manage Users ? [ Yes (Y or y) : No (N or n) ] : ";
            cin >> Answer;
            if (toupper(Answer) == 'Y')
                Permissions |= clsBankUsers::enPermissions::pManageUsers;

            cout << "\n Login Register ? [ Yes (Y or y) : No (N or n) ] : ";
            cin >> Answer;
            if (toupper(Answer) == 'Y')
                Permissions |= clsBankUsers::enPermissions::pLoginRegister;
        }
        return Permissions;
    }

public:
    static void ShowUpdateUser()
    {
        string Title = "\t  Update User Screen";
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

        cout << "\n Update User Info \n";
        cout << "--------------------------\n";
        _ReadUserInfo(User);
        clsBankUsers::enSaveResults SaveResult;

        SaveResult = User.Save();

        switch (SaveResult)
        {
        case clsBankUsers::enSaveResults::svSucceeded:
        {
            cout << " Account Updated Successfully :-)\n";
            _PrintUser(User);
            break;
        }
        case clsBankUsers::enSaveResults::svFailedEmptyObject:
        {
            cout << " Error Account Was Not Saved Because  It's Empty \n";

            break;
        }
        }
    }
};
