#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include<iomanip>
using namespace std;

string const FileName = "BankRecords.txt";

void StartProgm();

enum enUserChoices { Show = 1, Add = 2, Delete = 3, Update = 4, Find = 5, Transaction = 6, Exit = 7 };

enum enTransaction { Deposit = 1, Withdraw = 2, TotalBalances = 3, BackToMainMenu = 4 };
// Client Structure
struct stClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double Balance;
    bool MarkToDelete = false;

};


enUserChoices ReadUserChoice()
{
    int answer;
    cout << "Choose what do you want to do? [1 to 6]? ";
    cin >> answer;
    return (enUserChoices)answer;
}



void PrintFunctionLebel(string lebel)
{
    cout << "\n-------------------------------------------------\n";
    cout << "\t\t" << lebel << endl;
    cout << "-------------------------------------------------\n";
}


void ShowMainScreen()
{
    cout << "======================================================\n";
    cout << "\t\t\tMain Menue Screen\n";
    cout << "======================================================\n";
    cout << "\t[1] Show Client List.\n";
    cout << "\t[2] Add New Client.\n";
    cout << "\t[3] Delete Client.\n";
    cout << "\t[4] Update Client Info.\n";
    cout << "\t[5] Find Client.\n";
    cout << "\t[6] Transaction.\n";
    cout << "\t[7] Exit.\n";
    cout << "======================================================\n";
}
vector<stClient> UploadDataFromFileToVector();


bool CheckIfAccountNumberExists(string SearchAccounNumber)
{
    vector<stClient> AllClients = UploadDataFromFileToVector();
    for (stClient Client : AllClients)
    {
        if (Client.AccountNumber == SearchAccounNumber) return true;
    }
    return false;

}

// read client data
stClient ReadClient()
{
    stClient Client;
    cout << "Enter Account Number  ";
    getline(cin >> ws, Client.AccountNumber);
    while (CheckIfAccountNumberExists(Client.AccountNumber))
    {
        cout << "\nClient with Account Number " << Client.AccountNumber << " already exists!, enter another account Number ";
        getline(cin >> ws, Client.AccountNumber);
    }
    cout << "Enter Pincode  ";
    getline(cin, Client.PinCode);
    cout << "Enter Client Name  ";
    getline(cin, Client.Name);
    cout << "Enter Phone  ";
    getline(cin, Client.Phone);
    cout << "Enter Balance  ";
    cin >> Client.Balance;

    return Client;
}

//Convert the Client Structure to String Line
string ConvertRecordToString(stClient Client, string separator = "#//#")
{
    string ClientasString;
    ClientasString = Client.AccountNumber + separator;
    ClientasString += Client.PinCode + separator;
    ClientasString += Client.Name + separator;
    ClientasString += Client.Phone + separator;
    ClientasString += to_string(Client.Balance);
    return ClientasString;
}

//Add new Client to Bank File
void AddNewClient()
{
    system("cls");
    PrintFunctionLebel("Add Client Screen");
    fstream MyFile;
    string ClientString;
    stClient Client;
    //Read new Client Data
    Client = ReadClient();
    ClientString = ConvertRecordToString(Client);
    MyFile.open(FileName, ios::out | ios::app);
    if (MyFile.is_open())
    {
        MyFile << ClientString << endl;
        MyFile.close();
    }
}



void AddClients()
{
    PrintFunctionLebel("Add Client Screen");
    char answer = 'y';
    do
    {
        AddNewClient();
        cout << "\n\nDo you want to add more clients? ";
        cin >> answer;
    } while (toupper(answer) == 'Y');
}

//k888#//#8888#//#Ahmad Kasem#//#88888888#//#88.000000


vector<string> SplitString(string line, string seperator = "#//#")
{
    int index = 0;
    string word;
    vector<string> SplitedText;
    while ((index = line.find(seperator)) != string::npos)
    {
        word = line.substr(0, index);
        SplitedText.push_back(word);
        line.erase(0, index + seperator.length());
    }
    if (line != "") SplitedText.push_back(line);
    return SplitedText;
}

// function to convert vector to client structure
stClient ConvertVectorToRecord(vector<string> ClientVector)
{
    stClient Client;
    Client.AccountNumber = ClientVector[0];
    Client.PinCode = ClientVector[1];
    Client.Name = ClientVector[2];
    Client.Phone = ClientVector[3];
    Client.Balance = stod(ClientVector[4]);
    return Client;
}

