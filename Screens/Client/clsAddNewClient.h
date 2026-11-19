#pragma once
#include <iostream>
#include <string>
#include "../../Core/clsBankClients.h"
#include "../clsScreen.h"
#include "../../Core/clsMyFun.h"
using namespace std;

class clsAddNewClient : public clsScreen
{
private:
    static void _ReadClientInfo(clsBankClients &Client)
    {

        Client.setFirstName(clsMyFun::ReadString(" Enter First Name : "));

        Client.setLastName(clsMyFun::ReadString(" Enter Last Name : "));

        Client.setEmail(clsMyFun::ReadString(" Enter Email : "));

        Client.setPhone(clsMyFun::ReadString(" Enter Phone : "));

        Client.setPinCode(clsMyFun::ReadString(" Enter PinCode : "));

        Client.setBalanced(clsMyFun::ReadFloatNumber((" Enter Balanced : ")));
    }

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
    static void AddNewClient()
    {

        if (!CheckAccessRights(clsBankUsers::enPermissions::pAddClient))
        {
            return;
        }
        string Title = "\t  Add Client Screen";
        _DrowScreenHeader(Title);

        string AccountNumber = "";
        AccountNumber = clsMyFun::ReadString(" Pleas Enter Client Account Number : ");

        while (clsBankClients::IsClientExits(AccountNumber))
        {
            cout << "\n Account Number Is Already User, choose another one : \n";
            AccountNumber = clsMyFun::ReadString(" Pleas Enter Client Account Number : ");
        }
        clsBankClients NewClient = clsBankClients::getAddNewClientObject(AccountNumber);

        cout << "\n Add Client Info \n";
        cout << "--------------------------\n";
        _ReadClientInfo(NewClient);
        clsBankClients::enSaveResults SaveResult;

        SaveResult = NewClient.Save();

        switch (SaveResult)
        {
        case clsBankClients::enSaveResults::svSucceeded:
        {
            cout << " Account Updated Successfully :-)\n";
            _PrintClient(NewClient);
            break;
        }
        case clsBankClients::enSaveResults::svFailedEmptyObject:
        {
            cout << " Error Account Was Not Saved Because  It's Empty \n";

            break;
        }
        }
    }
};
