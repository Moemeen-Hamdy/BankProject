#pragma once
#include <iostream>
#include <string>
#include "../../Lib/clsInputvalidate.h"
#include "../clsScreen.h"
#include "clsShowCurrencyList.h"
#include "clsFindCurrency.h"
#include "clsUpdateCurrencyRate.h"
#include"clsCurrencyExchangeScreen.h"
using namespace std;

class clsCurrencyMenue : public clsScreen
{
    enum enCurrencyMenue
    {

        ListCurrency = 1,
        FindCurrency = 2,
        UpdateRate = 3,
        CurrencyCalculator = 4,
        MainMenue = 5

    };

    static short _ReadCurrencyMenueOption()
    {
        cout << " Choose What do you want to do ? [1 to 5]? ";
        short Choose = clsInputValidate<short>::ReadNumberBetween(1, 5, " Enter Number between 1 to 5 : ");
        return Choose;
    }

    static void _GoBacktoCurrencyMenue()
    {
        cout << "\n\n Press any key to go back to Main Menue ... \n\n";
        system("pause>0");
        ShowCurrencyMenueScreen();
    }

    static void _ShowListCurrencyScreen()
    {
        clsShowCurrencyList::ShowAllCurrencyList();
    }

    static void _ShowFindCurrencyScreen()
    {
        clsFindCurrency::ShowFindCurrency();
    }

    static void _ShowUpdateRateScreen()
    {
        clsUpdateCurrencyRate::UpdateCurrencyRate();
    }

    static void _ShowCurrencyCalculatorScreen()
    {
        clsCurrencyExchange::ShowCurrencyExchangeScreen();
    }

    static void _performCurrencyMenueOption(enCurrencyMenue CurrencyOption)
    {
        switch (CurrencyOption)
        {
        case enCurrencyMenue::ListCurrency:

            system("cls");
            _ShowListCurrencyScreen();
            _GoBacktoCurrencyMenue();
            break;

        case enCurrencyMenue::FindCurrency:
            system("cls");
            _ShowFindCurrencyScreen();
            _GoBacktoCurrencyMenue();
            break;

        case enCurrencyMenue::UpdateRate:
            system("cls");
            _ShowUpdateRateScreen();
            _GoBacktoCurrencyMenue();
            break;

        case enCurrencyMenue::CurrencyCalculator:
            system("cls");
            _ShowCurrencyCalculatorScreen();
            _GoBacktoCurrencyMenue();
            break;

        case enCurrencyMenue::MainMenue:
            return;
        }
    }

public:
    static void ShowCurrencyMenueScreen()
    {
        if (!CheckAccessRights(clsBankUsers::enPermissions::pTransactions))
        {
            return;
        }
        system("cls");

        _DrowScreenHeader("Currency Menue Screen");

        cout << "        [1] List Currency.\n";
        cout << "        [2] Find Currency.\n";
        cout << "        [3] Update Rate.\n";
        cout << "        [4] Currency Calculator.\n";
        cout << "        [5] Main Menue.\n";

        _performCurrencyMenueOption((enCurrencyMenue)_ReadCurrencyMenueOption());
    }
};
