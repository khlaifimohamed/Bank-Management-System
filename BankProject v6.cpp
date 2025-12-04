#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

const string ClientsFileName = "Clients.txt";
const string UsersFileName = "Users.txt";
void ShowMainMenueScreen(); // forward declaration
void ShowTransactionsScreen();
void ShowManagmentScreen();
void Login();
enum enMainMenueOption
{
    ShowClient = 1,
    AddNewClient = 2,
    DeleteClient = 3,
    UpdateClient = 4,
    FindClient = 5,
    Transactions = 6,
    Managment = 7,
    Logout = 8
};
enum enTransactionMenueOption
{
    Deposit = 1,
    WithDraw = 2,
    TotalBalances = 3,
    MainMenu = 4

};
enum enManagmentMenueOption
{
    ListUser = 1,
    AddUser = 2,
    DeleteUser = 3,
    UpdateUser = 4,
    FindUser = 5,
    sMainMenu = 6
};
enum enPermissions
{
    pAll = -1,
    pListClients = 1,
    pAddCLients = 2,
    pDeleteClients = 4,
    pUpdateClients = 8,
    pFindClients = 16,
    pTransactions = 32,
    pManageUsers = 64
};
struct stClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance;
    bool MarkForDelete = false;
};
struct stUser
{
    string UserName;
    string PassWord;
    int Permissions = 0;
    bool MarkForDelete = false;
};
stUser CurrentUser;
int ReadNumber(string message)
{
    int number;
    cout << message;
    cin >> number;
    return number;
}
vector<string> SplitString(string S1, string Delim)
{
    vector<string> vString;
    short pos = 0;
    string sWord;                     // define a string variable

    // use find() function to get the position of the delimiters
    while ((pos = S1.find(Delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos);    // store the word
        if (sWord != "")
        {
            vString.push_back(sWord);
        }
        S1.erase(0, pos + Delim.length());
    }

    if (S1 != "")
    {
        vString.push_back(S1);        // it adds last word of the string.
    }
    return vString;
}
stUser  ConvertLinetoUserRecord(string Line) {
    vector <string> vInfo;
    stUser User;
    vInfo = SplitString(Line, "#//#");
    if (vInfo.size() < 3) {
        return User;
    }
    User.UserName = vInfo[0];
    User.PassWord = vInfo[1];
    User.Permissions = stoi(vInfo[2]);
    return User;
}
bool CheckPermissions(enPermissions Permission) {
    if (CurrentUser.Permissions == enPermissions::pAll) {
        return true;
    }
    return ((CurrentUser.Permissions & Permission) == Permission);
}
void ShowAccessDeniedMessage() {
    cout << "\n-----------------------------------\n";
    cout << "\tAccess Denied Please  contact the ADMIN :-)";
    cout << "\n-----------------------------------\n";
}
vector <stUser> LoadUsersFromFile(string FileName) {

    vector<stUser> vUsers;
    fstream MyFile;
    MyFile.open(FileName, ios::in);   // read Mode

    if (MyFile.is_open())
    {
        string Line;
        stUser User;

        while (getline(MyFile, Line))
        {
            // we push the all file content to the vector with type structer.
            User = ConvertLinetoUserRecord(Line);
            vUsers.push_back(User);
        }
        MyFile.close();
    }
    return vUsers;
}

string ReadClientAccountNumber()
{
    string AccountNumber = "";
    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;
    return AccountNumber;
}
short ReadMainMenueOption()
{
    short choice = 0;
    do
    {
        cout << "Choose What do you want to do ? [1 to 8] ";
        cin >> choice;
    } while (choice < 1 || choice > 8);

    return choice;
}

stClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{
    stClient Client;
    vector<string> vClientData;
    vClientData = SplitString(Line, Seperator);

    if (vClientData.size() != 5)
    {
        // Return an empty client if data is invalid
        Client.AccountNumber = "";
        return Client;
    }

    Client.AccountNumber = vClientData[0];
    Client.PinCode = vClientData[1];
    Client.Name = vClientData[2];
    Client.Phone = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]);   // cast string to double
    return Client;
}
string ConvertRecordToLine(stClient Client, string Seperator = "#//#")
{
    // we convert one structer to a string
    string stClientRecord = "";
    stClientRecord += Client.AccountNumber + Seperator;
    stClientRecord += Client.PinCode + Seperator;
    stClientRecord += Client.Name + Seperator;
    stClientRecord += Client.Phone + Seperator;
    stClientRecord += to_string(Client.AccountBalance);
    return stClientRecord;
}

