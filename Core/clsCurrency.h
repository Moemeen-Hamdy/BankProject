#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "../Lib/clsString.h"

using namespace std;

class clsCurrency
{
private:
    enum enMode
    {
        EmptyMode = 0,
        UpdateMode = 1
    };

    enMode _Mode;

    string _Country;
    string _CurrencyCode;
    string _CurrencyName;
    float _Rate;

    static clsCurrency _ConvertLineToCurrencyObject(string Line, string delim = "#//#")
    {
        vector<string> vCurrencyData;

        vCurrencyData = clsString::Split(Line, delim);

        return clsCurrency(enMode::UpdateMode, vCurrencyData[0], vCurrencyData[1], vCurrencyData[2], (stod(vCurrencyData[3])));
    }

    static string _ConvertCurrencyObjectToLine(clsCurrency Currency, string delim = "#//#")
    {
        string ClientRecord = "";

        ClientRecord += Currency._Country + delim;
        ClientRecord += Currency._CurrencyCode + delim;
        ClientRecord += Currency._CurrencyName + delim;
        ClientRecord += to_string(Currency._Rate);

        return ClientRecord;
    }

    static vector<clsCurrency> _LoadCurrencyDataFromFile()
    {
        vector<clsCurrency> vCurrency;

        fstream MyFile;
        MyFile.open("Resource/Currency.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
                vCurrency.push_back(Currency);
            }
            MyFile.close();
        }
        return vCurrency;
    }

    static void _SaveCurrencyDatetoFile(vector<clsCurrency> vCurrency)
    {
        fstream MyFile;
        MyFile.open("Resource/Currency.txt", ios::out);
        string DataLine;

        if (MyFile.is_open())
        {

            for (clsCurrency C : vCurrency)
            {
                DataLine = _ConvertCurrencyObjectToLine(C);
                MyFile << DataLine << endl;
            }
            MyFile.close();
        }
    }

    static clsCurrency _GetEmptyCurrencyObject()
    {
        return clsCurrency(enMode::EmptyMode, "", "", "", 0);
    }

    void _Updata()
    {
        vector<clsCurrency> vCurrency;
        vCurrency = _LoadCurrencyDataFromFile();

        for (clsCurrency &C : vCurrency)
        {
            if (C._CurrencyCode == _CurrencyCode)
            {
                C = *this;
                break;
            }
        }
        _SaveCurrencyDatetoFile(vCurrency);
    }

public:
    clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName, float Rate)
    {
        _Mode = Mode;
        _Country = Country;
        _CurrencyCode = CurrencyCode;
        _CurrencyName = CurrencyName;
        _Rate = Rate;
    }

    bool getIsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    string getCountry()
    {
        return _Country;
    }

    string getCurrencyCode()
    {
        return _CurrencyCode;
    }

    string getCurrencyName()
    {
        return _CurrencyName;
    }

    void UpdateRate(float NewRate)
    {
        _Rate = NewRate;
        _Updata();
    }
    float getRate()
    {
        return _Rate;
    }

    static clsCurrency FindByCode(string CurrencyCode)
    {
        CurrencyCode = clsString::UpperAllString(CurrencyCode);

        fstream MyFile;
        MyFile.open("Resource/Currency.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
                if (Currency._CurrencyCode == CurrencyCode)
                {
                    MyFile.close();
                    return Currency;
                }
            }
            MyFile.close();
        }
        return _GetEmptyCurrencyObject();
    }

    static clsCurrency FindByCountry(string Country)
    {
        Country = clsString::UpperAllString(Country);

        fstream MyFile;
        MyFile.open("Resource/Currency.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
                if (clsString::UpperAllString(Currency._Country) == Country)
                {
                    MyFile.close();
                    return Currency;
                }
            }
            MyFile.close();
        }
        return _GetEmptyCurrencyObject();
    }

    static bool IsCurrencyCodeExits(string CurrencyCode)
    {
        clsCurrency C1 = clsCurrency::FindByCode(CurrencyCode);
        return (!C1.getIsEmpty());
    }

    static bool IsCurrencyCountryExits(string CurrencyCountry)
    {
        clsCurrency C1 = clsCurrency::FindByCountry(CurrencyCountry);
        return (!C1.getIsEmpty());
    }

    static vector<clsCurrency> GetCurrencyList()
    {
        return _LoadCurrencyDataFromFile();
    }

    double ConvertInUSD(double Amount)
    {
        return (double)(Amount / getRate());
    }

    double ConvertToOtherCurrency(double Amount, clsCurrency Currency2)
    {
        double AmountInUSD = ConvertInUSD(Amount);
        if (Currency2.getCurrencyCode() == "USD")
            return AmountInUSD;

        return (double)(AmountInUSD * Currency2.getRate());
    }
};