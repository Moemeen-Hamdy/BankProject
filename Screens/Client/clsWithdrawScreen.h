#pragma once
#include <iostream>
#include <string>
#include "../../Core/clsBankClients.h"
#include "../../Lib/clsInputvalidate.h"
#include "../clsMainScreen.h"

using namespace std;

class clsWithdraw : public clsScreen

{
private:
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

    static string _ReadAccountNumber()
    {
        string AccountNumber = "";
        AccountNumber = clsMyFun::ReadString(" Enter Account Number : ");

        return AccountNumber;
    }

public:
    static void ShowWithdrawScreen()
    {
        _DrowScreenHeader("Withdraw Screen ");

        string AccountNumber = "";
        while (!clsBankClients::IsClientExits(AccountNumber))
        {
            cout << "\n Client With [" << AccountNumber << "] dose not foid : \n";
            AccountNumber = _ReadAccountNumber();
        }

        clsBankClients Client = clsBankClients::Find(AccountNumber);
        _PrintClient(Client);

        double Amount = 0;
        cout << " Please enter Amount Number : ";
        Amount = clsInputValidate<double>::ReadNumber();

        cout << " Are you sure you want to perform this transaction? ";
        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {
            if (Client.Withdraw(Amount))
            {
                cout << " Amount Withdraw Successfully. \n";
                cout << " New Balanced is : " << Client.getBalanced();
            }
            else
            {
                cout << "\n Connot Withdraw, Insufficient Balanced! \n ";
                cout << " Amount Withdraw Is : " << Amount << endl;
                cout << " Your Balanced Is : " << Client.getBalanced();
            }
        }
        else
        {
            cout << "\n Operation was cancelled.\n";
        }
    }
};