vector<stClient> LoadCleintsDataFromFile(string FileName)
{
    vector<stClient> vClients;
    fstream MyFile;
    MyFile.open(FileName, ios::in);   // read Mode

    if (MyFile.is_open())
    {
        string Line;
        stClient Client;

        while (getline(MyFile, Line))
        {
            // we push the all file content to the vector with type structer.
            Client = ConvertLinetoRecord(Line);
            vClients.push_back(Client);
        }
        MyFile.close();
    }
    return vClients;
}
vector<stClient> SaveCleintsDataToFile(string FileName, vector<stClient> vClients)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);   // overwrite
    string DataLine;

    if (MyFile.is_open())
    {
        for (stClient ClientData : vClients)
        {
            if (ClientData.MarkForDelete == false)   // false by default
            {
                // we only write records that are not marked for delete.
                DataLine = ConvertRecordToLine(ClientData);
                MyFile << DataLine << endl;
            }
        }
        MyFile.close();
    }
    return vClients;
}
void GoBackToTransactionMenue() {
    cout << "\n\nPress any key to go back to Transaction Menue ... ";
    system("pause >0");
    ShowTransactionsScreen();
}
void GoBackToManagmentMenu() {
    cout << "\n\nPress any key to go back to Managment Menue ... ";
    system("pause >0");
    ShowManagmentScreen();
}

