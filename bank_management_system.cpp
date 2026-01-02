#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include <vector>
#include <sstream>
#include <cstdlib>

class BankAccount
{
    double Balance;
    int AccountNumber;
    std::string FullName;
    std::string Email;
    std::string Password;

public:
    BankAccount(int AccountNumber, double Balance, std::string FullName, std::string Email, std::string Password)
    {
        this->Balance = Balance;
        this->AccountNumber = AccountNumber;
        this->FullName = FullName;
        this->Email = Email;
        this->Password = Password;
    }
    void getInfo()
    {
        std::cout << "AC No:" << AccountNumber << std::endl;
        std::cout << "Full Name:" << FullName << std::endl;
        std::cout << "Balance:" << Balance << std::endl;
    }
    int getAccountNumber()
    {
        return this->AccountNumber;
    }
    double getBalance()
    {
        return this->Balance;
    }
    std::string getFullName()
    {
        return this->FullName;
    }
    std::string getEmail()
    {
        return this->Email;
    }
    std::string getPassword()
    {
        return this->Password;
    }
    
    void Withdraw_Amount(double Amount_To_Be_Withdrawn)
    {
        this->Balance -= Amount_To_Be_Withdrawn;
    }
    void Deposit_Amount(double Amount_To_Be_Deposited)
    {
        this->Balance += Amount_To_Be_Deposited;
    }
};


void printBorder();
void signUp(std::vector<BankAccount> &);  
BankAccount* Login(std::vector<BankAccount> &);
void initialize_accounts(std::vector<BankAccount> &);
void save_accounts(std::vector<BankAccount> &);
int newAccountNumber(std::vector<BankAccount> &);
bool accountDashboard(BankAccount &loggedinuser,std::vector<BankAccount> &); 
void closingMessage(); 


int main()
{
    std::vector<BankAccount> accounts;
    initialize_accounts(accounts);
    BankAccount* loggeduser;
    int user_choice;
    std::cout << "Welcome to Public Bank...\nYou can do the following operations:" << std::endl;
    while (true)
    {
        std::cout << "1.SignUp \n2.Login \n3. Exit" << std::endl;
        printBorder();
        std::cout << "Which Operation do you want to perform ?\nNOTE: Enter the index of the operation:\n";
        std::cin >> user_choice;
        std::cin.clear(); 
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
        if (user_choice == 3)
            break;
        switch (user_choice)
        {
        case 1:
            signUp(accounts);
            break;
        case 2:
            loggeduser=Login(accounts); 
            if(loggeduser){
                loggeduser->getInfo();
                bool exit = accountDashboard(*loggeduser,accounts);
            }
            else{
                printBorder();
                std::cout<<"Sorry for the inconvenience there was an technical problem. Please restart the program and try again"<<std::endl;
                printBorder();
            }

            break;
        default:
            std::cout << "Please provide valid input" << std::endl;
            break;
        }
        if(exit) break;
    }
    printBorder();
    closingMessage();
    printBorder();
    return 0;
}



bool accountDashboard(BankAccount &loggedinuser,std::vector<BankAccount> &a){
    while (true)
    {
        printBorder();
        int operationNumber;
        loggedinuser.getInfo();
        std::cout<<"You can do the following operations:\n";
        std::cout<<"1. Withdraw Amount \n2.Deposit Amount \n3.Exit"<<std::endl;
        printBorder();
        std::cout << "Which operation do you want to perform?"<<std::endl;
        std::cin>>operationNumber;
        if(operationNumber==3)
        {
            initialize_accounts(a);
            return true;
        }
        switch (operationNumber)
        {
        case 1:
            double WithdrawAmount;
            std::cout << "Enter the amount you want to withdraw from the account"<<std::endl;
            std::cin>>WithdrawAmount;
            if(WithdrawAmount>100)
            {
                if(loggedinuser.getBalance()>=WithdrawAmount){
                    loggedinuser.Withdraw_Amount(WithdrawAmount);
                    save_accounts(a);
                    std::cout<<WithdrawAmount<<" is succesfully withdrawn from you account.(Acc No:"<<loggedinuser.getAccountNumber()<<")"<<std::endl;
                    std::cout<<"Your new balance is :"<<loggedinuser.getBalance()<<std::endl;
                }
                else{
                    std::cout<<"Insufficient Balance"<<std::endl;
                }
            }
            else{
                std::cout<<"The withdraw amount should be greater than 99."<<std::endl;
            }
            break;
        case 2:
            double DepositAmount;
            std::cout << "Enter the amount you want to deposit in the account"<<std::endl;
            std::cin>>DepositAmount;
            if(DepositAmount>100)
            {
                loggedinuser.Deposit_Amount(DepositAmount);
                save_accounts(a);
                std::cout<<DepositAmount<<" is succesfully deposited to your account.(Acc No:"<<loggedinuser.getAccountNumber()<<")"<<std::endl;
                std::cout<<"Your new balance is :"<<loggedinuser.getBalance()<<std::endl;
                }
            else{
                std::cout<<"The amount to be deposited must be greater or equal to 100."<<std::endl;
                }
            break;
        default:
            std::cout<<"Invalid Input";
            break;
        }  

    }
    return false;
}


