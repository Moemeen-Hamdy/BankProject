#pragma once
#include <iostream>
#include <string>
#include "clsScreen.h"
#include "clsMainScreen.h"
#include"User/clsSaveLoginRegisterToFile.h"
#include "../Global.h"

using namespace std;

class clsLoginScreen : public clsScreen
{
private:
    static bool _Login()
    {
        bool LoginFailed = false;
        short FailedLoginCount = 0;
        string UserName, Password;

        do
        {

            if (LoginFailed)
            {
                FailedLoginCount++;
                cout << " \n Invalid UserName/Password!\n";
                cout << " You have " << (3 - FailedLoginCount) << " Trials to Login \n";
            }
            if (FailedLoginCount == 3)
            {
                cout << "\n You Are Locked After 3 Failed Trails \n";
                return false;
            }

            cout << " Enter User Name : ";
            cin >> UserName;
            cout << " Enter Password : ";
            cin >> Password;

            CurrentUser = clsBankUsers::Find(UserName, Password);
            LoginFailed = CurrentUser.getIsEmpty();

        } while (LoginFailed);
        clsSaveLogin::SaveLoginRegister();

        clsMainScreen::ShowMainMenueScreen();
        return true;
    }

public:
    static bool showLoginScreen()
    {
        system("cls");
        _DrowScreenHeader("Login Screen");
        return _Login();
    }
};
