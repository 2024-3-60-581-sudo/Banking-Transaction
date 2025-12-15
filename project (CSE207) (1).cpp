#include <iostream>
using namespace std;

//ACCOUNT CLASS

class Account{
public:
    int accountNumber;
    string accountHolder;
    int balance;

    Account(int num, string name, int balance) {
        accountNumber = num;
        accountHolder = name;
        this->balance = balance;
    }
};


//BST NODE and BST CLASS

class BSTNode{
public:
    Account* account;
    BSTNode* left;
    BSTNode* right;

    BSTNode(Account* acc) {
        account = acc;
        left = NULL;
        right = NULL;
    }
};


class BST{
public:

    BSTNode* root;

    BST(){
        root = NULL;
        }

    BSTNode* insertNode(BSTNode* node, Account* acc){

        if (node == NULL)
            return new BSTNode(acc);

        if (acc->accountNumber < node->account->accountNumber)
            node->left = insertNode(node->left, acc);

        else if (acc->accountNumber > node->account->accountNumber)
            node->right = insertNode(node->right, acc);

        return node;
    }

    void addAccount(Account* acc){

        root = insertNode(root, acc);
        }


    Account* searchAccount(int accNo){

        BSTNode* temp = root;

        while (temp != NULL){
            if (accNo == temp->account->accountNumber)
                return temp->account;

            else if (accNo < temp->account->accountNumber)

                temp = temp->left;

            else
                temp = temp->right;
        }
        return NULL;
    }

    void inorder(BSTNode* node){
        if (node == NULL) return;
        inorder(node->left);
        cout << "Account Number: " << node->account->accountNumber << endl;
        cout << "Holder Name: " << node->account->accountHolder << endl;
        cout << "Balance: " << node->account->balance << endl;
        cout << "\n";
        inorder(node->right);
    }

    void showAllAccounts(){
        if (root == NULL)
            cout << "No accounts found.\n";
        else
            inorder(root);
    }
};


//STACK FOR UNDO

class Transaction{
public:
    int accNo;
    int amount;
    string type;  // deposit or withdraw

    Transaction(int accN, int amountt, string typee) {
        accNo = accN;
        amount = amountt;
        type = typee;
    }
};

class StackNode{
public:
    Transaction* data;
    StackNode* next;

    StackNode(Transaction* t){
        data = t;
        next = NULL;
    }
};

class Stack{
public:
    StackNode* top;

    Stack(){
        top = NULL;
        }

    void push(Transaction* t){
        StackNode* newNode = new StackNode(t);
        newNode->next = top;
        top = newNode;
    }


    Transaction* pop(){
        if (top == NULL)
            return NULL;

        StackNode* temp = top;
        top = top->next;

        return temp->data;
    }

    bool isEmpty()
    { return top == NULL; }

};


// QUEUE FOR FRAUD

class QueueNode{
public:
    Transaction* data;
    QueueNode* next;

    QueueNode(Transaction* t){
        data = t;
        next = NULL;
    }
};

class Queue{
public:
    QueueNode* front;
    QueueNode* rear;

    Queue(){
        front = rear = NULL;
        }

    void enqueue(Transaction* t){

        QueueNode* newNode = new QueueNode(t);

        if (rear == NULL) {

            front = rear = newNode;

        } else {

            rear->next = newNode;
            rear = newNode;
        }
    }


    void showQueue() {
        if (front == NULL) {
            cout << "No fraud alerts.\n";

            return;
        }

        QueueNode* temp = front;

        while (temp != NULL) {

            cout << "Suspicious Transaction -> AccNo: "

                 << temp->data->accNo

                 << ", Amount: " << temp->data->amount << endl;

            temp = temp->next;
        }
    }
};


// BANK SYSTEM (MODULES)

class BankSystem{
public:

