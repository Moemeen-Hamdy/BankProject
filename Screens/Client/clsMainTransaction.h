#pragma once
#include <iostream>
#include <string>
#include "../../Core/clsBankClients.h"
#include "../../Lib/clsInputvalidate.h"
#include "../clsMainScreen.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalanced.h"
#include "clsTransferScreen.h"
#include "clsShowTransferToFile.h"
#include "../clsScreen.h"

using namespace std;

class clsTransactionsMenue : public clsScreen
{
    enum enTransactionsMenue
    {

        Deposit = 1,
        Withdraw = 2,
        TotalBalances = 3,
        Transfer = 4,
        TransferLog = 5,
        MainMenueT = 6

    };

    static short _ReadTransactionsMenueOption()
    {
        cout << " Choose What do you want to do ? [1 to 6]? ";
        short Choose = clsInputValidate<short>::ReadNumberBetween(1, 6, " Enter Number between 1 to 6 : ");
        return Choose;
    }

    static void _GoBacktoTransactionsMenue()
    {
        cout << "\n\n Press any key to go back to Main Menue ... \n\n";
        system("pause>0");
        ShowTransactionsMenueScreen();
    }

    static void _ShowDepositScreen()
    {
        clsDepositScreen::ShowDepositScreen();
    }

    static void _ShowWithDrawScreen()
    {
        clsWithdraw::ShowWithdrawScreen();
    }

    static void _ShowTotalBalancedScreen()
    {
        clsTotalBalanced::ShowTotalBalanced();
    }

    static void _ShowTransferScreen()
    {
        clsTransferScreen::ShowTransferScreen();
    }

    static void _ShowTransferLogScreen()
    {
        clsShowTransferList::ShowLoginRegisterList();
    }

    static void _performTransactionsMenueOption(enTransactionsMenue TransactionsMenueOption)
    {
        switch (TransactionsMenueOption)
        {
        case enTransactionsMenue::Deposit:

            system("cls");
            _ShowDepositScreen();
            _GoBacktoTransactionsMenue();
            break;

        case enTransactionsMenue::Withdraw:
            system("cls");
            _ShowWithDrawScreen();
            _GoBacktoTransactionsMenue();
            break;

        case enTransactionsMenue::TotalBalances:
            system("cls");
            _ShowTotalBalancedScreen();
            _GoBacktoTransactionsMenue();
            break;

        case enTransactionsMenue::Transfer:
            system("cls");
            _ShowTransferScreen();
            _GoBacktoTransactionsMenue();
            break;

        case enTransactionsMenue::TransferLog:
            system("cls");
            _ShowTransferLogScreen();
            _GoBacktoTransactionsMenue();
            break;

        case enTransactionsMenue::MainMenueT:
            return;
        }
    }

public:
    static void ShowTransactionsMenueScreen()
    {
        if (!CheckAccessRights(clsBankUsers::enPermissions::pTransactions))
        {
            return;
        }
        system("cls");

        _DrowScreenHeader("Transactions Menue Screen");

        cout << "        [1] Deposit.\n";
        cout << "        [2] Withdraw.\n";
        cout << "        [3] Total Balances.\n";
        cout << "        [4] Transfer.\n";
        cout << "        [5] Transfer Log.\n";
        cout << "        [6] Main Menue.\n";

        _performTransactionsMenueOption((enTransactionsMenue)_ReadTransactionsMenueOption());
    }
};
