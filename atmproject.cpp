#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int MAX_USERS = 100;

struct User {
    string username;
    string password;
    double balance;
};

User users[MAX_USERS];
int userCount = 0;

void loadUsers() {
    ifstream file("users.txt");
    if (!file.is_open())
    {
        cout << "Unable to open file. No data loaded!\n";
        return;
    }
    userCount = 0;
    while (file >> users[userCount].username >> users[userCount].password >> users[userCount].balance)
    {
        userCount++;
        if (userCount >= MAX_USERS)
        {
            cout << "Maximun capacity of users reached!\n";
            break;
        }
    }
    cout << "Loaded users: " << userCount << endl;
    file.close();
}

void saveUsers() {
    ofstream file("users.txt");
    if (!file.is_open())
    {
        cout << "Unable to open file\n";
        return;
    }
    for (int i = 0; i < userCount; i++) {
        file << users[i].username << " " << users[i].password << " " << users[i].balance << " " << endl;
    }
    cout << "Users saved successfully.\n";
    file.close();
}

int findUser(const string& username, const string& password) {
    for (int i = 0; i < userCount; i++) {
        if (users[i].username == username && users[i].password == password) {
            return i; // Return the index of the user
        }
    }
    return -1; // User not found
}

void depositMoney(int userIndex) {
    double amount;
    deposit:
    cout << "Enter amount to deposit: ";
    cin >> amount;
    if (cin.fail() || amount < 0)  //wrong data type entry case
    {
        cin.clear();
        cin.ignore();
        cout << "Invalid amount of deposit!" << endl;
        goto deposit;
    }
 users[userIndex].balance += amount;
        cout << "You have successfully deposited: $" << amount << endl;
}

void withdrawMoney(int userIndex)
{
    double amount;
    withdraw:
    cout << "Enter amount to withdraw: ";
    cin >> amount;
    if (cin.fail() || amount < 0)  //wrong data type entry case
    {
        cin.clear();
        cin.ignore();
        cout << "Invalid amount of withdrawal!" << endl;
        goto withdraw;
    }
    if (amount > users[userIndex].balance)
    {
        cout << "Insufficent balance to withdraw! Please check your balance and try again. Thank You!" << endl;
    }
    else
    {
        users[userIndex].balance -= amount;
        cout << "You have successfully withdrawn: $" << amount << endl;
    }
}

void atm_menu(int userIndex)
{
    cout << "\n\t\t\t========= ATM'S MENU =========\n";
    char choice;
    do {
        cout << "1. Deposit Money\n2. Withdraw Money\n3. Check Balance\n4. Exit.\n";
        cout << "Choose an option: ";
        cin >> choice;
        switch (choice) {
        case '1':
            depositMoney(userIndex);
            break;
        case '2':
            withdrawMoney(userIndex);
            break;
        case '3':
            {
                cout << "Your current balance is: $" << users[userIndex].balance << endl;
                break;
            }
        case '4':
            saveUsers();
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != '4');
}

int main()
{
    loadUsers();
    cout << "\n\t\t\t================ Welcome to ATM ================\n" << endl;
    char logchoice;
    do
    {
        cout << "1. Log In\n2. Sign-up\n3. Exit.\n";
        cout << "Enter your choice: ";
        cin >> logchoice;

        switch (logchoice)
        {
        case '1':
            {
                string username, password;
                cout << "Enter username: ";
                cin >> username;
                cout << "Enter password: ";
                cin >> password;
                int userIndex = findUser(username, password);
                if (userIndex == -1)
                {
                    cout << "Invalid Credentials!\n";
                }
                else
                {
                    cout << "Loading your data....\nPlease wait for a minute. Thank You!\n";
                    atm_menu(userIndex);
                }
                break;
            }
        case '2':
            {
                if (userCount >= MAX_USERS)
                {
                    cout << "User limit reached! Cannot add more users.\n";
                    break;
                }
                string username, password;
                cout << "Enter username: ";
                cin >> username;
                cout << "Enter password: ";
                cin >> password;
                if (findUser(username, password) == -1)   //signing up new user, no previous username must match
                {
                    users[userCount].username = username;
                    users[userCount].password = password;
                    userCount++;
                    saveUsers();
                    atm_menu(userCount);
                }
                else
                {
                    cout << "User already exists! Try Log-in.\nThank You!\n";
                }
                break;
            }
        case '3':
            {
                saveUsers();
                cout << "Thank You for using our services!\nExiting....";
                break;
            }
        default:
            cout << "Invalid choice. Please try again.\n";
        }
    }while (logchoice != '3');

    return 0;
}