#pragma once
#include <iostream>
#include <string>
#include <iomanip>
#include "clsTransferScreen.h"
#include "../clsScreen.h"

using namespace std;

class clsShowTransferList : public clsScreen
{
private:
    static void _PrintTransferLine(clsBankClients::stTransferRecord TransferRecord)
    {

        cout << "| " << left << setw(21) << TransferRecord.DateTime;
        cout << "| " << left << setw(10) << TransferRecord.SourceClient;
        cout << "| " << left << setw(10) << TransferRecord.DestinationClient;
        cout << "| " << left << setw(10) << TransferRecord.Amount;
        cout << "| " << left << setw(10) << TransferRecord.SourceBalanced;
        cout << "| " << left << setw(10) << TransferRecord.DestinationBalanced;
        cout << "| " << left << setw(10) << TransferRecord.UserName;
    }
public:
    static void ShowLoginRegisterList()
    {

       vector<clsBankClients::stTransferRecord> vTransferRecord = clsBankClients::GetTransferList();

        string Title = "\t Transfer Log List Screen";
        string SubTitle = "\t (" + to_string(vTransferRecord.size()) + ") User(s) \n";
        _DrowScreenHeader(Title, SubTitle);
        cout << "______________________________________________________________________________________________________________\n"
             << endl;
        cout << "| " << left << setw(21) << "Date Time";
        cout << "| " << left << setw(10) << "S.Client";
        cout << "| " << left << setw(10) << "D.Client";
        cout << "| " << left << setw(10) << "Amount";
        cout << "| " << left << setw(10) << "S.Balanced";
        cout << "| " << left << setw(10) << "D.Balanced";
        cout << "| " << left << setw(10) << "User Name";
        cout << "\n______________________________________________________________________________________________________________\n"
             << endl;
        if (vTransferRecord.size() == 0)
            cout << "\n \t\tNo User Available is the System!\n";
        else
        {
            for (clsBankClients::stTransferRecord Record : vTransferRecord)
            {
                _PrintTransferLine(Record);
                cout << endl;
            }
            cout << "\n______________________________________________________________________________________________________________\n"
                 << endl;
        }
    }
};
