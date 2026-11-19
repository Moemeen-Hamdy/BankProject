#pragma once
#include <iostream>
#include <string>
#include "../../Core/clsCurrency.h"
#include "../clsScreen.h"
#include <iomanip>

using namespace std;

class clsShowCurrencyList : public clsScreen
{
private:
    static void _PrintCurrencyRecordLine(clsCurrency Currency)
    {

        cout << "| " << left << setw(30) << Currency.getCountry();
        cout << "| " << left << setw(5) << Currency.getCurrencyCode();
        cout << "| " << left << setw(40) << Currency.getCurrencyName();
        cout << "| " << left << setw(10) << Currency.getRate();

    }

public:
    static void ShowAllCurrencyList()
    {

        vector<clsCurrency> vCurrency = clsCurrency::GetCurrencyList();

        string Title = "\t Currency List Screen";
        string SubTitle = "\t (" + to_string(vCurrency.size()) + ") Currency(s) \n";

        _DrowScreenHeader(Title, SubTitle);
        cout << "______________________________________________________________________________________________________________\n"
             << endl;
        cout << "| " << left << setw(30) << "Country";
        cout << "| " << left << setw(5)  << "Currency Code";
        cout << "| " << left << setw(40) << "Currency Name";
        cout << "| " << left << setw(10) << "Rate/(1$)";

        cout << "\n______________________________________________________________________________________________________________\n"
             << endl;
        if (vCurrency.size() == 0)
            cout << "\n \t\tNo Currency Available is the System!\n";
        else
        {
            for (clsCurrency Currency : vCurrency)
            {
                _PrintCurrencyRecordLine(Currency);
                cout << endl;
            }
            cout << "\n______________________________________________________________________________________________________________\n"
                 << endl;
        }
    }
};
