#pragma once
#include <iostream>
#include <string>
#include "../../Core/clsCurrency.h"
#include "../../Lib/clsInputvalidate.h"
#include "../clsMainScreen.h"

using namespace std;

class clsCurrencyExchange : public clsScreen

{
private:
    static void _PrintCurrency(clsCurrency Currency, string Massage)
    {
        cout << Massage << endl;
        cout << "\n___________________";
        cout << "\n Country       : " << Currency.getCountry();
        cout << "\n Currency Code : " << Currency.getCurrencyCode();
        cout << "\n Currency Name : " << Currency.getCurrencyName();
        cout << "\n Rate/(1$)     : " << Currency.getRate();
        cout << "\n___________________\n";
    }

    static clsCurrency _GetCurrency(string Massage)
    {
        string CurrencyCode = "";
        CurrencyCode = clsString::UpperAllString(clsMyFun::ReadString(Massage));
        while (!clsCurrency::IsCurrencyCodeExits(CurrencyCode))
        {
            cout << "\n Currency Code Is Not Found : \n";
            CurrencyCode = clsMyFun::ReadString(" Enter Again Currency1 Code : ");
        }
        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
        return Currency;
    }

    static double _ReadAmount()
    {
        double Amount = 0;
        cout << " Enter Amount To Exchange : ";
        Amount = clsInputValidate<double>::ReadNumber();
        return Amount;
    }

    static void _PrintCalculationResults(double Amount, clsCurrency Currency1, clsCurrency Currency2)
    {
        _PrintCurrency(Currency1, "Currency from : ");

        double AmountInUSD = Currency1.ConvertInUSD(Amount);

        cout << Amount << " " << Currency1.getCurrencyCode() << " = " << AmountInUSD << " USD\n";

        if (Currency2.getCurrencyCode() == "USD")
        {
            return;
        }

        cout << " Converting From USD To : \n";
        _PrintCurrency(Currency2, "Currency To : ");
        double AmountInCurrency2 = Currency1.ConvertToOtherCurrency(Amount, Currency2);
        cout << Amount << " " << Currency1.getCurrencyCode() << " = " << AmountInCurrency2 << " " << Currency2.getCurrencyCode();
    }

public:
    static void ShowCurrencyExchangeScreen()
    {
        char Continue = 'y';
        while (Continue == 'y' || Continue == 'Y')
        {
            system("cls");

            _DrowScreenHeader("Currency Exchange Screen ");

            clsCurrency CurrencyFrom = _GetCurrency(" Enter Currency1 Code From : ");
            clsCurrency CurrencyTo = _GetCurrency(" Enter Currency2 Code To : ");

            double Amount = _ReadAmount();

            _PrintCalculationResults(Amount, CurrencyFrom, CurrencyTo);

            cout << " \n Do You Want Perform Another Calculation? y/n ? ";
            cin >> Continue;
        }
    }
};