// function which prints Client Record
void PrintClientRecord(stClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(15) << left << Client.PinCode;
    cout << "| " << setw(15) << left << Client.Name;
    cout << "| " << setw(15) << left << Client.Phone;
    cout << "| " << setw(15) << left << Client.Balance;
}


void PrintHeaders()
{
    cout << "------------------------------------------------------------------------------------------------" << endl;
    cout << "| " << setw(15) << left << "Account Number";
    cout << "| " << setw(15) << left << "PinCode";
    cout << "| " << setw(15) << left << "Client Name";
    cout << "| " << setw(15) << left << "Phone Number";
    cout << "| " << setw(15) << left << "Account Balance";
    cout << "\n------------------------------------------------------------------------------------------------" << endl;
}



//upload data from file and save them in vector
vector<stClient> UploadDataFromFileToVector()
{
    vector<stClient> AllClients;
    stClient Client;
    vector<string> SplittedText;
    fstream MyFile;
    MyFile.open(FileName, ios::in);
    if (MyFile.is_open())
    {
        string line;
        while (getline(MyFile, line))
        {
            SplittedText = SplitString(line);
            Client = ConvertVectorToRecord(SplittedText);
            AllClients.push_back(Client);
        }
        MyFile.close();
    }
    return AllClients;
}


//print records(client structures) 
void ShowDataOfAllClients()
{
    vector<stClient> AllClients;
    AllClients = UploadDataFromFileToVector();
    cout << "\t\t\tClient List(" << AllClients.size() << ") Client(s)." << endl;
    PrintHeaders();
    for (stClient Client : AllClients)
    {
        PrintClientRecord(Client);
        cout << endl;
    }
    cout << "------------------------------------------------------------------------------------------------" << endl;

}

//print the infos of the client

void PrintClientCard(stClient Client)
{
    cout << "\nThe following are the client details:\n";
    cout << "------------------------------\n";
    cout << "Account Number: " << Client.AccountNumber;
    cout << "\nPin Code: " << Client.PinCode;
    cout << "\nName: " << Client.Name;
    cout << "\nPhone: " << Client.Phone;
    cout << "\nAccount Balance: " << Client.Balance;
    cout << "\n------------------------------\n";
}

//function checks if a client with specific account number exists
bool MarkClientForDelete(vector<stClient>& AllClients, string AccountNumber, stClient& Client)
{
    for (stClient& lClient : AllClients)
    {
        if (lClient.AccountNumber == AccountNumber)
        {
            Client = lClient;
            lClient.MarkToDelete = true;
            return true;
        }
    }
    return false;
}



//function which upload data from vector to file
void UploadDataFromVectorToFile(vector<stClient> AllClients)
{
    string line;
    fstream MyFile;
    MyFile.open(FileName, ios::out);
    if (MyFile.is_open())
    {
        for (stClient Client : AllClients)
        {
            if (Client.MarkToDelete == false)
            {
                line = ConvertRecordToString(Client);
                MyFile << line << endl;
            }
        }
        MyFile.close();
    }
}


bool FindByAccountNumber(vector<stClient> AllClients, string AccountNumber, stClient& Client)
{
    for (stClient lClient : AllClients)
    {
        if (lClient.AccountNumber == AccountNumber)
        {
            Client = lClient;
            return true;
        }
    }
    return false;
}


void FindClient()
{
    PrintFunctionLebel("Find Client Screen");
    stClient Client;
    vector<stClient> AllClients;
    AllClients = UploadDataFromFileToVector();
    string AccountNumber;
    cout << "Please enter AccountNumber? ";
    cin >> AccountNumber;
    if (FindByAccountNumber(AllClients, AccountNumber, Client))
    {
        PrintClientCard(Client);
    }
    else
    {
        cout << "the client with " << AccountNumber << " does not exist" << endl;
    }
}




