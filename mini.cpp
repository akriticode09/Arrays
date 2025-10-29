#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

class Transaction {
public:
    std::string type; // "income" or "expense"
    std::string category;
    double amount;
    std::string date; // e.g., "2023-11-01"
    Transaction* next;

    Transaction(std::string t, std::string cat, double amt, std::string d)
        : type(t), category(cat), amount(amt), date(d), next(nullptr) {}
};

class TransactionList {
private:
    Transaction* head;

public:
    TransactionList() : head(nullptr) {}

    void addTransaction(std::string type, std::string category, double amount, std::string date);
    void displayTransactions();
    void sortTransactionsByAmount();
    void sortTransactionsByDate();
    ~TransactionList(); // Destructor to free memory
};

void TransactionList::addTransaction(std::string type, std::string category, double amount, std::string date) {
    Transaction* newTransaction = new Transaction(type, category, amount, date);
    newTransaction->next = head;
    head = newTransaction;
}

void TransactionList::displayTransactions() {
    Transaction* current = head;
    std::cout << "Date       | Type   | Category     | Amount\n";
    std::cout << "-------------------------------------------\n";
    while (current != nullptr) {
        std::cout << current->date << " | " 
                  << current->type << " | " 
                  << current->category << " | " 
                  << current->amount << "\n";
        current = current->next;
    }
}

void TransactionList::sortTransactionsByAmount() {
    if (!head || !head->next) return;
    std::vector<Transaction*> transactions;
    Transaction* current = head;

    while (current != nullptr) {
        transactions.push_back(current);
        current = current->next;
    }

    std::sort(transactions.begin(), transactions.end(), [](Transaction* a, Transaction* b) {
        return a->amount < b->amount;
    });

    head = transactions[0];
    current = head;
    for (size_t i = 1; i < transactions.size(); ++i) {
        current->next = transactions[i];
        current = current->next;
    }
    current->next = nullptr;
}

void TransactionList::sortTransactionsByDate() {
    if (!head || !head->next) return;
    std::vector<Transaction*> transactions;
    Transaction* current = head;

    while (current != nullptr) {
        transactions.push_back(current);
        current = current->next;
    }

    std::sort(transactions.begin(), transactions.end(), [](Transaction* a, Transaction* b) {
        return a->date < b->date;
    });

    head = transactions[0];
    current = head;
    for (size_t i = 1; i < transactions.size(); ++i) {
        current->next = transactions[i];
        current = current->next;
    }
    current->next = nullptr;
}

// Destructor to free memory
TransactionList::~TransactionList() {
    while (head) {
        Transaction* temp = head;
        head = head->next;
        delete temp;
    }
}

class CategoryNode {
public:
    std::string category;
    TransactionList transactionList;
    CategoryNode* left;
    CategoryNode* right;

    CategoryNode(std::string cat) : category(cat), left(nullptr), right(nullptr) {}
};

class CategoryTree {
private:
    CategoryNode* root;

    void insertCategory(CategoryNode*& node, std::string category);
    void displayCategories(CategoryNode* node);

public:
    CategoryTree() : root(nullptr) {}
    void addCategory(std::string category);
    void displayCategories();
    ~CategoryTree(); // Destructor to free memory
    void deleteTree(CategoryNode* node); // Helper function to delete tree
};

void CategoryTree::insertCategory(CategoryNode*& node, std::string category) {
    if (node == nullptr) {
        node = new CategoryNode(category);
    } else if (category < node->category) {
        insertCategory(node->left, category);
    } else if (category > node->category) {
        insertCategory(node->right, category);
    }
}

void CategoryTree::addCategory(std::string category) {
    insertCategory(root, category);
}

void CategoryTree::displayCategories(CategoryNode* node) {
    if (node != nullptr) {
        displayCategories(node->left);
        std::cout << node->category << "\n";
        displayCategories(node->right);
    }
}

void CategoryTree::displayCategories() {
    displayCategories(root);
}

// Destructor to free memory
CategoryTree::~CategoryTree() {
    deleteTree(root);
}

void CategoryTree::deleteTree(CategoryNode* node) {
    if (node != nullptr) {
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }
}

int main() {
    TransactionList transactions;
    CategoryTree categories;

    while (true) {
        std::cout << "\n--- Personal Finance Management System ---\n";
        std::cout << "1. Add Transaction\n";
        std::cout << "2. Display Transactions\n";
        std::cout << "3. Sort Transactions by Amount\n";
        std::cout << "4. Sort Transactions by Date\n";
        std::cout << "5. Add Category\n";
        std::cout << "6. Display Categories\n";
        std::cout << "7. Exit\n";
        std::cout << "Enter your choice: ";
        
        int choice;
        std::cin >> choice;

        switch (choice) {
            case 1: {
                std::string type, category, date;
                double amount;
                std::cout << "Enter type (income/expense): ";
                std::cin >> type;
                std::cout << "Enter category: ";
                std::cin >> category;
                std::cout << "Enter amount: ";
                std::cin >> amount;
                std::cout << "Enter date (YYYY-MM-DD): ";
                std::cin >> date;
                transactions.addTransaction(type, category, amount, date);
                categories.addCategory(category); // Add category if not exists
                break;
            }
            case 2:
                transactions.displayTransactions();
                break;
            case 3:
                transactions.sortTransactionsByAmount();
                std::cout << "Transactions sorted by amount.\n";
                break;
            case 4:
                transactions.sortTransactionsByDate();
                std::cout << "Transactions sorted by date.\n";
                break;
            case 5: {
                std::string category;
                std::cout << "Enter category to add: ";
                std::cin >> category;
                categories.addCategory(category);
                break;
            }
            case 6:
                std::cout << "Categories:\n";
                categories.displayCategories();
                break;
            case 7:
                return 0;
            default:
                std::cout << "Invalid choice! Please try again.\n";
        }
    }
    return 0;
}