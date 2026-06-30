#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <iomanip>

using namespace std;

class Transaction {
public:
    enum Type {
        Deposit,
        Withdrawal,
        Transfer
       

    };

    Transaction(Type t, double a, const std::string& d)
        : type(t), amount(a), description(d) {}

    void display() const {
        string typeStr;
        if (type == Deposit) typeStr = "Deposit";
        else if (type == Withdrawal) typeStr = "Withdrawal";
        else if (type == Transfer) typeStr = "Transfer";
        else typeStr = "Unknown";

        cout << typeStr << ": $" << amount << " (" << description << ")\n";
    }

private:
    Type type;
    double amount;
    string description;
};

class Account {
public:
	Account() {
		
	}
	Account(int id, const string& type)
		: accountId(id), accountType(type), balance(0.0) {}

	int getId() const { return accountId; }
	double getBalance() const { return balance; }
	const string& getType() const { return accountType; }

	void deposit(double amount) {
		if (amount > 0) {
			balance += amount;
			transactions.emplace_back(Transaction::Deposit, amount, "Deposit to account");
		}
	}

	bool withdraw(double amount) {
		if (amount > 0 && amount <= balance) {
			balance -= amount;
			transactions.emplace_back(Transaction::Withdrawal, amount, "Withdrawal from account");
			return true;
		}
		return false;
	}

	bool transferTo(Account& to, double amount) {
		if (amount > 0 && amount <= balance) {
			balance -= amount;
			to.balance += amount;
			transactions.emplace_back(Transaction::Transfer, amount, "Transfer to account " + to_string(to.accountId));
			to.transactions.emplace_back(Transaction::Transfer, amount, "Transfer from account " + to_string(accountId));
			return true;
		}
		return false;
	}

	void showTransactions(int recent = 5) const {
		int count = transactions.size();
		int start = count > recent ? count - recent : 0;
		for (int i = start; i < count; ++i) {
			transactions[i].display();
		}
	}

	void displayInfo() const {
		cout << "Account ID: " << accountId << "\nType: " << accountType
				  << "\nBalance: $" << balance << "\n";
		cout << "Recent Transactions:\n";
		showTransactions();
	}

private:
	int accountId;
	string accountType;
	double balance;
	vector<Transaction> transactions;
};

class Customer {
public:
	Customer(int id, const string& name)
		: customerId(id), customerName(name) {}

	int getId() const { return customerId; }
	const string& getName() const { return customerName; }

	Account* createAccount(const string& type) {
		int newId = accounts.size() + 1001;
		accounts.emplace_back(newId, type);
		return &accounts.back();
	}

	Account* getAccount(int id) {
		for (auto& acc : accounts) {
			if (acc.getId() == id) return &acc;
		}
		return nullptr;
	}

	void displayAccounts() const {
		cout << "Customer: " << customerName << " (ID: " << customerId << ")\n";
		for (const auto& acc : accounts) {
			acc.displayInfo();
			cout << "----------------------\n";
		}
	}

private:
	int customerId;
	string customerName;
	vector<Account> accounts;
};

class BankSystem {
public:
	Customer* createCustomer(const string& name) {
		int newId = customers.size() + 1;
		customers.emplace_back(newId, name);
		return &customers.back();
	}

	Customer* getCustomer(int id) {
		for (auto& cust : customers) {
			if (cust.getId() == id) return &cust;
		}
		return nullptr;
	}

	void displayAllCustomers() const {
		for (const auto& cust : customers) {
			cust.displayAccounts();
		}
	}

private:
	vector<Customer> customers;
};

int main() {
	BankSystem bank;
	Customer* cust = nullptr;
	cout << "Welcome to the Banking System\n";
	string mode;
	cout << "Are you a 'new' customer or 'existing'?: ";
	cin >> mode;
	if (mode == "new") {
		string customerName;
		cout << "Enter your name: ";
		cin >> ws;
		getline(cin, customerName);
		cust = bank.createCustomer(customerName);
		cout << "Customer created with ID: " << cust->getId() << "\n";
	} else {
		int customerId;
		cout << "Enter your customer ID: ";
		cin >> customerId;
		cust = bank.getCustomer(customerId);
		if (!cust) {
			cout << "Customer not found. Exiting.\n";
			return 1;
		}
	}

	double amount;
	std::string accType1 = "Savings";
	Account* acc1 = cust->createAccount(accType1);

	cout << "Enter amount to deposit in " << accType1 << ": ";
	if (cin >> amount) acc1->deposit(amount);

	cout << "Enter amount to withdraw from " << accType1 << ": ";
	if (cin >> amount) {
		if (!acc1->withdraw(amount)) cout << "Insufficient funds or invalid amount.\n";
	}

	cout << "Enter amount to deposit in " << accType1 << ": ";
	if (cin >> amount) acc1->deposit(amount);

	std::string accType2 = "Checking";
	Account* acc2 = cust->createAccount(accType2);

	cout << "Enter amount to deposit in " << accType2 << ": ";
	if (cin >> amount) acc2->deposit(amount);

	cout << "Enter amount to transfer from " << accType1 << " to " << accType2 << ": ";
	if (cin >> amount) {
		if (!acc1->transferTo(*acc2, amount)) cout << "Transfer failed (insufficient funds or invalid amount).\n";
	}

	cust->displayAccounts();

	cout << "\nRecent transactions for Account " << acc1->getId() << ":\n";
	acc1->showTransactions();

	return 0;
}
