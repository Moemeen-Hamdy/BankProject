#pragma once
#include <iostream>
#include <string>
#include "../../Core/clsCurrency.h"
#include "../clsScreen.h"
#include "../../Core/clsMyFun.h"
using namespace std;

class clsUpdateCurrencyRate : public clsScreen
{
private:
    static void _ReadRate(clsCurrency &Currency)
    {

        Currency.UpdateRate(clsMyFun::ReadFloatNumber(" Enter New Rate : "));
    }

    static void _PrintCurrency(clsCurrency Currency)
    {
        cout << "\n Currency Card:";
        cout << "\n___________________";
        cout << "\n Country       : " << Currency.getCountry();
        cout << "\n Currency Code : " << Currency.getCurrencyCode();
        cout << "\n Currency Name : " << Currency.getCurrencyName();
        cout << "\n Rate/(1$)     : " << Currency.getRate();
        cout << "\n___________________\n";
    }

public:
    static void UpdateCurrencyRate()
    {

        string Title = "\t  Update Currency Rate";
        _DrowScreenHeader(Title);

        string CurrencyCode = "";
        CurrencyCode = clsMyFun::ReadString(" Enter Currency Code : ");

        while (!clsCurrency::IsCurrencyCodeExits(CurrencyCode))
        {
            cout << "\n Currency Code Is Not Found! \n";
            CurrencyCode = clsMyFun::ReadString(" Enter Again Currency Code : ");
        }
        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
        _PrintCurrency(Currency);

        char Answer = 'n';
        cout << " Are you sure you want to Update the Rate of this Currency ? [ Yes (Y or y) : No (N or n) ] : ";
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            cout << "\n UpData Client Info \n";
            cout << "--------------------------\n";
            _ReadRate(Currency);

            cout << "\n Currency Rate Update Successfully :-) \n";
            _PrintCurrency(Currency);
        }
    }
};
