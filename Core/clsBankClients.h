#pragma once

#include <iostream>
#include <string>
#include "clsPerson.h"
#include "../Lib/clsString.h"
#include <fstream>

using namespace std;

class clsBankClients : public clsPerson
{
private:
    enum enMode
    {
        EmptyMode = 0,
        UpdateMode = 1,
        AddNewMode = 2
    };

    enMode _Mode;

    string _AccountNumber;
    string _PinCode;
    float _Balanced;
    bool _MarkForDelete = false;

    static clsBankClients _ConvertLineToClientObject(string Line, string delim = "#//#")
    {
        vector<string> vClientData;

        vClientData = clsString::Split(Line, delim);

        return clsBankClients(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2], vClientData[3],
                              vClientData[4], vClientData[5], stod(vClientData[6]));
    }

    static string _ConvertClientObjectToLine(clsBankClients Client, string delim = "#//#")
    {
        string ClientRecord = "";

        ClientRecord += Client._FirstName + delim;
        ClientRecord += Client._LastName + delim;
        ClientRecord += Client._Email + delim;
        ClientRecord += Client._Phone + delim;
        ClientRecord += Client._AccountNumber + delim;
        ClientRecord += Client._PinCode + delim;
        ClientRecord += to_string(Client._Balanced);

        return ClientRecord;
    }

    static vector<clsBankClients> _LoadClientDataFromFile()
    {
        vector<clsBankClients> vClients;

        fstream MyFile;
        MyFile.open("Resource/Clients.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClients Client = _ConvertLineToClientObject(Line);
                vClients.push_back(Client);
            }
            MyFile.close();
        }
        return vClients;
    }

    static void _SaveClientDatetoFile(vector<clsBankClients> vClient)
    {
        fstream MyFile;
        MyFile.open("Resource/Clients.txt", ios::out);
        string DataLine;

        if (MyFile.is_open())
        {

            for (clsBankClients C : vClient)
            {
                if (C._MarkForDelete == false)
                {
                    DataLine = _ConvertClientObjectToLine(C);
                    MyFile << DataLine << endl;
                }
            }
            MyFile.close();
        }
    }

    void _Updata()
    {
        vector<clsBankClients> vClient;
        vClient = _LoadClientDataFromFile();

        for (clsBankClients &C : vClient)
        {
            if (C.getAccountNumber() == getAccountNumber())
            {
                C = *this;
                break;
            }
        }
        _SaveClientDatetoFile(vClient);
    }

    static clsBankClients _GetEmptyClientObject()
    {
        return clsBankClients(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

    void _AddDataLineToFile(string DataLine)
    {
        fstream MyFile;
        MyFile.open("Resource/Clients.txt", ios::out | ios::app);
        if (MyFile.is_open())
        {
            MyFile << DataLine << endl;
            MyFile.close();
        }
    }

    void _AddNew()
    {
        _AddDataLineToFile(_ConvertClientObjectToLine(*this));
    }

    string _PrepreTransferRecord(float Amount, clsBankClients DestinationClient,
                                 string UserName, string delim = "#//#")
    {
        string TransferRecord = "";

        TransferRecord += clsDate::TimeToString(clsDate::GetSystemTime()) + delim;
        TransferRecord += _AccountNumber + delim;
        TransferRecord += DestinationClient._AccountNumber + delim;
        TransferRecord += to_string(Amount) + delim;
        TransferRecord += to_string(_Balanced) + delim;
        TransferRecord += to_string(DestinationClient._Balanced) + delim;
        TransferRecord += CurrentUser.getUserName();
        return TransferRecord;
    }

    void SaveTransferRegister(float Amount, clsBankClients DestinationClient, string UserName)
    {
        string stDataLine = _PrepreTransferRecord(Amount, DestinationClient, UserName);
        fstream MyFile;
        MyFile.open("Resource/Transfer.txt", ios::out | ios::app);
        if (MyFile.is_open())
        {
            MyFile << stDataLine << endl;
            MyFile.close();
        }
    }

public:
    clsBankClients(enMode Mode, string FirstName, string LastName,
                   string Email, string Phone, string AccountNumber, string PinCode,
                   float Balanced) : clsPerson(FirstName, LastName, Email, Phone)
    {
        _Mode = Mode;
        _AccountNumber = AccountNumber;
        _PinCode = PinCode;
        _Balanced = Balanced;
    }

    bool getIsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    bool getMarkForDelete()
    {
        return _MarkForDelete;
    }

    string getAccountNumber()
    {
        return _AccountNumber;
    }

    void setPinCode(string PinCode)
    {
        _PinCode = PinCode;
    }
    string getPinCode()
    {
        return _PinCode;
    }

    void setBalanced(float Balanced)
    {
        _Balanced = Balanced;
    }
    float getBalanced()
    {
        return _Balanced;
    }

    void Print()
    {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << _FirstName;
        cout << "\nLastName    : " << _LastName;
        cout << "\nFull Name   : " << getFullName();
        cout << "\nEmail       : " << _Email;
        cout << "\nPhone       : " << _Phone;
        cout << "\nAcc. Number : " << _AccountNumber;
        cout << "\nPassword    : " << _PinCode;
        cout << "\nBalance     : " << _Balanced;
        cout << "\n___________________\n";
    }

    static clsBankClients Find(string AccountNumber)
    {
        fstream MyFile;
        MyFile.open("Resource/Clients.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClients Client = _ConvertLineToClientObject(Line);
                if (Client.getAccountNumber() == AccountNumber)
                {
                    MyFile.close();
                    return Client;
                }
            }
            MyFile.close();
        }
        return _GetEmptyClientObject();
    }

    static clsBankClients Find(string AccountNumber, string PinCode)
    {
        fstream MyFile;
        MyFile.open("Resource/Clients.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankClients Client = _ConvertLineToClientObject(Line);
                if (Client.getAccountNumber() == AccountNumber && Client.getPinCode() == PinCode)
                {
                    MyFile.close();
                    return Client;
                }
            }
            MyFile.close();
        }
        return _GetEmptyClientObject();
    }

    static bool IsClientExits(string AccountNumber)
    {
        clsBankClients Client = clsBankClients::Find(AccountNumber);
        return (!Client.getIsEmpty());
    }

    enum enSaveResults
    {
        svFailedEmptyObject = 0,
        svSucceeded = 1,
        svFailedAccountNumberExits = 2
    };

    enSaveResults Save()
    {
        switch (_Mode)
        {
        case enMode::EmptyMode:
        {
            return enSaveResults::svFailedEmptyObject;
        }

        case enMode::UpdateMode:
        {
            _Updata();
            return enSaveResults::svSucceeded;
        }

        case enMode::AddNewMode:

            if (clsBankClients::IsClientExits(_AccountNumber))
            {
                return enSaveResults::svFailedAccountNumberExits;
            }

            else
            {
                _AddNew();
                _Mode = enMode::UpdateMode;
                return enSaveResults::svSucceeded;
            }
        }
        return enSaveResults::svFailedEmptyObject;
    }

    static clsBankClients getAddNewClientObject(string AccountNumber)
    {
        return clsBankClients(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
    }

    static vector<clsBankClients> GetClientList()
    {
        return _LoadClientDataFromFile();
    }

    bool Delete()
    {
        vector<clsBankClients> vClient;
        vClient = _LoadClientDataFromFile();

        for (clsBankClients &C : vClient)
        {
            if (C.getAccountNumber() == _AccountNumber)
            {
                C._MarkForDelete = true;
            }
        }

        _SaveClientDatetoFile(vClient);
        *this = _GetEmptyClientObject();

        return true;
    }

    static float GetTotalBalanced()
    {
        vector<clsBankClients> vClient = clsBankClients::GetClientList();
        double TotalBalanced = 0;
        for (clsBankClients Client : vClient)
        {
            TotalBalanced += Client._Balanced;
        }
        return TotalBalanced;
    }

    void Deposit(double Amount)
    {
        _Balanced += Amount;
        Save();
    }

    bool Withdraw(double Amount)
    {
        if (Amount > _Balanced)
            return false;
        else
        {
            _Balanced -= Amount;
            Save();
            return true;
        }
    }

    bool Transfer(double Amount, clsBankClients &DestinationClient, string UserName)
    {
        if (Amount > _Balanced)
        {
            return false;
        }
        Withdraw(Amount);
        DestinationClient.Deposit(Amount);
        SaveTransferRegister(Amount, DestinationClient, UserName);
        return true;
    }

    struct stTransferRecord
    {
        string DateTime;
        string SourceClient;
        string DestinationClient;
        float Amount;
        float SourceBalanced;
        float DestinationBalanced;
        string UserName;
    };

    static stTransferRecord _ConvertLineToTransfer(string Line, string delim = "#//#")
    {

        stTransferRecord TransferRecord;
        vector<string> vTransferRecord;

        vTransferRecord = clsString::Split(Line, delim);

        TransferRecord.DateTime = vTransferRecord[0];
        TransferRecord.SourceClient = vTransferRecord[1];
        TransferRecord.DestinationClient = vTransferRecord[2];
        TransferRecord.Amount = stod(vTransferRecord[3]);
        TransferRecord.SourceBalanced = stod(vTransferRecord[4]);
        TransferRecord.DestinationBalanced = stod(vTransferRecord[5]);
        TransferRecord.UserName = vTransferRecord[6];

        return TransferRecord;
    }

    static vector<stTransferRecord> GetTransferList()
    {
        vector<stTransferRecord> vTransferRecord;

        fstream MyFile;
        MyFile.open("Resource/Transfer.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                stTransferRecord TransferRecord = _ConvertLineToTransfer(Line);
                vTransferRecord.push_back(TransferRecord);
            }
            MyFile.close();
        }
        return vTransferRecord;
    }
};
