#include <iostream>
#include <fstream>
#include <ctime>
using namespace std;

const int MAX = 100;
const int MAX_CART = 50;
const int MAX_TRANSACTIONS = 1000;

string nameArr[MAX];
int qtyArr[MAX];
float priceArr[MAX];
float discountArr[MAX];
int countItems = 0;

string cartName[MAX_CART];
int cartQty[MAX_CART];
float cartPrice[MAX_CART];
float cartDiscount[MAX_CART];
int cartCount = 0;

string adminUser;
string adminPass;

struct Transaction {
    string dateTime;
    string productName;
    int quantity;
    float price;
    float discount;
    float finalPrice;
};

Transaction transactions[MAX_TRANSACTIONS];
int transactionCount = 0;

void loadData();
void saveData();
void loadAdmin();
void loadTransactions();
void saveTransactions();
void menu();
int findItem(string);
bool adminLogin();

void showAllItems();
void searchItem();
void checkAvailability();
void buyItem();
void viewCart();
void checkout();
void printReceipt();

void showDiscountItems();
void sortByPrice();
void sortByName();
void showLowStock();
void totalInventoryWorth();

void addProduct();
void deleteProduct();
void updateProduct();

void recordTransaction(string productName, int quantity, float price, float discount, float finalPrice);
void viewTransactionHistory();
void generateSalesReport();
string getCurrentDateTime();

int main() {
    loadData();
    loadAdmin();
    loadTransactions();
    int choice;
    do {
        menu();
        cin >> choice;
        switch (choice) {
        case 1: showAllItems(); break;
        case 2: searchItem(); break;
        case 3: checkAvailability(); break;
        case 4: buyItem(); break;
        case 5: viewCart(); break;
        case 6: checkout(); break;
        case 7: showDiscountItems(); break;
        case 8: sortByPrice(); break;
        case 9: sortByName(); break;
        case 10: showLowStock(); break;
        case 11: totalInventoryWorth(); break;
        case 12: addProduct(); break;
        case 13: deleteProduct(); break;
        case 14: updateProduct(); break;
        case 15: viewTransactionHistory(); break;
        case 16: generateSalesReport(); break;
        case 0: 
            saveTransactions();
            cout << "Thank you for shopping!\n"; 
            break;
        default: cout << "Invalid choice\n";
        }
    } while (choice != 0);
    return 0;
}

void loadData() {
    ifstream file("inventory.txt");
    while (countItems < MAX &&
           file >> nameArr[countItems]
                >> qtyArr[countItems]
                >> priceArr[countItems]
                >> discountArr[countItems]) {
        countItems++;
    }
}

void saveData() {
    ofstream file("inventory.txt");
    for (int i = 0; i < countItems; i++)
        file << nameArr[i] << " "
             << qtyArr[i] << " "
             << priceArr[i] << " "
             << discountArr[i] << endl;
}

void loadAdmin() {
    ifstream file("admin.txt");
    if (!file.is_open()) return;
    getline(file, adminUser);
    getline(file, adminPass);
    file.close();
}

void loadTransactions() {
    ifstream file("transactions.txt");
    if (!file.is_open()) return;
    
    transactionCount = 0;
    while (transactionCount < MAX_TRANSACTIONS) {
        if (!getline(file, transactions[transactionCount].dateTime)) break;
        if (!getline(file, transactions[transactionCount].productName)) break;
        
        string temp;
        if (!getline(file, temp)) break;
        transactions[transactionCount].quantity = stoi(temp);
        
        if (!getline(file, temp)) break;
        transactions[transactionCount].price = stof(temp);
        
        if (!getline(file, temp)) break;
        transactions[transactionCount].discount = stof(temp);
        
        if (!getline(file, temp)) break;
        transactions[transactionCount].finalPrice = stof(temp);
        
        transactionCount++;
    }
    file.close();
}

void saveTransactions() {
    ofstream file("transactions.txt");
    for (int i = 0; i < transactionCount; i++) {
        file << transactions[i].dateTime << endl;
        file << transactions[i].productName << endl;
        file << transactions[i].quantity << endl;
        file << transactions[i].price << endl;
        file << transactions[i].discount << endl;
        file << transactions[i].finalPrice << endl;
    }
    file.close();
}

string getCurrentDateTime() {
    time_t now = time(0);
    char* dt = ctime(&now);
    string dateTimeStr(dt);
    if (!dateTimeStr.empty() && dateTimeStr[dateTimeStr.length()-1] == '\n') {
        dateTimeStr.erase(dateTimeStr.length()-1);
    }
    return dateTimeStr;
}

int findItem(string name) {
    for (int i = 0; i < countItems; i++)
        if (nameArr[i] == name)
            return i;
    return -1;
}

bool adminLogin() {
    string u, p;
    cout << "Username: ";
    cin >> u;
    cout << "Password: ";
    cin >> p;
    if (u == adminUser && p == adminPass)
        return true;
    cout << "Wrong Admin Credentials\n";
    return false;
}

