#pragma once
#include <iostream>
#include <string>
#include "../../Lib/clsInputvalidate.h"
#include "../clsMainScreen.h"
#include "clsShowUserList.h"
#include "clsAddNewUser.h"
#include "clsDeleteUser.h"
#include "clsUpdateUser.h"
#include "clsShowFindUser.h"

using namespace std;

class clsMangeUser : public clsScreen
{
private:
    enum enMangeUsersMain
    {
        ListUsers = 1,
        AddNewUser = 2,
        DeleteUsers = 3,
        UpdateUsers = 4,
        FindUsers = 5,
        MainMenueM = 6
    };

    static short _ReadMangeUserMenueOption()
    {
        cout << " Choose What do you want to do ? [1 to 6]? ";
        short Choose = clsInputValidate<short>::ReadNumberBetween(1, 6, " Enter Number between 1 to 6 : ");
        return Choose;
    }

    static void _GoBacktoMangeUserMenue()
    {
        cout << "\n\n Press any key to go back to Main Menue ... \n\n";
        system("pause>0");
        ShowMangeUserMain();
    }

    static void _ShowListUsersScreen()
    {
        clsShowUserList::ShowAllUserList();
    }

    static void _ShowAddNewUserScreen()
    {
        clsAddNewUser::ShowAddNewUser();
    }

    static void _ShowDeleteUserScreen()
    {
        clsDeleteUser::DeleteUser();
    }

    static void _ShowUpdateUserScreen()
    {
        clsUpdateUser::ShowUpdateUser();
    }

    static void _ShowFindUserScreen()
    {
        clsFindUser::ShowFindUser();
    }

    static void _performMangeUserMenueOption(enMangeUsersMain MangeUserMenueOption)
    {
        switch (MangeUserMenueOption)
        {
        case enMangeUsersMain::ListUsers:
            system("cls");
            _ShowListUsersScreen();
            _GoBacktoMangeUserMenue();
            break;

        case enMangeUsersMain::AddNewUser:
            system("cls");
            _ShowAddNewUserScreen();
            _GoBacktoMangeUserMenue();
            break;

        case enMangeUsersMain::DeleteUsers:
            system("cls");
            _ShowDeleteUserScreen();
            _GoBacktoMangeUserMenue();
            break;

        case enMangeUsersMain::UpdateUsers:
            system("cls");
            _ShowUpdateUserScreen();
            _GoBacktoMangeUserMenue();
            break;

        case enMangeUsersMain::FindUsers:
            system("cls");
            _ShowFindUserScreen();
            _GoBacktoMangeUserMenue();
            break;

        case enMangeUsersMain::MainMenueM:
            return;
        }
    }

public:
    static void ShowMangeUserMain()
    {

        if (!CheckAccessRights(clsBankUsers::enPermissions::pManageUsers))
        {
            return;
        }

        system("cls");

        string Title = "Mange Users Menue Screen";
        _DrowScreenHeader(Title);
        cout << "        [1] List Users.\n";
        cout << "        [2] Add New User.\n";
        cout << "        [3] Delete User.\n";
        cout << "        [4] Update User.\n";
        cout << "        [5] Find User.\n";
        cout << "        [6] Main Menue.\n";

        cout << "===========================================\n";
        _performMangeUserMenueOption((enMangeUsersMain)_ReadMangeUserMenueOption());
    }
};
