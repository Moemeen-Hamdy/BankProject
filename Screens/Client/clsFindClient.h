#pragma once
#include <iostream>
#include <string>
#include "../../Core/clsBankClients.h"
#include "../clsScreen.h"
#include "../../Core/clsMyFun.h"
using namespace std;

class clsFindClient : public clsScreen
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
    static void ShowFindClient()
    {
        if (!CheckAccessRights(clsBankUsers::enPermissions::pFindClient))
        {
            return;
        }

        string Title = "\t  Find Client Screen";
        _DrowScreenHeader(Title);

        string AccountNumber = "";
        AccountNumber = clsMyFun::ReadString(" Pleas Enter Client Account Number : ");

        while (!clsBankClients::IsClientExits(AccountNumber))
        {
            cout << "\n Account Number Is Not Found, choose another one : \n";
            AccountNumber = clsMyFun::ReadString(" Pleas Enter Client Account Number : ");
        }
        clsBankClients Client1 = clsBankClients::Find(AccountNumber);
        _PrintClient(Client1);
    }
};