void menu() {
    cout << "\n============================================\n";
    cout << " INVENTORY MANAGEMENT SYSTEM\n";
    cout << "============================================\n";
    cout << "1.View Products\n2.Search\n3.Check Stock\n4.Add to Cart\n5.View Cart\n6.Checkout\n";
    cout << "7.Discounted Items\n8.Sort by Price\n9.Sort by Name\n10.Low Stock\n11.Inventory Worth\n";
    cout << "12.Add Product\n13.Delete Product\n14.Update Product\n15.Transaction History\n16.Sales Report\n";
    cout << "0.Exit\nChoice: ";
}

void showAllItems() {
    cout << "\n--------------------------------------------\n";
    for (int i = 0; i < countItems; i++)
        cout << nameArr[i] << " Qty:" << qtyArr[i]
             << " Price:" << priceArr[i]
             << " Discount:" << discountArr[i] << "%\n";
    cout << "--------------------------------------------\n";
}

void searchItem() {
    string name;
    cout << "Product name: ";
    cin >> name;
    int i = findItem(name);
    if (i != -1)
        cout << nameArr[i] << " Qty:" << qtyArr[i]
             << " Price:" << priceArr[i]
             << " Discount:" << discountArr[i] << "%\n";
    else cout << "Not Found\n";
}

void checkAvailability() {
    string name;
    cout << "Product name: ";
    cin >> name;
    int i = findItem(name);
    if (i != -1)
        cout << "Available: " << qtyArr[i] << endl;
    else cout << "Not Found\n";
}

void buyItem() {
    if (cartCount >= MAX_CART) return;

    string name;
    int q;
    cout << "Product: ";
    cin >> name;
    cout << "Qty: ";
    cin >> q;

    int i = findItem(name);
    if (i != -1 && qtyArr[i] >= q) {
        cartName[cartCount] = nameArr[i];
        cartQty[cartCount] = q;
        cartPrice[cartCount] = priceArr[i];
        cartDiscount[cartCount] = discountArr[i];
        cartCount++;
        cout << "Added to cart\n";
    } else cout << "Not available\n";
}

void viewCart() {
    float total = 0;
    cout << "\nItem\tQty\tPrice\tDisc\tFinal\n";
    cout << "--------------------------------------------\n";
    for (int i = 0; i < cartCount; i++) {
        float p = cartQty[i] * cartPrice[i];
        float d = p * cartDiscount[i] / 100;
        cout << cartName[i] << "\t"
             << cartQty[i] << "\t"
             << cartPrice[i] << "\t"
             << cartDiscount[i] << "%\t"
             << p - d << endl;
        total += p - d;
    }
    cout << "--------------------------------------------\n";
    cout << "TOTAL: " << total << endl;
}

void printReceipt() {
    cout << "\n============================================\n";
    cout << "                RECEIPT                     \n";
    cout << "============================================\n";
    viewCart();
    cout << "============================================\n";
}

void checkout() {
    if (cartCount == 0) return;

    printReceipt();

    for (int i = 0; i < cartCount; i++) {
        int idx = findItem(cartName[i]);
        if (idx != -1) {
            qtyArr[idx] -= cartQty[i];
            float p = cartQty[i] * cartPrice[i];
            float d = p * cartDiscount[i] / 100;
            recordTransaction(cartName[i], cartQty[i], cartPrice[i], cartDiscount[i], p - d);
        }
    }

    saveData();
    saveTransactions();
    cartCount = 0;
    cout << "Checkout Complete\n";
}

void showDiscountItems() {
    for (int i = 0; i < countItems; i++)
        if (discountArr[i] > 0)
            cout << nameArr[i] << " " << discountArr[i] << "%\n";
}

void sortByPrice() {
    for (int i = 0; i < countItems; i++)
        for (int j = i + 1; j < countItems; j++)
            if (priceArr[i] > priceArr[j]) {
                swap(priceArr[i], priceArr[j]);
                swap(qtyArr[i], qtyArr[j]);
                swap(discountArr[i], discountArr[j]);
                swap(nameArr[i], nameArr[j]);
            }
    showAllItems();
}

void sortByName() {
    for (int i = 0; i < countItems; i++)
        for (int j = i + 1; j < countItems; j++)
            if (nameArr[i] > nameArr[j]) {
                swap(priceArr[i], priceArr[j]);
                swap(qtyArr[i], qtyArr[j]);
                swap(discountArr[i], discountArr[j]);
                swap(nameArr[i], nameArr[j]);
            }
    showAllItems();
}

void showLowStock() {
    for (int i = 0; i < countItems; i++)
        if (qtyArr[i] < 5)
            cout << nameArr[i] << " LOW\n";
}

void totalInventoryWorth() {
    float t = 0;
    for (int i = 0; i < countItems; i++)
        t += qtyArr[i] * priceArr[i];
    cout << "Total Worth: " << t << endl;
}