void GoBackToMainMenue() {
    cout << "\n\nPress any key to go back to Main Menue ... ";
    system("pause >0");
    ShowMainMenueScreen();
}
void ShowEndScreen() {
    cout << "\n-----------------------------------\n";
    cout << "\tProgram Ends :-)";
    cout << "\n-----------------------------------\n";
}
void PrintClientRecord(stClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(10) << left << Client.PinCode;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.Phone;
    cout << "| " << setw(12) << left << Client.AccountBalance;
}
void PrintUserRecord(stUser User)
{
    cout << "| " << setw(15) << left << User.UserName;
    cout << "| " << setw(10) << left << User.PassWord;
    cout << "| " << setw(40) << left << User.Permissions;

}
void PrintClientRecord2(stClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.AccountBalance;
}
void ShowAllClientsScreen() {
    if (!CheckPermissions(enPermissions::pListClients)) {
        ShowAccessDeniedMessage();
        return;
    }
    vector <stClient> vClients = LoadCleintsDataFromFile(::ClientsFileName);
    cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
    cout << "\n______________________________________________________________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n______________________________________________________________________________________________\n" << endl;
    if (vClients.size() == 0) {
        cout << "\t\t\t\tNo Clients Available In the System!";
    }
    else
    {
        for (stClient Client : vClients) {
            PrintClientRecord(Client);
            cout << endl;
        }
    }
}
bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{

    fstream MyFile;
    MyFile.open(FileName, ios::in);   // read Mode

    if (MyFile.is_open())
    {
        string Line;
        stClient Client;

        while (getline(MyFile, Line))
        {
            Client = ConvertLinetoRecord(Line);
            if (Client.AccountNumber == AccountNumber)
            {
                MyFile.close();   // you need to close the file before go out from the function.
                return true;
            }

        }
        MyFile.close();
    }
    return false;
}
bool FindClientByAccountNumber(string AccountNumber, string FileName, stClient& Client) {
    fstream MyFile;
    stClient sClient;
    MyFile.open(FileName, ios::in);
    if (MyFile.is_open()) {
        string Line;
        while (getline(MyFile, Line)) {
            sClient = ConvertLinetoRecord(Line);
            if (sClient.AccountNumber == AccountNumber) {
                Client = sClient;
                MyFile.close();
                return true;
            }
        }
        MyFile.close();
    }
    return false;
}
stClient AddClient() {
    stClient Client;
    cout << "Enter your Account Number";
    getline(cin >> ws, Client.AccountNumber);
    while (ClientExistsByAccountNumber(Client.AccountNumber, ::ClientsFileName)) {
        cout << "\nClient With [" << Client.AccountNumber << "] already exists, Enter Another Account : ";
        getline(cin >> ws, Client.AccountNumber);
    }
    cout << "Enter PinCode? ";
    getline(cin >> ws, Client.PinCode);
    cout << "Enter Name? ";
    getline(cin, Client.Name);
    cout << "Enter Phone? ";
    getline(cin, Client.Phone);
    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;

    return Client;
}
void AddClientToFile(string Line) {
    fstream MyFile;
    MyFile.open(::ClientsFileName, ios::out | ios::app);
    if (MyFile.is_open()) {
        MyFile << Line << "\n";
        MyFile.close();
    }
}
void AddNewClientFn() {
    stClient Client;
    string Line = "";
    Client = AddClient();
    Line = ConvertRecordToLine(Client);
    AddClientToFile(Line);
}
void AddNewClients() {
    vector<stClient> vClient;
    char addMore = 'y';

    do
    {
        system("cls");
        cout << "\nAdding New Client : \n ";
        AddNewClientFn();
        cout << "Clinets Added Successfully do you want to add more clients ? ";
        cin >> addMore;
    } while (toupper(addMore) == 'Y');
}
void ShowAddNewClientsScreen() {
    if (!CheckPermissions(enPermissions::pAddCLients)) {
        ShowAccessDeniedMessage();
        return;
    }
    cout << "\n-------------------------------------\n";
    cout << "\t Add New Client Screen : ";
    cout << "\n-------------------------------------\n";
    AddNewClients();
}
void PrintClientCard(stClient Client)
{
    cout << "\nThe following are the client details:\n";
    cout << "\nAccout Number: " << Client.AccountNumber;
    cout << "\nPin Code : " << Client.PinCode;
    cout << "\nName : " << Client.Name;
    cout << "\nPhone : " << Client.Phone;
    cout << "\nAccount Balance: " << Client.AccountBalance;
}
bool MarkClientForDelete(string AccNumber, vector <stClient>& vClients) {
    for (stClient& sClient : vClients) {
        if (sClient.AccountNumber == AccNumber) {
            sClient.MarkForDelete = true;
            return true;
        }
    }
    return false;
}
void DeleteClientFn(vector <stClient>& vCleints) {
    string AccountNumber;
    stClient Client;
    char Answer = 'n';
    cout << "Enter the account Number\n";
    getline(cin >> ws, AccountNumber);
    while (!FindClientByAccountNumber(AccountNumber, ::ClientsFileName, Client)) {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
        getline(cin >> ws, AccountNumber);
    }
    PrintClientCard(Client);
    cout << "\n\nAre you sure you want delete this client? y/n ? ";
    cin >> Answer;
    if (toupper(Answer) == 'Y') {
        MarkClientForDelete(Client.AccountNumber, vCleints);
        SaveCleintsDataToFile(::ClientsFileName, vCleints);
        vCleints = LoadCleintsDataFromFile(::ClientsFileName);
        cout << "\n\nClient Deleted Successfully.\n";
    }

}
void ShowDeleteClientScreen() {
    if (!CheckPermissions(enPermissions::pDeleteClients)) {
        ShowAccessDeniedMessage();
        return;
    }
    cout << "\n-------------------------------------\n";
    cout << "\t Delete Client Screen : ";
    cout << "\n-------------------------------------\n";
    vector <stClient> vCleints = LoadCleintsDataFromFile(::ClientsFileName);
    DeleteClientFn(vCleints);
}
stClient UpdateClientInfo(stClient Client) {
    stClient sClient;
    sClient.AccountNumber = Client.AccountNumber;
    cout << "Enter PinCode? ";
    getline(cin >> ws, sClient.PinCode);
    cout << "Enter Name? ";
    getline(cin, sClient.Name);
    cout << "Enter Phone? ";
    getline(cin, sClient.Phone);
    cout << "Enter AccountBalance? ";
    cin >> sClient.AccountBalance;
    return sClient;
}
void UpdateClients(string AccNumber, vector <stClient>& vClients) {
    for (stClient& Client : vClients) {
        if (Client.AccountNumber == AccNumber) {
            Client = UpdateClientInfo(Client);
            break;
        }
    }
}
void UpdateClientFn(vector <stClient>& vClients) {
    string AccountNumber;
    stClient Client;
    char Answer = 'n';
    cout << "Enter the account Number\n";
    getline(cin >> ws, AccountNumber);
    while (!FindClientByAccountNumber(AccountNumber, ::ClientsFileName, Client)) {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
        getline(cin >> ws, AccountNumber);
    }
    PrintClientCard(Client);
    cout << "\n\nAre you sure you want Update this client? y/n ? ";
    cin >> Answer;
    if (toupper(Answer) == 'Y') {
        Client.AccountNumber = AccountNumber;
        UpdateClients(Client.AccountNumber, vClients);
        SaveCleintsDataToFile(::ClientsFileName, vClients);
        cout << "\n\nClient Updated Successfully.\n";
    }
}
void ShowUpdateClientScreen() {
    if (!CheckPermissions(enPermissions::pUpdateClients)) {
        ShowAccessDeniedMessage();
        return;
    }
    cout << "\n-------------------------------------\n";
    cout << "\t Update Client Screen : ";
    cout << "\n-------------------------------------\n";
    vector <stClient> vCleints = LoadCleintsDataFromFile(::ClientsFileName);
    UpdateClientFn(vCleints);
}
void ShowFindClientScreen() {
    if (!CheckPermissions(enPermissions::pFindClients)) {
        ShowAccessDeniedMessage();
        return;
    }
    cout << "\n-----------------------------------\n";
    cout << "\tFind Client Screen";
    cout << "\n-----------------------------------\n";
    vector <stClient> vCleints = LoadCleintsDataFromFile(::ClientsFileName);
    string AccNumber = ReadClientAccountNumber();
    stClient Client;
    if (!FindClientByAccountNumber(AccNumber, ::ClientsFileName, Client)) {
        cout << "\nClient with Account Number (" << AccNumber << ") is Not Found!";
    }
    else
    {
        PrintClientCard(Client);
    }
}
short ReadTransactionOption()
{
    short choice = 0;
    do
    {
        cout << "Choose What do you want to do ? [1 to 4] ";
        cin >> choice;
    } while (choice < 1 || choice > 4);

    return choice;
}
bool PerformTransaction(string AccountNumber, int Amount, vector <stClient>& vClients) {
    char Answer;
    cout << "Are you sure do you want to add this transaction\n";
    cin >> Answer;
    if (toupper(Answer) == 'Y') {
        for (stClient& sClient : vClients) {
            if (sClient.AccountNumber == AccountNumber) {
                sClient.AccountBalance += Amount;
                SaveCleintsDataToFile(::ClientsFileName, vClients);
                cout << "\n\nClient Deposit Updated Successfully.\n";
                cout << "\n\nYour New Balance is " << sClient.AccountBalance << "\n";
                return true;
            }
        }
    }
    return false;
}
void DepositFn() {
    cout << "\n===============================================\n";
    cout << "\t\t Main Menue Screen :\n";
    cout << "===============================================\n\n";
    string AccountNumber = ReadClientAccountNumber();
    stClient Client;
    vector <stClient> vClients = LoadCleintsDataFromFile(::ClientsFileName);
    while (!FindClientByAccountNumber(AccountNumber, ::ClientsFileName, Client)) {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
        getline(cin >> ws, AccountNumber);
    }
    PrintClientCard(Client);
    int DepositAmount;
    cout << "\n Please Enter deposit amount\n";
    cin >> DepositAmount;
    PerformTransaction(AccountNumber, DepositAmount, vClients);

}
void WithDrawFn() {
    cout << "\n===============================================\n";
    cout << "\t\t Main Menue Screen :\n";
    cout << "===============================================\n\n";
    string AccountNumber = ReadClientAccountNumber();
    stClient Client;
    vector <stClient> vClients = LoadCleintsDataFromFile(::ClientsFileName);
    char Answer;
    while (!FindClientByAccountNumber(AccountNumber, ::ClientsFileName, Client)) {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
        getline(cin >> ws, AccountNumber);
    }
    PrintClientCard(Client);
    int WithDrawAmount;
    cout << "\n Please Enter WithDraw amount\n";
    cin >> WithDrawAmount;
    while (WithDrawAmount > Client.AccountBalance) {
        cout << "\n you don't have enough Balance you can only get " << Client.AccountBalance << "\n";
        cout << "\n Please Enter WithDraw amount\n";
        cin >> WithDrawAmount;
    }
    PerformTransaction(AccountNumber, -1 * WithDrawAmount, vClients);

}
void ShowTotalBalances() {
    vector <stClient> vClients = LoadCleintsDataFromFile(::ClientsFileName);
    cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
    cout << "\n______________________________________________________________________________________________\n" << endl;
    cout << "| " << left << setw(15) << "Accout Number";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Balance";
    cout << "\n______________________________________________________________________________________________\n" << endl;
    if (vClients.size() == 0) {
        cout << "\t\t\t\tNo Clients Available In the System!";
    }
    else
    {
        int SumBalances = 0;
        for (stClient Client : vClients) {
            SumBalances += Client.AccountBalance;
            PrintClientRecord2(Client);
            cout << endl;
        }
        cout << "\t\t\t\tTotal Balances = " << SumBalances;
    }

}
void PerfromTransactionMenueOption(enTransactionMenueOption Option) {
    switch (Option) {
    case enTransactionMenueOption::Deposit:
        system("cls");
        DepositFn();
        GoBackToTransactionMenue();
        break;
    case enTransactionMenueOption::WithDraw:
        system("cls");
        WithDrawFn();
        GoBackToTransactionMenue();
        break;
    case enTransactionMenueOption::TotalBalances:
        system("cls");
        ShowTotalBalances();
        GoBackToTransactionMenue();
        break;
    case enTransactionMenueOption::MainMenu:
        ShowMainMenueScreen();
        break;
    }
}
void ShowTransactionsScreen() {
    if (!CheckPermissions(enPermissions::pTransactions)) {
        ShowAccessDeniedMessage();
        return;
    }
    system("cls");
    cout << "\n===============================================\n";
    cout << "\t\t Main Menue Screen :\n";
    cout << "===============================================\n\n";
    cout << "\t[1] Deposit . \n";
    cout << "\t[2] WithDraw . \n";
    cout << "\t[3] Total Balances . \n";
    cout << "\t[4] Main Menu. . \n";
    cout << "\n=================================================\n";
    PerfromTransactionMenueOption((enTransactionMenueOption)ReadTransactionOption());
}
int ReadManagmentOption() {
    int Option;
    do
    {
        cout << "Choose What do you want to do ? [1 to 6] ";
        cin >> Option;
    } while (Option < 1 || Option > 6);
    return Option;
}
void ListUsersScreen() {
    vector <stUser> vUsers = LoadUsersFromFile(::UsersFileName);
    cout << "\n\t\t\t\t\tUser List (" << vUsers.size() << ") User(s).";
    cout << "\n______________________________________________________________________________________________\n" << endl;
    cout << "| " << left << setw(15) << " User Name";
    cout << "| " << left << setw(10) << " PassWord";
    cout << "| " << left << setw(40) << " Permissions";
    cout << "\n______________________________________________________________________________________________\n" << endl;
    if (vUsers.size() == 0) {
        cout << "\t\t\t\tNo Users Available In the System!";
    }
    else
    {
        for (stUser User : vUsers) {
            PrintUserRecord(User);
            cout << endl;
        }
    }
}
bool FindUserByNameAndPassword(string UserName,string PassWord, stUser& User) {
    vector <stUser> vUsers = LoadUsersFromFile(::UsersFileName);
    for (stUser& sUser : vUsers) {
        if (sUser.UserName == UserName && sUser.PassWord == PassWord) {
            User = sUser;
            return true;
        }
    }
    return false;
}
string ConvertUserToLine(stUser User) {
    string Line = "";
    Line += User.UserName + "#//#";
    Line += User.PassWord + "#//#";
    Line += to_string(User.Permissions);
    return Line;
}
void AddNewUserToFile(stUser User) {
    fstream MyFile;
    string Line = ConvertUserToLine(User);
    MyFile.open(::UsersFileName, ios::app);
    if (MyFile.is_open()) {
        MyFile << Line << "\n";
        MyFile.close();
    }
}
bool FindUserByName(string UserName , stUser& User) {
    vector <stUser> vUsers = LoadUsersFromFile(::UsersFileName);
    for (stUser& sUser : vUsers) {
        if (sUser.UserName == UserName) {
            User = sUser;
            return true;
        }
    }
    return false;
}
int ReadPermissionsToSet() {
    char FullAccess;
    int Permissions = 0;
    cout << "Do you want to give full access? y/n";
    cin >> FullAccess;
    if (toupper(FullAccess) == 'Y') {
        return -1;
    }
    else
    {
        cout << "\nDo you want to give access to:\n";
        char Access;
        cout << "Show Client List? y/n?";
        cin >> Access;
        if (toupper(Access) == 'Y') {
            Permissions += enPermissions::pListClients;
        }
        cout << "Add New Client? y/n?";
        cin >> Access;
        if (toupper(Access) == 'Y') {
            Permissions += enPermissions::pAddCLients;
        }
        cout << "Delete Client? y/n?";
        cin >> Access;
        if (toupper(Access) == 'Y') {
            Permissions += enPermissions::pDeleteClients;
        }
        cout << "Update Client? y/n?";
        cin >> Access;
        if (toupper(Access) == 'Y') {
            Permissions += enPermissions::pUpdateClients;
        }
        cout << "Find Client? y/n?";
        cin >> Access;
        if (toupper(Access) == 'Y') {
            Permissions += enPermissions::pFindClients;
        }
        cout << "Transactions? y/n?";
        cin >> Access;
        if (toupper(Access) == 'Y') {
            Permissions += enPermissions::pTransactions;
        }
        cout << "Manage Users? y/n?";
        cin >> Access;
        if (toupper(Access) == 'Y') {
            Permissions += enPermissions::pManageUsers;
        }
    }
    return Permissions;
}
stUser ReadUser() {
    stUser User;
    cout << "Enter UserName:";
    getline(cin >> ws, User.UserName);
    while (FindUserByName(User.UserName , User)) {
        cout << "User with [" << User.UserName << "] already exists . Enter another UserName:";
        getline(cin >> ws, User.UserName);
    }
    cout << "Enter PassWord:";
    getline(cin, User.PassWord);
    User.Permissions = ReadPermissionsToSet();
    return User;
}
void AddNewUser() {
    stUser User;
    User = ReadUser();
    AddNewUserToFile(User);
}
void AddNewUsers() {
    char AskNewUser = 'n';
    do
    {
        cout << "Adding new User";
        AddNewUser();
        cout << "User Added Succesfully, Do you want to add more users? y/n ?";
        cin >> AskNewUser;
    } while (toupper(AskNewUser) == 'Y');

}
void AddUsersScreen() {
    system("cls");
    cout << "\n===============================================\n";
    cout << "\t\t Add New User Screen :\n";
    cout << "===============================================\n\n";
    AddNewUsers();
}
void SaveUsersToFile(vector <stUser> vUsers) {
    fstream MyFile;
    MyFile.open(::UsersFileName, ios::out);
    if (MyFile.is_open()) {
        for (stUser& sUser : vUsers) {
            string Line = ConvertUserToLine(sUser);
            if (sUser.MarkForDelete == false) {
                MyFile << Line << "\n";
            }
        }
        MyFile.close();
    }
}
void PrintUserCard(stUser User) {
    cout << "\nThe following are the User details:\n";
    cout << "\n===============================================\n";
    cout << "\nUser Name: " << User.UserName;
    cout << "\nPassWord : " << User.PassWord;
    cout << "\nPermissions : " << User.Permissions;
    cout << "\n===============================================\n";
}
void DeleteUsersScreen() {
    stUser User;
    cout << "Enter the UserName:";
    getline(cin >> ws, User.UserName);
    if (User.UserName == "Admin") {
        cout << "you can not delete the admin";
    }
    else
    {
        while (!FindUserByName(User.UserName, User)) {
            cout << "There is no user with [" << User.UserName << "] name\n";
            cout << "Enter the UserName:";
            getline(cin >> ws, User.UserName);
        }
        PrintUserCard(User);
        cout << "Are you sure you want delete this user? y/n?";
        char AskForDelete;
        cin >> AskForDelete;
        vector <stUser> vUsers = LoadUsersFromFile(::UsersFileName);
        if (toupper(AskForDelete) == 'Y') {
            for (stUser& sUser : vUsers) {
                if (sUser.UserName == User.UserName) {
                    sUser.MarkForDelete = true;
                }
            }
            SaveUsersToFile(vUsers);
            cout << "User Deleted succesfully";
        }
    }

}
void UpdateUsersToFile(vector <stUser> vUsers, stUser User) {
    fstream MyFile;
    MyFile.open(::UsersFileName, ios::out);
    if (MyFile.is_open()) {
        for (stUser& sUser : vUsers) {
            string Line = ConvertUserToLine(sUser);
            if (sUser.UserName == User.UserName) {
                Line = ConvertUserToLine(User);
            }
            MyFile << Line << "\n";
        }
        MyFile.close();
    }
}
void UpdateUsersScreen() {
    stUser User;
    cout << "Enter the UserName:";
    getline(cin >> ws, User.UserName);
    vector <stUser> vUsers = LoadUsersFromFile(::UsersFileName);
    while (!FindUserByName(User.UserName, User)) {
        cout << "There is no user with [" << User.UserName << "] name\n";
        cout << "Enter the UserName:";
        getline(cin >> ws, User.UserName);
    }
    PrintUserCard(User);
    cout << "Are you sure you want Update this user? y/n?";
    char AskForDelete;
    cin >> AskForDelete;
    if (toupper(AskForDelete) == 'Y') {
        cout << "Enter PassWord:";
        cin >> User.PassWord;
        User.Permissions = ReadPermissionsToSet();
        UpdateUsersToFile(vUsers, User);
        cout << "User Deleted succesfully";
    }
}
void FindUsersScreen() {
    if (!CheckPermissions(enPermissions::pListClients)) {
        ShowAccessDeniedMessage();
        return;
    }
    system("cls");
    cout << "\n===============================================\n";
    cout << "\t\t Find User Screen :\n";
    cout << "===============================================\n\n";
    stUser User;
    cout << "Enter the User Name:";
    getline(cin >> ws, User.UserName);
    if (FindUserByName(User.UserName, User)) {
        PrintUserCard(User);
    }
    else
    {
        cout << "There is no User with [" << User.UserName << "] User Name\n";
    }
}
void PerformManagmentOption(enManagmentMenueOption Option) {
    switch (Option) {
    case ListUser:
        system("cls");
        ListUsersScreen();
        GoBackToManagmentMenu();
        break;
    case AddUser:
        system("cls");
        AddUsersScreen();
        GoBackToManagmentMenu();
        break;
    case DeleteUser:
        system("cls");
        DeleteUsersScreen();
        GoBackToManagmentMenu();
        break;
    case UpdateUser:
        system("cls");
        UpdateUsersScreen();
        GoBackToManagmentMenu();
        break;
    case FindUser:
        system("cls");
        FindUsersScreen();
        GoBackToManagmentMenu();
        break;
    }
}
void ShowManagmentScreen() {
    if (!CheckPermissions(enPermissions::pManageUsers)) {
        ShowAccessDeniedMessage();
        return;
    }
    system("cls");
    cout << "\n===============================================\n";
    cout << "\t\t Manage Users Menue Screen :\n";
    cout << "===============================================\n\n";
    cout << "\t[1] List Users . \n";
    cout << "\t[2] Add New User . \n";
    cout << "\t[3] Delete User . \n";
    cout << "\t[4] Update User . \n";
    cout << "\t[5] Find User . \n";
    cout << "\t[6] Main Menue . \n";
    cout << "\n=================================================\n";
    PerformManagmentOption((enManagmentMenueOption)ReadManagmentOption());
}
void PerformMainMenueOption(enMainMenueOption MainMenueOption)
{
    switch (MainMenueOption)
    {
    case ShowClient:
        system("cls");
        ShowAllClientsScreen();
        GoBackToMainMenue();
        break;
    case AddNewClient:
        system("cls");
        ShowAddNewClientsScreen();
        GoBackToMainMenue();
        break;
    case DeleteClient:
        system("cls");
        ShowDeleteClientScreen();
        GoBackToMainMenue();
        break;
    case UpdateClient:
        system("cls");
        ShowUpdateClientScreen();
        GoBackToMainMenue();
        break;
    case FindClient:
        system("cls");
        ShowFindClientScreen();
        GoBackToMainMenue();
        break;
    case Transactions:
        system("cls");
        ShowTransactionsScreen();
        GoBackToMainMenue();
        break;
    case Managment:
        system("cls");
        ShowManagmentScreen();
        GoBackToMainMenue();
        break;
    case Logout:
        system("cls");
        Login();
        break;
    default:
        break;
    }
}