void signUp(std::vector<BankAccount> &a)
{
    printBorder();
    double Balance;
    int AccountNumber;
    std::string FullName, Email, Password;
    std::cout << "Sing Up Form" << std::endl;
    printBorder();
    std::cout << "Note: For making a bank account the initial deposit amount should be 2000..." << std::endl;
    printBorder();
    std::cout << "Enter Your Full Name: " << std::endl;
    std::getline(std::cin, FullName);
    printBorder();
    std::cout << "Enter Your Email: " << std::endl;
    std::getline(std::cin, Email);
    printBorder();
    std::cout << "Enter Your Password: " << std::endl;
    std::getline(std::cin, Password);
    printBorder();
    AccountNumber = newAccountNumber(a);
    Balance = 2000;
    BankAccount obj(AccountNumber, Balance,FullName,Email,Password);
    a.push_back(obj);
    save_accounts(a);
    std::cout<<"Your account was succesfully registered. Now You can login through login form"<<std::endl;
}

BankAccount* Login(std::vector<BankAccount> &a)
{
    printBorder();
    int counter = 0;
    std::string AccountNumber,Password;
    std::cout << "Login  Form" << std::endl;
    while (counter <3)
    {        
        std::cout << "Enter Your Bank AC No:"<<std::endl;
        std::getline(std::cin,AccountNumber);
        std::cout<<"Enter Password:"<<std::endl;
        std::getline(std::cin,Password);
        for(int i =0 ; i<a.size(); i++){
        std::string comparision_account_number = std::to_string(a[i].getAccountNumber()); 
        if((comparision_account_number== AccountNumber) && a[i].getPassword()== Password){
            return &(a[i]);
        }
        counter++;
        }
    }
    std::cout<<"Too many attempts"<<std::endl;
}

void save_accounts(std::vector<BankAccount> &a){
    std::ofstream datfile("data.txt");
    for(int i=0;i < a.size() ; i++){
        datfile <<((a.at(i)).getAccountNumber())<<"|"<<((a.at(i)).getFullName())<<"|"<<((a.at(i)).getEmail())<<"|"<<((a.at(i)).getPassword())<<"|"<<((a.at(i)).getBalance())<<"|"<<std::endl;
    }
    datfile.close();
}

int newAccountNumber(std::vector<BankAccount> &a){
    int newAccountNumber;
    newAccountNumber = (a.back()).getAccountNumber() + 1;
    return newAccountNumber;
}

void initialize_accounts(std::vector<BankAccount> &a)
{

    std::string line, AccountNumber;
    std::string FullName, Email, Password, tmpbalance;
    double Balance;
    std::ifstream datafile("data.txt");
    while (std::getline(datafile, line))
    {
        std::stringstream linestream(line);
        std::getline(linestream, AccountNumber, '|');
        std::getline(linestream, FullName, '|');
        std::getline(linestream, Email, '|');
        std::getline(linestream, Password, '|');
        std::getline(linestream, tmpbalance, '|');
        Balance = std::stod(tmpbalance);
        BankAccount obj(std::stoi(AccountNumber), Balance, FullName, Email, Password);
        a.push_back(obj);
    }
}

void printBorder()
{
    std::cout << "-------------------------------------------------\n"
              << std::endl;
}

void closingMessage(){
    std::cout << "Thank You For using Public Bank" << std::endl;
}