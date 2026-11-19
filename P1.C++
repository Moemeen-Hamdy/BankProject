#include <iostream>
#include <string>
#include"Screens/clsLoginScreen.h"
#include "Global.h"
using namespace std;

int main()
{
    while (true)
    {
        if (!clsLoginScreen::showLoginScreen())
        {
            break;
        }

    }
    return 0;
}