void ShowMainMenueScreen() {
    system("cls");
    cout << "\n===============================================\n";
    cout << "\t\t Main Menue Screen :\n";
    cout << "===============================================\n\n";
    cout << "\t[1] Show Client List . \n";
    cout << "\t[2] Add New Client . \n";
    cout << "\t[3] Delete Client . \n";
    cout << "\t[4] Update Client Info. . \n";
    cout << "\t[5] Find Client . \n";
    cout << "\t[6] Transactions . \n";
    cout << "\t[7] Manage Users . \n";
    cout << "\t[8] Logout . \n";
    cout << "\n=================================================\n";
    PerformMainMenueOption((enMainMenueOption)ReadMainMenueOption());
}

bool UserExist(stUser User, vector <stUser>& vUsers) {
    for (stUser& sUser : vUsers) {
        if (User.UserName == sUser.UserName && User.PassWord == sUser.PassWord) {
            return true;
        }
    }
    return false;
}
bool LoadUserInfo(string UserName, string PassWord) {
    return FindUserByNameAndPassword(UserName, PassWord, CurrentUser);
}
void Login() {
    bool LoginFail = false;
    do
    {
        system("cls");
        cout << "\n===============================================\n";
        cout << "\t\t Login Screen :\n";
        cout << "===============================================\n\n";
        if (LoginFail) {
            cout << "Invalid UserName/PassWord\n";
        }
        string UserName;
        cout << "Enter the user name:";
        cin >> UserName;
        cout << "\n";
        string PassWord;
        cout << "Enter the PassWord:";
        cin >> PassWord;
        LoginFail = !LoadUserInfo(UserName, PassWord);
    } while (LoginFail);
   
    
   
    ShowMainMenueScreen();

}
int main()
{
    Login();
    system("pause >0");
}
