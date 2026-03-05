
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;

class BankAccount
{
protected:
    int accountID;
    string holderName;
    double balanceAmount;
    unsigned int permissionFlags;
    vector<double> transactionHistory;
    vector<unsigned int> encodedTransactions;

public:
    BankAccount(int id, string name, double balance, unsigned int permissions)
    {
        accountID = id;
        holderName = name;
        balanceAmount = balance;
        permissionFlags = permissions;
    }

    virtual string getAccountType() = 0;

    int getID()
    {
        return accountID;
    }

    double getBalance()
    {
        return balanceAmount;
    }

    unsigned int encodeTransaction(unsigned int type, unsigned int amount)
    {
        unsigned int value = (type << 28) | (amount & 0x0FFFFFFF);
        return value;
    }

    void recordTransaction(double amount, unsigned int type)
    {
        transactionHistory.push_back(amount);
        encodedTransactions.push_back(encodeTransaction(type, (unsigned int)amount));
    }

    virtual void depositAmount(double amount) = 0;
    virtual void withdrawAmount(double amount) = 0;

    void displayAccount()
    {
        cout << "\nAccount ID: " << accountID << endl;
        cout << "Holder Name: " << holderName << endl;
        cout << "Balance: " << balanceAmount << endl;
        cout << "Permissions: " << permissionFlags << endl;

        cout << "Transactions: ";

        for (int i = 0; i < transactionHistory.size(); i++)
        {
            cout << transactionHistory[i] << " ";
        }

        cout << endl;
    }

    void saveToFile(ofstream &writer)
    {
        writer << "ACCOUNT " << getAccountType() << endl;

        writer << accountID << " "
               << holderName << " "
               << balanceAmount << " "
               << permissionFlags << endl;

        writer << "TRANSACTIONS" << endl;

        for (int i = 0; i < transactionHistory.size(); i++)
        {
            writer << transactionHistory[i] << endl;
        }
    }

    virtual ~BankAccount() {}
};

class SavingsAccount : public BankAccount
{
public:
    SavingsAccount(int id, string name, double balance, unsigned int permissions)
        : BankAccount(id, name, balance, permissions) {}

    string getAccountType()
    {
        return "Savings";
    }

    void depositAmount(double amount)
    {
        if (!(permissionFlags & 2))
        {
            cout << "Deposit not allowed.\n";
            return;
        }

        balanceAmount += amount;
        recordTransaction(amount, 1);
    }

    void withdrawAmount(double amount)
    {
        if (!(permissionFlags & 1))
        {
            cout << "Withdrawal not allowed.\n";
            return;
        }

        if (amount > balanceAmount)
        {
            cout << "Insufficient Balance.\n";
            return;
        }

        balanceAmount -= amount;
        recordTransaction(-amount, 2);
    }
};

class CurrentAccount : public BankAccount
{
public:
    CurrentAccount(int id, string name, double balance, unsigned int permissions)
        : BankAccount(id, name, balance, permissions) {}

    string getAccountType()
    {
        return "Current";
    }

    void depositAmount(double amount)
    {
        if (!(permissionFlags & 2))
        {
            cout << "Deposit not allowed.\n";
            return;
        }

        balanceAmount += amount;
        recordTransaction(amount, 1);
    }

    void withdrawAmount(double amount)
    {
        if (!(permissionFlags & 1))
        {
            cout << "Withdrawal not allowed.\n";
            return;
        }

        balanceAmount -= amount;
        recordTransaction(-amount, 2);
    }
};

BankAccount* findAccount(vector<BankAccount*> &accounts, int searchID)
{
    for (int i = 0; i < accounts.size(); i++)
    {
        if (accounts[i]->getID() == searchID)
        {
            return accounts[i];
        }
    }

    return NULL;
}

void saveAccounts(vector<BankAccount*> &accounts)
{
    ofstream file("bankdat.txt");

    for (int i = 0; i < accounts.size(); i++)
    {
        accounts[i]->saveToFile(file);
    }

    file.close();
}

void monthlyReport(vector<BankAccount*> &accounts)
{
    double monthlyTotal[12] = {0};

    for (int i = 0; i < accounts.size(); i++)
    {
        double balance = accounts[i]->getBalance();
        monthlyTotal[0] += balance;
    }

    cout << "\nMonthly Summary\n";

    for (int i = 0; i < 12; i++)
    {
        cout << "Month " << i + 1 << " : " << monthlyTotal[i] << endl;
    }
}

void createAccount(vector<BankAccount*> &accounts)
{
    int typeChoice;
    int id;
    string name;
    double balance;
    unsigned int permissions;

    cout << "1 Savings  2 Current: ";
    cin >> typeChoice;

    cout << "Enter ID Name Balance Permissions: ";
    cin >> id >> name >> balance >> permissions;

    BankAccount* newAccount;

    if (typeChoice == 1)
    {
        newAccount = new SavingsAccount(id, name, balance, permissions);
    }
    else
    {
        newAccount = new CurrentAccount(id, name, balance, permissions);
    }

    accounts.push_back(newAccount);
}

void depositMoney(vector<BankAccount*> &accounts)
{
    int id;
    double amount;

    cout << "Enter ID and amount: ";
    cin >> id >> amount;

    BankAccount* acc = findAccount(accounts, id);

    if (acc)
    {
        acc->depositAmount(amount);
    }
}

void withdrawMoney(vector<BankAccount*> &accounts)
{
    int id;
    double amount;

    cout << "Enter ID and amount: ";
    cin >> id >> amount;

    BankAccount* acc = findAccount(accounts, id);

    if (acc)
    {
        acc->withdrawAmount(amount);
    }
}

void showAccounts(vector<BankAccount*> &accounts)
{
    for (int i = 0; i < accounts.size(); i++)
    {
        accounts[i]->displayAccount();
    }
}

int main()
{
    vector<BankAccount*> accountList;
    int choice;

    while (true)
    {
        cout << "\n1 Create Account\n";
        cout << "2 Deposit\n";
        cout << "3 Withdraw\n";
        cout << "4 Show Accounts\n";
        cout << "5 Save File\n";
        cout << "6 Monthly Summary\n";
        cout << "7 Exit\n";
        cout << "Choice: ";

        cin >> choice;

        if (choice == 1)
        {
            createAccount(accountList);
        }
        else if (choice == 2)
        {
            depositMoney(accountList);
        }
        else if (choice == 3)
        {
            withdrawMoney(accountList);
        }
        else if (choice == 4)
        {
            showAccounts(accountList);
        }
        else if (choice == 5)
        {
            saveAccounts(accountList);
        }
        else if (choice == 6)
        {
            monthlyReport(accountList);
        }
        else if (choice == 7)
        {
            break;
        }
    }

    for (int i = 0; i < accountList.size(); i++)
    {
        delete accountList[i];
    }

    accountList.clear();

    return 0;
}