#pragma once
#include <iostream>
#include <string>
#include "../../Core/clsBankClients.h"
#include "../clsScreen.h"
#include "../../Core/clsMyFun.h"

using namespace std;

class clsDeleteClient : public clsScreen
{

    static void _PrintClient(clsBankClients Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << Client.getFirstName();
        cout << "\nLastName    : " << Client.getLastName();
        cout << "\nFull Name   : " << Client.getFullName();
        cout << "\nEmail       : " << Client.getEmail();
        cout << "\nPhone       : " << Client.getPhone();
        cout << "\nAcc. Number : " << Client.getAccountNumber();
        cout << "\nPassword    : " << Client.getPinCode();
        cout << "\nBalance     : " << Client.getBalanced();
        cout << "\n___________________\n";
    }

public:
    static void DeleteClient()
    {

        if (!CheckAccessRights(clsBankUsers::enPermissions::pDeleteClient))
        {
            return;
        }

        string Title = "\t  Delete Client Screen";
        _DrowScreenHeader(Title);

        string AccountNumber = "";
        AccountNumber = clsMyFun::ReadString(" Enter Account Number : ");

        while (!clsBankClients::IsClientExits(AccountNumber))
        {
            cout << "\n Account Number Is Not Found, choose another one : \n";
            AccountNumber = clsMyFun::ReadString(" Enter Account Number : ");
        }

        clsBankClients Client = clsBankClients::Find(AccountNumber);
        _PrintClient(Client);

        char Answer='n';
        cout << " Are you sure you want delete this client ? [ Yes (Y or y) : No (N or n) ] : ";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            if (Client.Delete())
            {
                cout << "\n Client Deleted Successfully :-)\n";
                _PrintClient(Client);
            }
            else
            {
                cout << "\n Error Client Was Not Deleted \n";
            }
        }
    }
};