    BST accounts;
    Stack undoStack;
    Queue fraudQueue;
    int fraudLimit = 50000;

// Add Account
    void addAccount() {
        int accNo, balance;
        string name;

        cout << "Enter Account Number: ";
        cin >> accNo;

        cout << "Enter Account Holder Name: ";
        cin >> name;

        cout << "Enter Initial Balance: ";
        cin >> balance;

        Account* acc = new Account(accNo, name, balance);
        accounts.addAccount(acc);

        cout << "Account added successfully!\n";
    }

//Deposit
    void deposit() {
        int accNo, amount;
        cout << "Enter Account Number: ";
        cin >> accNo;

        Account* acc = accounts.searchAccount(accNo);
        if (!acc) {
            cout << "Account not found.\n";
            return;
        }

        cout << "Enter Deposit Amount: ";
        cin >> amount;

        acc->balance += amount;
        undoStack.push(new Transaction(accNo, amount, "deposit"));

        if (amount > fraudLimit)
            fraudQueue.enqueue(new Transaction(accNo, amount, "deposit"));

        cout << "Deposit successful!\n";
    }

//withdraw
    void withdraw() {
        int accNo, amount;
        cout << "Enter Account Number: ";
        cin >> accNo;

        Account* acc = accounts.searchAccount(accNo);
        if (!acc) {
            cout << "Account not found.\n";
            return;
        }

        cout << "Enter Withdraw Amount: ";
        cin >> amount;

        if (amount > acc->balance) {
            cout << "Insufficient balance.\n";
            return;
        }

        acc->balance -= amount;
        undoStack.push(new Transaction(accNo, amount, "withdraw"));

        if (amount > fraudLimit)
            fraudQueue.enqueue(new Transaction(accNo, amount, "withdraw"));

        cout << "Withdraw successful!\n";
    }

// Undo
    void undoLast() {
        if (undoStack.isEmpty()) {
            cout << "No transactions to undo.\n";
            return;
        }

        Transaction* lastTransaction = undoStack.pop();

        Account* acc = accounts.searchAccount(lastTransaction->accNo);

        if (!acc) return;

        if (lastTransaction->type == "deposit"){
            acc->balance -= lastTransaction->amount;
            cout << "Undo deposit successful.\n";

        } else if (lastTransaction->type == "withdraw"){
            acc->balance += lastTransaction->amount;
            cout << "Undo withdrawal successful.\n";
        }
    }

//Show Fraud
    void showFraud() {
        cout << "\nFraudulent Transactions\n";
        fraudQueue.showQueue();
    }

//Show Report
    void showReport() {
        cout << "\nAccount Report\n";
        accounts.showAllAccounts();
    }

// Show Account Details
    void showAccountDetails() {
        int accNo;
        cout << "Enter Account Number: ";
        cin >> accNo;

        Account* acc = accounts.searchAccount(accNo);
        if (!acc) {
            cout << "Account not found.\n";
            return;
        }

        cout << "\n---- Account Details ----\n";
        cout << "Account Number: " << acc->accountNumber << endl;
        cout << "Holder Name: " << acc->accountHolder << endl;
        cout << "Total Balance: " << acc->balance << endl;
        cout << "---------------------------\n";
    }
};

// MAIN MENU

int main() {
    BankSystem bank;
    int choice;

    while (true) {
        cout << "\n===== Banking System Menu =====\n";
        cout << "1. Add Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Undo Last Transaction\n";
        cout << "5. Fraud Alerts\n";
        cout << "6. Reporting\n";
        cout << "7. Account Details\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
            bank.addAccount();
        else if (choice == 2)
            bank.deposit();
        else if (choice == 3)
            bank.withdraw();
        else if (choice == 4)
            bank.undoLast();
        else if (choice == 5)
            bank.showFraud();
        else if (choice == 6)
            bank.showReport();
        else if (choice == 7)
            bank.showAccountDetails();
        else if (choice == 8)
            break;
        else
            cout << "Invalid choice.\n";
    }

    return 0;
}
