#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <iomanip>
using namespace std;

enum enAtmMainMenue
{
    QuickWithdraw = 1,
    NormalWithdraw = 2,
    Deposit = 3,
    CheckBalanced = 4,
    LoginScreen = 5
};

struct stClientData
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarkForDelete = false;
};

stClientData CurrentUser;

const string ClinetsFileName = "Clients.txt";

stClientData ConvertLineToRecord(string Line, string delim);
void Login();

string ReadString(string Message)
{

    string S1;

    cout << Message;
    getline(cin >> ws, S1);

    return S1;
}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName)

{

    vector<stClientData> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in);
    if (MyFile.is_open())
    {
        string Line;
        stClientData Client;

        while (getline(MyFile, Line))
        {

            Client = ConvertLineToRecord(Line, "#//#");

            if (Client.AccountNumber == AccountNumber)
            {
                MyFile.close();
                return true;
            }

            vClients.push_back(Client);
        }

        MyFile.close();
    }
    return false;
}

vector<string> SplitString(string S1, string delim)
{
    vector<string> vString;
    short pos = 0;
    string sWords;

    while ((pos = S1.find(delim)) != std::string::npos)
    {
        sWords = S1.substr(0, pos);
        if (sWords != "")
        {

            vString.push_back(sWords);
        }
        S1.erase(0, pos + delim.length());
    }

    if (S1 != "")
    {
        vString.push_back(S1);
    }
    return vString;
}

stClientData ConvertLineToRecord(string Line, string delim)
{
    stClientData Data;
    vector<string> vClientData;

    vClientData = SplitString(Line, delim);

    Data.AccountNumber = vClientData[0];
    Data.PinCode = vClientData[1];
    Data.Name = vClientData[2];
    Data.Phone = vClientData[3];
    Data.AccountBalance = stod(vClientData[4]);

    return Data;
}

string ConvertRecordToLine(stClientData Data, string delim)
{
    string Record = "";

    Record += Data.AccountNumber + delim;
    Record += Data.PinCode + delim;
    Record += Data.Name + delim;
    Record += Data.Phone + delim;
    Record += to_string(Data.AccountBalance) + delim;

    return Record;
}

vector<stClientData> SaveClientsDataToFile(string FileName, vector<stClientData> vClients)
{

    fstream MyFile;
    MyFile.open(FileName, ios::out);

    string DataLine;

    if (MyFile.is_open())
    {

        for (stClientData C : vClients)
        {
            if (C.MarkForDelete == false)
            {
                DataLine = ConvertRecordToLine(C, "#//#");
                MyFile << DataLine << endl;
            }
        }

        MyFile.close();
    }
    return vClients;
}

vector<stClientData> LoadClientsDataFromFile(string FileName)
{

    vector<stClientData> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in);
    if (MyFile.is_open())
    {
        string Line;
        stClientData Client;

        while (getline(MyFile, Line))
        {

            Client = ConvertLineToRecord(Line, "#//#");

            vClients.push_back(Client);
        }

        MyFile.close();
    }
    return vClients;
}

void AddDataLineToFile(string FileName, string DataLine)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out | ios::app);
    if (MyFile.is_open())
    {
        MyFile << DataLine << endl;
        MyFile.close();
    }
}

bool DepositBalanced(double Amount, vector<stClientData> &vClients)
{
    char Answer = 'n';

    cout << " Are you sure you want Deposit this client ? [ Yes (Y or y) : No (N or n) ] : ";
    cin >> Answer;

    if (Answer == 'y' || Answer == 'Y')
    {

        for (stClientData &C : vClients)
        {
            if (C.AccountNumber == CurrentUser.AccountNumber)
            {
                C.AccountBalance += Amount;
                CurrentUser.AccountNumber = C.AccountNumber;
                SaveClientsDataToFile(ClinetsFileName, vClients);

                cout << "\n Done Successfully, New Balanced is : " << C.AccountBalance;
                return true;
            }
        }
    }

    return false;
}

double ReadDepositAmount()
{
    double Amount;
    cout << " Enter a Positive Deposit Amount : ";
    cin >> Amount;
    while (Amount <= 0)
    {
        cout << " Enter a Positive Deposit Amount : ";
        cin >> Amount;
    }

    return Amount;
}

void ChangClientDeposit()
{
    vector<stClientData> vClients;
    vClients = LoadClientsDataFromFile(ClinetsFileName);

    system("cls");

    double Amount = ReadDepositAmount();

    DepositBalanced(Amount, vClients);
}

void ShowDeposit()
{

    cout << "=======================================================================================\n";
    cout << "                                        Deposit                                        \n";
    cout << "=======================================================================================\n";

    ChangClientDeposit();
}

int ReadWithdrawAmount()
{
    int Amount;
    cout << "Please Enter multiple of 5's : ";
    cin >> Amount;
    while (Amount % 5 != 0)
    {
        cout << " Enter an amount multiple of 5's : ";
        cin >> Amount;
    }

    return Amount;
}

void NormalWithdrawBalanced()
{
    vector<stClientData> vClients;
    vClients = LoadClientsDataFromFile(ClinetsFileName);

    int Amount = ReadWithdrawAmount();

    while (Amount > CurrentUser.AccountBalance)
    {
        cout << " Amount Exceeds The Balance , You Can Withdraw up to : " << CurrentUser.AccountBalance << endl;
        cout << " Please enter another amount : ";
        cin >> Amount;
    }

    DepositBalanced(Amount * -1, vClients);
}

