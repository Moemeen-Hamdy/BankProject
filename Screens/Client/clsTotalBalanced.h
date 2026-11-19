#pragma once
#include <iostream>
#include <string>
#include "../../Core/clsBankClients.h"
#include "../clsScreen.h"
#include "../../Core/clsMyFun.h"
#include "../../Lib/clsUtility.h"
#include <iomanip>

using namespace std;

class clsTotalBalanced : public clsScreen
{
private:
    static void _PrintClientRecordMain(clsBankClients Client)
    {

        cout << "| " << left << setw(15) << Client.getAccountNumber();
        cout << "| " << left << setw(20) << Client.getFullName();
        cout << "| " << left << setw(15) << Client.getBalanced();
    }

public:
    static void ShowTotalBalanced()
    {
        vector<clsBankClients> vClient = clsBankClients::GetClientList();

        string Title = "\t Client List";
        string SubTitle = "\t (" + to_string(vClient.size()) + ") Client(s) \n";

        _DrowScreenHeader(Title, SubTitle);        cout << "\t\t\t   Client List (" << vClient.size() << ") Client(s) \n";
        cout << "_______________________________________________________________________________________\n"
             << endl;
        cout << "| " << left << setw(15) << "Account Number";
        cout << "| " << left << setw(20) << "Client Name";
        cout << "| " << left << setw(15) << "Balanced";
        cout << "\n_______________________________________________________________________________________\n"
             << endl;

        if (vClient.size() == 0)
            cout << "\n \t\tNo Client Available is the System!\n";

        else
        {
            for (clsBankClients Client : vClient)
            {
                _PrintClientRecordMain(Client);
                cout << endl;
            }
            cout << "\n_______________________________________________________________________________________\n"
                 << endl;
        }

        double TotalBalanced = clsBankClients::GetTotalBalanced();

        cout << "\n_______________________________________________________________________________________\n";

        cout << "\t\t Total Balanced : " << TotalBalanced << endl;
        cout << "\t\t Total Balanced to text : (" << clsUtil::NumbertoText(TotalBalanced) << ")\n";

        cout << "\n_______________________________________________________________________________________\n";
    }
};
