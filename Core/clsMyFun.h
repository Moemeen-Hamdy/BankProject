#pragma once
#include <iostream>
#include <string>
#include <cmath>

using namespace std;

class clsMyFun
{
private:
public:
    // Input And Read Function

    static int ReadPositiveNumber(const string &message)
    {
        int number;
        do
        {
            cout << message;
            cin >> number;
        } while (number <= 0);

        return number;
    }

    static int ReadIntNumber(string Message)
    {
        int Number;
        cout << Message;
        cin >> Number;
        return Number;
    }

    static float ReadFloatNumber(string Message)
    {
        float Number;
        cout << Message;
        cin >> Number;
        return Number;
    }

    static string ReadString(string Message)
    {

        string S1;

        cout << Message;
        getline(cin >> ws, S1);

        return S1;
    }

    static string ReadPassword()
    {
        string Password;
        cout << " Please Enter 3 Letter Password ( all capital )";
        cin >> Password;

        return Password;
    }

    static void ReadArray(int arr[100], int &arrLength)
    {
        cout << " \n Enter number of elements ";
        cin >> arrLength;

        cout << " \n Enter array elements ";
        for (int i = 0; i < arrLength; i++)
        {
            cout << " Element [" << i + 1 << "] : " << endl;
            cin >> arr[i];
        }
        cout << endl;
    }

    // Print And Display Function

    static string ColumSperator(int i)
    {
        if (i < 10)
            return "    |";
        else
            return "   |";
    }

    static void printMultiplicationTable()
    {
        PrintTableHeader();

        for (int i = 1; i <= 10; i++)
        {
            cout << " " << i << ColumSperator(i) << "\t";

            for (int j = 1; j <= 10; j++)
            {

                cout << i * j << "\t";
            }

            cout << endl;
        }
    }

    static void PrintResult(int Number)
    {
        if (isPerfectNumber(Number))

            cout << Number << ": Is Perfect Number " << endl;
        else
            cout << Number << ": Is Not Perfect Number " << endl;
    }

    static void PrintDigits(int Number)
    {
        int Reminder = 0;

        while (Number > 0)
        {

            Reminder = Number % 10;
            Number = Number / 10;
            cout << Reminder << endl;
        }
    }

    static void PrintAToZ()
    {
        cout << endl;
        string Word = "";
        for (int i = 65; i <= 90; i++)
        {

            Word = Word + char(i);

            cout << Word << endl;
            Word = "";
        }
    }

    static void PrintStringArray(string arr[100], int arrlength)
    {
        for (int i = 0; i < arrlength; i++)
        {
            cout << "Array[" << i + 1 << "] : ";
            cout << arr[i] << " \n";
        }
    }

    static void PrintArray(int arr[100], int arrlength)
    {
        for (int i = 0; i < arrlength; i++)
            cout << arr[i] << " \n";
    }

    // Prime And Perfect Function
    static void PrintTableHeader()
    {

        cout << "\n\n\n\t\t\t multiplication Table From 1 To 10 \n\n";
        cout << "\t";
        for (int i = 1; i <= 10; i++)
        {
            cout << i << "\t";
        }

        cout << "\n___________________________________________________________________________________\n";
    }

    static void PrintPrimeNumbersFrom1ToN(int number)
    {
        cout << "\nPrime numbers from 1 to " << number << " are:\n";

        for (int i = 2; i <= number; i++)
        {
            if (CheckPrime(i) == Prime)
                cout << i << endl;
        }
    }

    static bool isPerfectNumber(int Number)
    {
        int Sum = 0;
        for (int i = 1; i < Number; i++)
        {
            if (Number % i == 0)
                Sum += i;
        }
        return Number == Sum;
    }

    static void PrintPerfectNumbersFrom1ToN(int Number)
    {
        for (int i = 1; i <= Number; i++)
        {
            if (isPerfectNumber(i))
            {
                cout << i << endl;
            }
        }
    }

    enum enPrimeStatus
    {
        Prime = 1,
        NotPrime = 2
    };
    static enPrimeStatus CheckPrime(int number)
    {
        if (number <= 1)
            return NotPrime;

        int Limit = sqrt(number);
        for (int i = 2; i <= Limit; i++)
        {
            if (number % i == 0)
                return NotPrime;
        }

        return Prime;
    }

    // Number Processing Function
    static int SumOfDigits(int Number)
    {
        int Reminder = 0;
        int Sum = 0;
        while (Number > 0)
        {

            Reminder = Number % 10;
            Number = Number / 10;
            Sum = Sum + Reminder;
        }
        return Sum;
    }

    static int ReverseNumber(int Number)
    {
        int Reminder = 0;
        int Number2 = 0;
        while (Number > 0)
        {
            Reminder = Number % 10;
            Number = Number / 10;
            Number2 = Number2 * 10 + Reminder;
        }
        return Number2;
    }

    static int CountDigitFrequency(int Number, short DigitToCheck)
    {

        int FreqCount = 0;
        int Reminder = 0;
        while (Number > 0)
        {
            Reminder = Number % 10;
            Number = Number / 10;
            if (DigitToCheck == Reminder)
            {
                FreqCount++;
            }
        }
        return FreqCount;
    }

    static void PrintAllDigitFrequency(int Number)
    {
        cout << endl;
        for (int i = 0; i < 10; i++)
        {
            short DigitFrequency = 0;
            DigitFrequency = CountDigitFrequency(i, Number);
            cout << " Digit " << i << " Frequency is " << DigitFrequency << " time(s).\n";
        }
    }

    static bool IsPalindromeNumber(int Number)
    {

        return Number == ReverseNumber(Number);
    }
};
