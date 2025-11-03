#include <iostream>
#include <string>
using namespace std;

class ListNode {
public:
    string stockName;
    float price;
    ListNode* next;
    ListNode(string name, float p) {
        stockName = name;
        price = p;
        next = nullptr;
    }
};

class StockLinkedList {
private:
    ListNode* head;
    ListNode* tail;
public:
    StockLinkedList() {
        head = tail = nullptr;
    }
    void addUpdate(string name, float price) {
        ListNode* node = new ListNode(name, price);
        if (head == nullptr) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }
    void display() {
        if (!head) {
            cout << "No updates yet.\n";
            return;
        }
        ListNode* temp = head;
        while (temp) {
            cout << temp->stockName << ": ₹" << temp->price << endl;
            temp = temp->next;
        }
    }
    ListNode* getHead() {
        return head;
    }
};

class BSTNode {
public:
    string stockName;
    float price;
    BSTNode* left;
    BSTNode* right;
    BSTNode(string name, float p) {
        stockName = name;
        price = p;
        left = right = nullptr;
    }
};

class StockBST {
public:
    BSTNode* root;
    StockBST() {
        root = nullptr;
    }
    BSTNode* insertRecursive(BSTNode* node, string name, float price) {
        if (node == nullptr)
            return new BSTNode(name, price);
        if (price < node->price)
            node->left = insertRecursive(node->left, name, price);
        else
            node->right = insertRecursive(node->right, name, price);
        return node;
    }
    void insert(string name, float price) {
        root = insertRecursive(root, name, price);
    }
    void inorderDesc(BSTNode* node, string names[], float prices[], int& index) {
        if (!node) return;
        inorderDesc(node->right, names, prices, index);
        names[index] = node->stockName;
        prices[index] = node->price;
        index++;
        inorderDesc(node->left, names, prices, index);
    }
};

class StockAnalyzer {
private:
    int k;
    string names[100];
    float prices[100];
    int count;
    StockLinkedList stockList;
    StockBST stockBST;
public:
    StockAnalyzer(int topK) {
        k = topK;
        count = 0;
    }
    int findStockIndex(string name) {
        for (int i = 0; i < count; i++) {
            if (names[i] == name)
                return i;
        }
        return -1;
    }
    void addStock(string name, float price) {
        int idx = findStockIndex(name);
        if (idx != -1) {
            prices[idx] = price;
        } else {
            names[count] = name;
            prices[count] = price;
            count++;
        }
        stockList.addUpdate(name, price);
        stockBST.insert(name, price);
        cout << "Added/Updated: " << name << " at ₹" << price << endl;
    }
    void showAllUpdates() {
        cout << "\n All Stock Updates:\n";
        stockList.display();
    }
    void showHashmap() {
        cout << "\n Stock Data :\n";
        if (count == 0) {
            cout << "No stocks yet.\n";
            return;
        }
        for (int i = 0; i < count; i++) {
            cout << names[i] << " → ₹" << prices[i] << endl;
        }
    }
    void showTopK() {
        cout << "\n Top " << k << " Stocks by Price:\n";
        string resultNames[100];
        float resultPrices[100];
        int index = 0;
        stockBST.inorderDesc(stockBST.root, resultNames, resultPrices, index);
        if (index == 0) {
            cout << "No data yet.\n";
            return;
        }
        for (int i = 0; i < k && i < index; i++) {
            cout << i + 1 << ". " << resultNames[i] << " → ₹" << resultPrices[i] << endl;
        }
    }
};

int main() {
    cout << "Top-K Stock Stream Analyzer (C++) \n";
    int k;
    cout << "Enter number of top stocks to track: ";
    cin >> k;
    StockAnalyzer analyzer(k);
    int choice;
    do {
        cout << "\n MENU\n ";
        cout << "1. Add/Update Stock\n";
        cout << "2. Show All Stock Updates \n";
        cout << "3. Show Stock Data \n";
        cout << "4. Show Top-K Stocks\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        if (choice == 1) {
            string name;
            float price;
            cout << "Enter Stock Name: ";
            cin >> name;
            cout << "Enter Stock Price: ";
            cin >> price;
            analyzer.addStock(name, price);
        } else if (choice == 2) {
            analyzer.showAllUpdates();
        } else if (choice == 3) {
            analyzer.showHashmap();
        } else if (choice == 4) {
            analyzer.showTopK();
        } else if (choice == 5) {
            cout << "Thank you!\n";
        } else {
            cout << "invalid choice.\n";
        }
    } while (choice != 5);
    return 0;
}