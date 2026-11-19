#pragma once
#include <iostream>
#include <string>
#include "../../Core/clsBankClients.h"
#include "../clsScreen.h"
#include <iomanip>

using namespace std;

class clsShowClientList : public clsScreen
{
private:
    static void _PrintClientRecordLine(clsBankClients Client)
    {

        cout << "| " << left << setw(15) << Client.getAccountNumber();
        cout << "| " << left << setw(20) << Client.getFullName();
        cout << "| " << left << setw(25) << Client.getEmail();
        cout << "| " << left << setw(15) << Client.getPhone();
        cout << "| " << left << setw(15) << Client.getPinCode();
        cout << "| " << left << setw(15) << Client.getBalanced();
    }

public:
    static void ShowAllClientList()
    {


        if (!CheckAccessRights(clsBankUsers::enPermissions::pListClient))
        {
            return;
        }

        vector<clsBankClients> vClient = clsBankClients::GetClientList();

        string Title = "\t Client List Screen";
        string SubTitle = "\t (" + to_string(vClient.size()) + ") Client(s) \n";

        _DrowScreenHeader(Title, SubTitle);
        cout << "______________________________________________________________________________________________________________\n"
             << endl;
        cout << "| " << left << setw(15) << "Account Number";
        cout << "| " << left << setw(20) << "Client Name";
        cout << "| " << left << setw(25) << "Email";
        cout << "| " << left << setw(15) << "Phone";
        cout << "| " << left << setw(15) << "Pin Code";
        cout << "| " << left << setw(15) << "Balanced";
        cout << "\n______________________________________________________________________________________________________________\n"
             << endl;
        if (vClient.size() == 0)
            cout << "\n \t\tNo Client Available is the System!\n";
        else
        {
            for (clsBankClients Client : vClient)
            {
                _PrintClientRecordLine(Client);
                cout << endl;
            }
            cout << "\n______________________________________________________________________________________________________________\n"
                 << endl;
        }
    }
};
