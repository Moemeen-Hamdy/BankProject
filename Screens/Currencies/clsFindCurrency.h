#pragma once
#include <iostream>
#include <string>
#include "../clsScreen.h"
#include "../../Core/clsMyFun.h"
#include "../../Core/clsCurrency.h"
#include "../../Lib/clsInputvalidate.h"

using namespace std;

class clsFindCurrency : public clsScreen
{
private:
    enum enFindBy
    {
        Code = 1,
        Country = 2
    };

    static short _ReadCurrencyMenueOption()
    {
        short Choose = clsInputValidate<short>::ReadNumberBetween(1, 2, "");
        return Choose;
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

    static void _ShowFindCurrencyCode()
    {

        string CurrencyCode = "";
        CurrencyCode = clsString::UpperAllString(clsMyFun::ReadString(" Pleas Enter Currency Code : "));

        while (!clsCurrency::IsCurrencyCodeExits(CurrencyCode))
        {
            cout << "\n Currency Code Is Already User, choose another one : \n";
            CurrencyCode = clsMyFun::ReadString(" Pleas Enter User Name : ");
        }
        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
        _PrintCurrency(Currency);
    }

    static void _ShowFindCurrencyCountry()
    {

        string CurrencyCountry = "";
        CurrencyCountry = clsString::UpperAllString(clsMyFun::ReadString(" Pleas Enter Currency Country : "));

        while (!clsCurrency::IsCurrencyCountryExits(CurrencyCountry))
        {
            cout << "\n Currency Country Is Already User, choose another one : \n";
            CurrencyCountry = clsMyFun::ReadString(" Pleas Enter User Name : ");
        }
        clsCurrency Currency = clsCurrency::FindByCountry(CurrencyCountry);
        _PrintCurrency(Currency);
    }

    static void _performCurrencyMenueOption(enFindBy Option)
    {
        switch (Option)
        {
        case enFindBy::Code:
            _ShowFindCurrencyCode();
            break;

        case enFindBy::Country:
            _ShowFindCurrencyCountry();

            break;
        }
    }

public:
    static void ShowFindCurrency()
    {
        string Title = "\t  Find Currency Screen";
        _DrowScreenHeader(Title);

        cout << "Find By: [1] Code or [2] Country ? ";
        _performCurrencyMenueOption((enFindBy)_ReadCurrencyMenueOption());
    }
};