void addProduct() {
    if (!adminLogin()) return;

    string name;
    int qty;
    float price, discount;

    cout << "Enter product name: ";
    cin.get();
    getline(cin, name);

    if (findItem(name) != -1) {
        cout << "Product already exists!\n";
        return;
    }

    cout << "Enter quantity: ";
    cin >> qty;
    cout << "Enter price: ";
    cin >> price;
    cout << "Enter discount (%): ";
    cin >> discount;

    nameArr[countItems] = name;
    qtyArr[countItems] = qty;
    priceArr[countItems] = price;
    discountArr[countItems] = discount;
    countItems++;

    saveData();
    cout << "Product added successfully!\n";
}

void deleteProduct() {
    if (!adminLogin()) return;

    string name;
    cout << "Enter product name to delete: ";
    cin.get();
    getline(cin, name);

    int i = findItem(name);
    if (i == -1) {
        cout << "Product not found!\n";
        return;
    }

    for (; i < countItems - 1; i++) {
        nameArr[i] = nameArr[i + 1];
        qtyArr[i] = qtyArr[i + 1];
        priceArr[i] = priceArr[i + 1];
        discountArr[i] = discountArr[i + 1];
    }

    countItems--;
    saveData();
    cout << "Product deleted successfully!\n";
}

void updateProduct() {
    if (!adminLogin()) return;

    string name;
    cout << "Enter product name to update: ";
    cin.get();
    getline(cin, name);

    int i = findItem(name);
    if (i == -1) {
        cout << "Product not found!\n";
        return;
    }

    cout << "Enter new quantity: ";
    while (!(cin >> qtyArr[i])) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid! Enter a number: ";
    }

    cout << "Enter new price: ";
    while (!(cin >> priceArr[i])) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid! Enter a number: ";
    }

    cout << "Enter new discount (%): ";
    while (!(cin >> discountArr[i])) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Enter a number: ";
    }

    saveData();
    cout << "Product updated successfully!\n";
}

void recordTransaction(string productName, int quantity, float price, float discount, float finalPrice) {
    if (transactionCount >= MAX_TRANSACTIONS) return;
    
    transactions[transactionCount].dateTime = getCurrentDateTime();
    transactions[transactionCount].productName = productName;
    transactions[transactionCount].quantity = quantity;
    transactions[transactionCount].price = price;
    transactions[transactionCount].discount = discount;
    transactions[transactionCount].finalPrice = finalPrice;
    
    transactionCount++;
}

void viewTransactionHistory() {
    if (transactionCount == 0) {
        cout << "No transactions recorded.\n";
        return;
    }
    
    cout << "\n============================================\n";
    cout << "        TRANSACTION HISTORY\n";
    cout << "============================================\n";
    
    float total = 0;
    for (int i = 0; i < transactionCount; i++) {
        cout << "Date: " << transactions[i].dateTime << endl;
        cout << "Product: " << transactions[i].productName << endl;
        cout << "Quantity: " << transactions[i].quantity << endl;
        cout << "Price: " << transactions[i].price << endl;
        cout << "Discount: " << transactions[i].discount << "%" << endl;
        cout << "Final Price: " << transactions[i].finalPrice << endl;
        cout << "--------------------------------------------\n";
        total += transactions[i].finalPrice;
    }
    
    cout << "Total Sales: " << total << endl;
    cout << "Total Transactions: " << transactionCount << endl;
    cout << "============================================\n";
}

void generateSalesReport() {
    if (transactionCount == 0) {
        cout << "No transactions to generate report.\n";
        return;
    }
    
    struct ProductSales {
        string name;
        int quantity;
        float revenue;
    };
    
    ProductSales sales[MAX];
    int salesCount = 0;
    
    for (int i = 0; i < transactionCount; i++) {
        bool found = false;
        for (int j = 0; j < salesCount; j++) {
            if (sales[j].name == transactions[i].productName) {
                sales[j].quantity += transactions[i].quantity;
                sales[j].revenue += transactions[i].finalPrice;
                found = true;
                break;
            }
        }
        
        if (!found) {
            sales[salesCount].name = transactions[i].productName;
            sales[salesCount].quantity = transactions[i].quantity;
            sales[salesCount].revenue = transactions[i].finalPrice;
            salesCount++;
        }
    }
    
    cout << "\n============================================\n";
    cout << "           SALES REPORT\n";
    cout << "============================================\n";
    
    float totalRevenue = 0;
    int totalQuantity = 0;
    
    for (int i = 0; i < salesCount; i++) {
        cout << "Product: " << sales[i].name << endl;
        cout << "Quantity Sold: " << sales[i].quantity << endl;
        cout << "Revenue: " << sales[i].revenue << endl;
        cout << "--------------------------------------------\n";
        totalRevenue += sales[i].revenue;
        totalQuantity += sales[i].quantity;
    }
    
    cout << "Total Products Sold: " << totalQuantity << endl;
    cout << "Total Revenue: " << totalRevenue << endl;
    cout << "============================================\n";
}