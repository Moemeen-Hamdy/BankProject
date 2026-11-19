#pragma once
#include <iostream>
#include <string>
#include"../../Lib/clsDate.h"
#include "../../Global.h"
#include <fstream>
using namespace std;

class clsSaveLogin
{
private:
   static string _PrepreLoginRecord(string delim = "#//#")
    {
        string UserRecord = "";

        UserRecord += clsDate::TimeToString(clsDate::GetSystemTime()) + delim;

        UserRecord += CurrentUser.getUserName() + delim;

        UserRecord += to_string(CurrentUser.getPermissions());

        return UserRecord;
    }

public:
    static void SaveLoginRegister()
    {
        string DataLine = _PrepreLoginRecord();
        fstream MyFile;
        MyFile.open("Resource/LoginRegister.txt", ios::out | ios::app);
        if (MyFile.is_open())
        {
            MyFile << DataLine << endl;
            MyFile.close();
        }
    }
};
