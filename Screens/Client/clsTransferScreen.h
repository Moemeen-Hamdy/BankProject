#pragma once
#include <iostream>
#include <string>
#include "../../Core/clsBankClients.h"
#include "../../Lib/clsInputvalidate.h"
#include "../clsMainScreen.h"
#include"../../Global.h"
using namespace std;

class clsTransferScreen : public clsScreen
{
private:
    static void _PrintClient(clsBankClients Client)
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFull Name   : " << Client.getFullName();
        cout << "\nAcc. Number : " << Client.getAccountNumber();
        cout << "\nBalance     : " << Client.getBalanced();
        cout << "\n___________________\n";
    }

    static string _ReadAccountNumber(string Massage)
    {
        string AccountNumber = "";
        AccountNumber = clsMyFun::ReadString(Massage);

        return AccountNumber;
    }

public:
    static void ShowTransferScreen()
    {
        _DrowScreenHeader("Transfer Screen ");

        string AccountNumber = _ReadAccountNumber(" Enter Account Number To Transfer From : ");
        while (!clsBankClients::IsClientExits(AccountNumber))
        {
            cout << "\n Client With [" << AccountNumber << "] dose not foid : \n";
            AccountNumber = _ReadAccountNumber(" Enter Again Account Number To Transfer From : ");
        }

        clsBankClients SourceClient = clsBankClients::Find(AccountNumber);
        _PrintClient(SourceClient);

        AccountNumber = _ReadAccountNumber(" Enter Account Number To Transfer To : ");
        while (!clsBankClients::IsClientExits(AccountNumber))
        {
            cout << "\n Client With [" << AccountNumber << "] dose not foid : \n";
            AccountNumber = _ReadAccountNumber(" Enter Again Account Number To Transfer To : ");
        }

        clsBankClients DestinationClient = clsBankClients::Find(AccountNumber);
        _PrintClient(DestinationClient);

        double Amount = 0;
        cout << " Enter Transfer Amount : ";
        Amount = clsInputValidate<double>::ReadNumber();

        cout << " Are you sure you want to perform this transaction? ";
        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {
            if (SourceClient.Transfer(Amount, DestinationClient,CurrentUser.getUserName()))
            {
                cout << " Transfer done Successfully. \n";
            }
            else
            {
                cout << "\n Transfer Failed.\n";
            }
        }
        _PrintClient(SourceClient);
        _PrintClient(DestinationClient);
    }
};