#pragma once

#include <iostream>
#include <string>
#include "clsPerson.h"
#include "../Lib/clsString.h"
#include "../Lib/clsDate.h"
#include "../Lib/clsUtility.h"
#include <fstream>

using namespace std;

class clsBankUsers : public clsPerson
{
private:
    enum enMode
    {
        EmptyMode = 0,
        UpdateMode = 1,
        AddNewMode = 2
    };

    enMode _Mode;

    string _UserName;
    string _Password;
    float _Permissions;

    bool _MarkForDelete = false;

    static clsBankUsers _ConvertLineToUserObject(string Line, string delim = "#//#")
    {
        vector<string> vUserData;

        vUserData = clsString::Split(Line, delim);

        return clsBankUsers(enMode::UpdateMode, vUserData[0], vUserData[1], vUserData[2], vUserData[3],
                            vUserData[4],clsUtil::DecryptText( vUserData[5]), stod(vUserData[6]));
    }

    static string _ConvertUserObjectToLine(clsBankUsers User, string delim = "#//#")
    {
        string UserRecord = "";

        UserRecord += User._FirstName + delim;
        UserRecord += User._LastName + delim;
        UserRecord += User._Email + delim;
        UserRecord += User._Phone + delim;
        UserRecord += User._UserName + delim;
        UserRecord += clsUtil::EncryptText(User._Password) + delim;
        UserRecord += to_string(User._Permissions);

        return UserRecord;
    }

    static clsBankUsers _GetEmptyUserObject()
    {
        return clsBankUsers(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

    static vector<clsBankUsers> _LoadUserDataFromFile()
    {
        vector<clsBankUsers> vUsers;

        fstream MyFile;
        MyFile.open("Resource/Users.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankUsers User = _ConvertLineToUserObject(Line);
                vUsers.push_back(User);
            }
            MyFile.close();
        }
        return vUsers;
    }

    static void _SaveUserDatetoFile(vector<clsBankUsers> vUser)
    {
        fstream MyFile;
        MyFile.open("Resource/Users.txt", ios::out);
        string DataLine;

        if (MyFile.is_open())
        {

            for (clsBankUsers U : vUser)
            {
                if (U._MarkForDelete == false)
                {
                    DataLine = _ConvertUserObjectToLine(U);
                    MyFile << DataLine << endl;
                }
            }
            MyFile.close();
        }
    }

    void _Updata()
    {
        vector<clsBankUsers> vUser;
        vUser = _LoadUserDataFromFile();

        for (clsBankUsers &U : vUser)
        {
            if (U.getUserName() == _UserName)
            {
                U = *this;
                break;
            }
        }
        _SaveUserDatetoFile(vUser);
    }

    void _AddDataLineToFile(string DataLine)
    {
        fstream MyFile;
        MyFile.open("Resource/Users.txt", ios::out | ios::app);
        if (MyFile.is_open())
        {
            MyFile << DataLine << endl;
            MyFile.close();
        }
    }

    void _AddNew()
    {
        _AddDataLineToFile(_ConvertUserObjectToLine(*this));
    }

public:
    clsBankUsers(enMode Mode, string FirstName, string LastName,
                 string Email, string Phone, string UserName, string Password,
                 int Permissions) : clsPerson(FirstName, LastName, Email, Phone)
    {
        _Mode = Mode;
        _UserName = UserName;
        _Password = Password;
        _Permissions = Permissions;
    }

    enum enPermissions
    {
        pListClient = 1,
        pAddClient = 2,
        pDeleteClient = 4,
        pUpdateClient = 8,
        pFindClient = 16,
        pTransactions = 32,
        pManageUsers = 64,
        pLoginRegister = 128,
        pTransferRecord = 256,
        pAll = -1
    };

    bool getIsEmpty()
    {
        return (_Mode == enMode::EmptyMode);
    }

    bool getMarkForDelete()
    {
        return _MarkForDelete;
    }

    void setUserName(string UserName)
    {
        _UserName = UserName;
    }
    string getUserName()
    {
        return _UserName;
    }

    void setPassword(string Password)
    {
        _Password = Password;
    }
    string getPassword()
    {
        return _Password;
    }

    void setPermissions(int Permissions)
    {
        _Permissions = Permissions;
    }
    int getPermissions()
    {
        return _Permissions;
    }

    static clsBankUsers Find(string UserName)
    {
        fstream MyFile;
        MyFile.open("Resource/Users.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankUsers User = _ConvertLineToUserObject(Line);
                if (User.getUserName() == UserName)
                {
                    MyFile.close();
                    return User;
                }
            }
            MyFile.close();
        }
        return _GetEmptyUserObject();
    }

    static clsBankUsers Find(string UserName, string Password)
    {
        fstream MyFile;
        MyFile.open("Resource/Users.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                clsBankUsers User = _ConvertLineToUserObject(Line);
                if (User.getUserName() == UserName && User.getPassword() == Password)
                {
                    MyFile.close();
                    return User;
                }
            }
            MyFile.close();
        }
        return _GetEmptyUserObject();
    }

    static bool IsUserExits(string UserName)
    {
        clsBankUsers User = clsBankUsers::Find(UserName);
        return (!User.getIsEmpty());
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

            if (clsBankUsers::IsUserExits(_UserName))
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

    static clsBankUsers getAddNewUserObject(string UserName)
    {
        return clsBankUsers(enMode::AddNewMode, "", "", "", "", UserName, "", 0);
    }

    static vector<clsBankUsers> GetUserList()
    {
        return _LoadUserDataFromFile();
    }

    bool Delete()
    {
        vector<clsBankUsers> vUser;
        vUser = _LoadUserDataFromFile();

        for (clsBankUsers &U : vUser)
        {
            if (U.getUserName() == _UserName)
            {
                U._MarkForDelete = true;
            }
        }

        _SaveUserDatetoFile(vUser);
        *this = _GetEmptyUserObject();

        return true;
    }

    bool CheckAccessPermission(enPermissions Permissions)
    {
        if (this->getPermissions() == enPermissions::pAll)
            return true;

        if ((Permissions & (this->getPermissions())) == Permissions)
            return true;

        else
            return false;
    }

    struct stLoginRegisterRecord
    {
        string UserName;
        string DateTime;
        float Permissions;
    };

    static stLoginRegisterRecord _ConvertLineToLoginRegister(string Line, string delim = "#//#")
    {

        stLoginRegisterRecord LoginRegister;
        vector<string> vLoginRegister;

        vLoginRegister = clsString::Split(Line, delim);

        LoginRegister.DateTime = vLoginRegister[0];
        LoginRegister.UserName = vLoginRegister[1];
        LoginRegister.Permissions = stod(vLoginRegister[2]);
        return LoginRegister;
    }

    static vector<stLoginRegisterRecord> GetLoginRegisterList()
    {
        vector<stLoginRegisterRecord> vLoginRegister;

        fstream MyFile;
        MyFile.open("Resource/LoginRegister.txt", ios::in);

        if (MyFile.is_open())
        {
            string Line;
            while (getline(MyFile, Line))
            {
                stLoginRegisterRecord LoginRegister = _ConvertLineToLoginRegister(Line);
                vLoginRegister.push_back(LoginRegister);
            }
            MyFile.close();
        }
        return vLoginRegister;
    }

};