void ShowWithdraw()
{
    cout << "=======================================================================================\n";
    cout << "                                       Withdraw                                        \n";
    cout << "=======================================================================================\n";

    NormalWithdrawBalanced();
}

short ShowQuickWithdraw()
{
    short Choice = 0;

    cout << "===========================================\n";
    cout << "           Quick Withdraw Screen           \n";
    cout << "===========================================\n";

    cout << " [1] 20.\n";
    cout << " [2] 50.\n";
    cout << " [3] 100.\n";
    cout << " [4] 200.\n";
    cout << " [5] 400.\n";
    cout << " [6] 600.\n";
    cout << " [7] 800.\n";
    cout << " [8] 1000.\n";

    cout << "===========================================\n";

    while (Choice < 1 || Choice > 9)
    {
        cout << " Choose What do you want to do? [1 to 8] : ";
        cin >> Choice;
    }

    return (enAtmMainMenue)Choice;
}

short QuickWithdrawAmount()
{
    short Choice;

    switch (Choice)
    {
    case 1:
        return 20;
    case 2:
        return 50;
    case 3:
        return 100;
    case 4:
        return 200;
    case 5:
        return 400;
    case 6:
        return 600;
    case 7:
        return 800;
    case 8:
        return 1000;
    default:
        return 0;
    }
}

void QuickWithdrawBalanced()
{
    short Choice = ShowQuickWithdraw();
    if (Choice == 9)
        return;

    short Amount = QuickWithdrawAmount();

    if (Amount > CurrentUser.AccountBalance)
    {
        cout << "\n The amount exceeds your balance, Make another Choice .\n ";
        cout << " Press Anykey to counter... ";
        system("pause>0");
        ShowQuickWithdraw();
    }

    vector<stClientData> vClients;
    vClients = LoadClientsDataFromFile(ClinetsFileName);

    DepositBalanced(Amount * -1, vClients);
}

enAtmMainMenue ShowAtmMainMenueScreen()
{

    short Choice;

    cout << "===========================================\n";
    cout << "             Main Menue Screen             \n";
    cout << "===========================================\n";

    cout << "        [" << enAtmMainMenue::QuickWithdraw << "] Quick Withdraw.\n";
    cout << "        [" << enAtmMainMenue::NormalWithdraw << "] Normal Withdraw.\n";
    cout << "        [" << enAtmMainMenue::Deposit << "] Deposit.\n";
    cout << "        [" << enAtmMainMenue::CheckBalanced << "] Check Balanced.\n";
    cout << "        [" << enAtmMainMenue::LoginScreen << "] LoginScreen.\n";

    cout << "===========================================\n";

    cout << " Choose What do you want to do? [1 to 5] : ";
    cin >> Choice;

    return (enAtmMainMenue)Choice;
}

void PrintCheckBalanced()
{
    vector<stClientData> vClients;

    cout << " Your Balance is  : " << CurrentUser.AccountBalance << endl;
}

void ShowCheckBalanced()
{
    cout << "=======================================================================================\n";
    cout << "                                 Check Balanced Screen                                 \n";
    cout << "=======================================================================================\n";

    PrintCheckBalanced();
}

void Start()
{
    enAtmMainMenue Choice;

    while (true)
    {
        system("cls");
        vector<stClientData> vClients = LoadClientsDataFromFile(ClinetsFileName);
        Choice = ShowAtmMainMenueScreen();
        switch (Choice)
        {
        case enAtmMainMenue::QuickWithdraw:
            system("cls");
            QuickWithdrawBalanced();
            break;
        case enAtmMainMenue::NormalWithdraw:
            system("cls");
            ShowWithdraw();
            break;
        case enAtmMainMenue::Deposit:
            system("cls");
            ShowDeposit();
            break;
        case enAtmMainMenue::CheckBalanced:
            system("cls");
            ShowCheckBalanced();
            break;

        case enAtmMainMenue::LoginScreen:
            system("cls");
            Login();

            return;
        }
        cout << "\n\n Press any key to go back to Main Menue ... \n\n";
        system("pause>0");
    }
}

bool FindClientByAccountNumberAndPincode(string AccountNumber, string PinCode, stClientData &Client)
{
    vector<stClientData> vClients = LoadClientsDataFromFile(ClinetsFileName);

    for (stClientData C : vClients)
    {
        if (C.AccountNumber == AccountNumber && C.PinCode == PinCode)
        {
            Client = C;
            return true;
        }
    }
    return false;
}

void Login()
{
    string AccountNumber, PinCode;

    system("cls");
    cout << "===========================================\n";
    cout << "                   Login                   \n";
    cout << "===========================================\n";

    AccountNumber = ReadString(" Enter AccountNumber : ");
    PinCode = ReadString(" Enter PinCode : ");

    stClientData Client;
    if (FindClientByAccountNumberAndPincode(AccountNumber, PinCode, Client))
    {
        CurrentUser = Client;
        Start();
    }
    else
    {
        cout << " \n Invalid AccountNumber/PinCode!\n";
        system("pause>0");
        Login();
    }
}

int main()
{
    Login();

    return 0;
}