void DeleteClient()
{
    char answer = 'n';
    stClient Client;
    string SearchedAccountNumber;
    vector<stClient> AllClients;
    AllClients = UploadDataFromFileToVector();
    PrintFunctionLebel("Delete Client Screen");
    cout << "\nPlease enter AccountNumber? ";
    cin >> SearchedAccountNumber;
    if (MarkClientForDelete(AllClients, SearchedAccountNumber, Client))
    {
        PrintClientCard(Client);
        cout << "\n\nAre u sure you want to delete this client? y/n ? ";
        cin >> answer;
        if (toupper(answer) == 'Y')
        {
            UploadDataFromVectorToFile(AllClients);
            AllClients = UploadDataFromFileToVector();
            cout << "Client deleted Successfully!";
        }
    }
    else
    {
        cout << "Client with (" << SearchedAccountNumber << ") Account Number is NOT found";
    }
}

//ask for new client infos and assign them to client attributes
void AskNewClientInformation(stClient& Client)
{
    cout << "Enter Pincode ";
    getline(cin >> ws, Client.PinCode);
    cout << "Enter Client Name ";
    getline(cin, Client.Name);
    cout << "Enter Phone ";
    getline(cin, Client.Phone);
    cout << "Enter Balance ";
    cin >> Client.Balance;
}




//check if a client with specific account number
bool CheckIfClientExist(vector<stClient> AllClients, string SearchedAccountNumber, stClient& Client)
{
    for (stClient sClient : AllClients)
    {
        if (sClient.AccountNumber == SearchedAccountNumber)
        {
            Client = sClient;
            return true;
        }
    }
    return false;
}


void UpdateClient()
{
    PrintFunctionLebel("Update Client Screen");
    char answer = 'n';
    stClient Client;
    vector<stClient> AllClients;
    AllClients = UploadDataFromFileToVector();
    string ToUpdateAccountNumber;
    cout << "\nPlease enter AccountNumber? ";
    cin >> ToUpdateAccountNumber;

    if (CheckIfClientExist(AllClients, ToUpdateAccountNumber, Client))
    {
        PrintClientCard(Client);
        cout << "\n\nAre u sure you want to update this client? y/n ? ";
        cin >> answer;
        if (toupper(answer) == 'Y')
        {
            for (stClient& lClient : AllClients)
            {
                if (lClient.AccountNumber == ToUpdateAccountNumber)
                {
                    AskNewClientInformation(lClient);
                    UploadDataFromVectorToFile(AllClients);
                    cout << "Client updated successfully!\n";
                }
            }
        }
    }
    else
    {
        cout << "Client with (" << ToUpdateAccountNumber << ") Account Number is NOT found";
    }
}

void GoBackToMainMenu()
{
    cout << "\n\nPress any key to go back to main menu!...";
    system("pause>0");
    system("cls");
    StartProgm();
}


void UpdateClientBalance(string AccountNumber, short IncreaseOrDecreaseBalanceTo)
{
    vector<stClient> AllClients = UploadDataFromFileToVector();
    for (stClient& Client : AllClients)
    {
        if (Client.AccountNumber == AccountNumber)
        {
            Client.Balance += IncreaseOrDecreaseBalanceTo;
            UploadDataFromVectorToFile(AllClients);
            break;
        }
    }
}


