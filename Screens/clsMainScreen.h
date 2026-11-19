#pragma once

#include <iostream>
#include "../Lib/clsInputvalidate.h"
#include "clsScreen.h"
#include "Client/clsShowClientsList.h"
#include "Client/clsAddNewClient.h"
#include "Client/clsUpdateClient.h"
#include "Client/clsDeleteClient.h"
#include "Client/clsFindClient.h"
#include "Client/clsMainTransaction.h"
#include "User/clsMainManageUser.h"
#include "User/clsShowLoginRegisterToFile.h"
#include "clsLoginScreen.h"
#include "Currencies/clsMainCurrencyScreen.h"
using namespace std;

class clsMainScreen : public clsScreen
{
private:
    enum enMainMenueOption
    {
        ShowClientList = 1,
        AddNewClient = 2,
        DeleteClient = 3,
        UpdateClientInfo = 4,
        FiendClient = 5,
        Transactions = 6,
        ManageUsers = 7,
        LoginRegister = 8,
        Currency = 9,
        LogoutScreen = 10
    };

    static short _ReadMainMenueOption()
    {
        cout << " Choose What do you want to do ? [1 to 10]? ";
        short Choose = clsInputValidate<short>::ReadNumberBetween(1, 10, " Enter Number between 1 to 10 : ");
        return Choose;
    }

    static void _GoBacktoMainMenue()
    {
        cout << "\n\n Press any key to go back to Main Menue ... \n\n";
        system("pause>0");
        ShowMainMenueScreen();
    }

    static void _ShowAllClientScreen()
    {
        clsShowClientList::ShowAllClientList();
    }

    static void _ShowAddNewClientScreen()
    {
        clsAddNewClient::AddNewClient();
    }

    static void _ShowDeleteClientScreen()
    {
        clsDeleteClient::DeleteClient();
    }

    static void _ShowUpDateClientScreen()
    {
        clsUpdateClient::UpdateClient();
    }

    static void _ShowFindClientScreen()
    {
        clsFindClient::ShowFindClient();
    }

    static void _ShowTransactionsMenue()
    {
        clsTransactionsMenue::ShowTransactionsMenueScreen();
    }

    static void _ShowManageUserMenue()
    {
        clsMangeUser::ShowMangeUserMain();
    }

    static void _ShowCurrencyMenue()
    {
        clsCurrencyMenue::ShowCurrencyMenueScreen();
    }

    static void _ShowLoginRegister()
    {
        clsShowLoginList::ShowLoginRegisterList();
    }

    static void _ShowLogoutScreen()
    {

        CurrentUser = clsBankUsers::Find("", "");
    }

    static void _PerformMainMenueOption(enMainMenueOption MainMenueOption)
    {

        switch (MainMenueOption)
        {
        case enMainMenueOption::ShowClientList:
            system("cls");
            _ShowAllClientScreen();
            _GoBacktoMainMenue();
            break;
        case enMainMenueOption::AddNewClient:
            system("cls");
            _ShowAddNewClientScreen();
            _GoBacktoMainMenue();
            break;
        case enMainMenueOption::DeleteClient:
            system("cls");
            _ShowDeleteClientScreen();
            _GoBacktoMainMenue();
            break;
        case enMainMenueOption::UpdateClientInfo:
            system("cls");
            _ShowUpDateClientScreen();
            _GoBacktoMainMenue();
            break;
        case enMainMenueOption::FiendClient:
            system("cls");
            _ShowFindClientScreen();
            _GoBacktoMainMenue();
            break;
        case enMainMenueOption::Transactions:
            system("cls");
            _ShowTransactionsMenue();
            _GoBacktoMainMenue();
            break;
        case enMainMenueOption::ManageUsers:
            system("cls");
            _ShowManageUserMenue();
            _GoBacktoMainMenue();
            break;
        case enMainMenueOption::LoginRegister:
            system("cls");
            _ShowLoginRegister();
            _GoBacktoMainMenue();
            break;
        case enMainMenueOption::Currency:
            system("cls");
            _ShowCurrencyMenue();
            _GoBacktoMainMenue();
            break;
        case enMainMenueOption::LogoutScreen:
            system("cls");
            _ShowLogoutScreen();
            return;
        }
    }

public:
    static void ShowMainMenueScreen()
    {
        system("cls");
        _DrowScreenHeader("Main Menue Screen");
        cout << "        [1] Show Client List.\n";
        cout << "        [2] Add New Client.\n";
        cout << "        [3] Delete Client.\n";
        cout << "        [4] Update Client Info.\n";
        cout << "        [5] Fiend Client.\n";
        cout << "        [6] Transactions Menue.\n";
        cout << "        [7] Manage Users.\n";
        cout << "        [8] Login Register.\n";
        cout << "        [9] Currency.\n";
        cout << "        [10] Logout.\n";
        cout << "===========================================\n";

        _PerformMainMenueOption((enMainMenueOption)_ReadMainMenueOption());
    }
};