bool DepositBalance()
{
    char answer = 'y';
    short deposit = 0;
    stClient Client;
    vector<stClient> AllClients = UploadDataFromFileToVector();
    string AccountNumber;
    PrintFunctionLebel("        Deposit Screen");
    cout << "Enter Account Number! ";
    cin >> AccountNumber;
    if (CheckIfClientExist(AllClients, AccountNumber, Client))
    {
        cout << "\nthe following are the client details: \n";
        PrintClientCard(Client);
        cout << "\nPlease enter Deposit amount? ";
        cin >> deposit;
        cout << "Are you sure you want perform this transaction? y/n ? ";
        cin >> answer;
        if (toupper(answer) == 'Y')
        {
            UpdateClientBalance(AccountNumber, deposit);
            cout << "\nClient updated successfully!\n";
            cout << "\nYour New Balance is [" << deposit + Client.Balance << "]!";
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        cout << "\nClient does't exist!\n";
        return false;
    }
}



bool WithdrawBalance()
{
    char answer = 'y';
    short withdraw = 0;
    stClient Client;
    vector<stClient> AllClients = UploadDataFromFileToVector();
    string AccountNumber;
    PrintFunctionLebel("        Withdraw Screen");
    cout << "Enter Account Number! ";
    cin >> AccountNumber;
    if (CheckIfClientExist(AllClients, AccountNumber, Client))
    {
        PrintClientCard(Client);
        cout << "\nPlease enter Withdraw amount? ";
        cin >> withdraw;
        while (withdraw > Client.Balance)
        {
            cout << "\nthe withdraw amount exeeds the Account Balance!\n ";
            cout << "\nPlease enter Withdraw amount? ";
            cin >> withdraw;
        }
        cout << "Are you sure you want perform this transaction? y/n ? ";
        cin >> answer;
        if (toupper(answer) == 'Y')
        {
            UpdateClientBalance(AccountNumber, -1 * withdraw);
            cout << "Client updated successfully!";
            cout << "\nYour New Balance is [" << Client.Balance - withdraw << "]!";
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        cout << "\nClient does't exist!\n";
        return false;
    }
}



void PrintClientBalance(stClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(25) << left << Client.Name;
    cout << "| " << setw(15) << left << Client.Balance;
}

void ShowBalancesList()
{
    int balances = 0;
    vector<stClient> AllClients = UploadDataFromFileToVector();
    cout << "Balances List (" << AllClients.size() << "Client(s)\n";
    cout << "------------------------------------------------------------------------------------------------" << endl;
    cout << "| " << setw(15) << left << "Account Number";
    cout << "| " << setw(25) << left << "Client Name";
    cout << "| " << setw(15) << left << "Account Balance";
    cout << "\n------------------------------------------------------------------------------------------------" << endl;
    for (stClient Client : AllClients)
    {
        balances += Client.Balance;
        PrintClientBalance(Client);
        cout << endl;
    }
    cout << "------------------------------------------------------------------------------------------------" << endl;
    cout << "               Total Balances = " << balances;
}

void ShowTransactionScreen();

void GoBackToTransactionMenu()
{
    cout << "\n\nPress any key to go back to Transaction menu!...";
    system("pause>0");
    system("cls");
    ShowTransactionScreen();
}


void PerformTransActionMenu(enTransaction Choice)
{
    switch (Choice)
    {
    case enTransaction::Deposit:
        system("cls");
        DepositBalance();
        GoBackToTransactionMenu();
    case enTransaction::Withdraw:
        system("cls");
        WithdrawBalance();
        GoBackToTransactionMenu();
    case enTransaction::TotalBalances:
        system("cls");
        ShowBalancesList();
        GoBackToTransactionMenu();
    case enTransaction::BackToMainMenu:
        system("cls");
        StartProgm();

    }
}

short ReadTransActionChoice()
{
    short TransActionChoice;
    cout << "Choose what do you want to do ? [1-4]? ";
    cin >> TransActionChoice;
    return TransActionChoice;

}

void ShowTransactionScreen()
{
    cout << "======================================================\n";
    cout << "\t\t\tTransaction Menue Screen\n";
    cout << "======================================================\n";
    cout << "\t[1] Deposit.\n";
    cout << "\t[2] Withdraw.\n";
    cout << "\t[3] Total Balances.\n";
    cout << "\t[4] Main Menue.\n";
    cout << "======================================================\n";
    PerformTransActionMenu((enTransaction)ReadTransActionChoice());
}




void PerfomrMainMenueAction(enUserChoices answer)
{
    switch (answer) {
    case enUserChoices::Show:
        system("cls");
        ShowDataOfAllClients();
        GoBackToMainMenu();
    case enUserChoices::Add:
        system("cls");
        AddClients();
        GoBackToMainMenu();
    case enUserChoices::Delete:
        system("cls");
        DeleteClient();
        GoBackToMainMenu();
    case enUserChoices::Update:
        system("cls");
        UpdateClient();
        GoBackToMainMenu();
    case enUserChoices::Find:
        system("cls");
        FindClient();
        GoBackToMainMenu();
    case enUserChoices::Transaction:
        system("cls");
        ShowTransactionScreen();
        GoBackToMainMenu();
    case enUserChoices::Exit:
        system("cls");
        break;
    default:
        break;
    }

}



void StartProgm()
{
    ShowMainScreen();
    PerfomrMainMenueAction((enUserChoices)ReadUserChoice());
}



int main()
{
    StartProgm();
    return 0;
}