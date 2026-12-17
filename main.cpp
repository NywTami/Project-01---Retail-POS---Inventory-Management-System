#include <iostream>
#include <string>
using namespace std;

struct Product {
    int id;
    string name;
    int stock;
    int price; 
};
struct Transaction {
    int productId;
    string productName;
    int quantity;
    int productPrice;
    int totalPrice;
};

int calculateTotal(Transaction transactions[], int transactionCount);

bool cekID(Product daftar[], int jumlah, int id) {

    for (int i = 0; i < jumlah; i++) {

        if (daftar[i].id == id) {
            return true;
        }

    }

    return false;
}
void displayProducts(Product list[], int jumlah) {
    cout << "Product List:\n";
    for (int i = 0; i < jumlah; i++) {
        cout << "ID: " << list[i].id << endl;
        cout << "Name: " << list[i].name << endl;
        cout << "Stock: " << list[i].stock << endl;
        cout << "Price: $" << list[i].price << endl;
        cout << "---------------------\n";
    }
}
void tambahProduk(Product list[], int &jumlah, const int MAX_PRODUCTS) {
    if (jumlah >= MAX_PRODUCTS) {
        cout << "Product list is full. Cannot add more products.\n";
        return;
    }
    int idBaru;

    cout << "====== Add New Product ======\n";
    do {
        cout << "Enter product ID: ";
        cin >> idBaru;

        if (cekID(list, jumlah, idBaru)) {
            cout << "Product ID already exists. Please use a different ID.\n";
        }
    } while (cekID(list, jumlah, idBaru));

    list[jumlah].id = idBaru;

    cin.ignore();

    cout << "Enter product name: ";
    getline(cin, list[jumlah].name);
    

    cout << "Enter product stock: ";
    cin >> list[jumlah].stock;

    cout << "Enter product price: ";
    cin >> list[jumlah].price;

    jumlah++;

    cout << "Product added successfully!\n";
}
void searchProduct(Product list[], int jumlah, const int MAX_PRODUCTS) {
    int searchId;
    cout << "Enter product ID to search: ";
    cin >> searchId;

    bool found = false;
    for (int i = 0; i < jumlah; i++) {
        if (list[i].id == searchId) {
            cout << "Product Found:\n";
            cout << "ID: " << list[i].id << endl;
            cout << "Name: " << list[i].name << endl;
            cout << "Stock: " << list[i].stock << endl;
            cout << "Price: $" << list[i].price << endl;

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Product with ID " << searchId << " not found.\n";
    }
}
void addStock(Product list[], int jumlah) {
    int id, additionalStock;
    cout << "Enter product ID to add stock: ";
    cin >> id;

    bool found = false;
    for (int i = 0; i < jumlah; i++) {
        if (list[i].id == id) {
            cout << "Current stock for " << list[i].name << ": " << list[i].stock << endl;
            cout << "Enter additional stock to add: ";
            cin >> additionalStock;

            if (additionalStock < 0) {
                cout << "Invalid stock amount. Cannot add negative stock.\n";
                return;
            }

            list[i].stock += additionalStock;
            cout << "New stock for " << list[i].name << ": " << list[i].stock << endl;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Product with ID " << id << " not found.\n";
    }
}
void reduceStock(Product list[], int jumlah) {
    int id, reduceAmount;
    cout << "Enter product ID to reduce stock: ";
    cin >> id;

    bool found = false;
    for (int i = 0; i < jumlah; i++) {
        if (list[i].id == id) {
            cout << "Current stock for " << list[i].name << ": " << list[i].stock << endl;
            cout << "Enter amount to reduce stock: ";
            cin >> reduceAmount;

            if (reduceAmount < 0) {
                cout << "Invalid stock amount. Cannot reduce negative stock.\n";
                return;
            }

            if (reduceAmount > list[i].stock) {
                cout << "Insufficient stock. Cannot reduce more than available stock.\n";
                return;
            }

            list[i].stock -= reduceAmount;
            cout << "New stock for " << list[i].name << ": " << list[i].stock << endl;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Product with ID " << id << " not found.\n";
    }
}
void increasePrice(Product list[], int jumlah) {
    int id, additionalAmount;
    cout << "Enter product ID to increase price: ";
    cin >> id;

    bool found = false;
    for (int i = 0; i < jumlah; i++) {
        if (list[i].id == id) {
            cout << "Current price for " << list[i].name << ": $" << list[i].price << endl;
            cout << "Enter additional amount to add to price: ";
            cin >> additionalAmount;

            if (additionalAmount <= 0) {
                cout << "Invalid amount. Price increase amount must be greater than zero.\n";
                return;
            }

            list[i].price += additionalAmount;
            cout << "New price for " << list[i].name << ": $" << list[i].price << endl;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Product with ID " << id << " not found.\n";
    }
}
void reducePrice(Product list[], int jumlah) {
    int id, reduceAmount;
    cout << "Enter product ID to reduce price: ";
    cin >> id;

    bool found = false;
    for (int i = 0; i < jumlah; i++) {
        if (list[i].id == id) {
            cout << "Current price for " << list[i].name << ": $" << list[i].price << endl;
            cout << "Enter amount to reduce from price: ";
            cin >> reduceAmount;

            if (reduceAmount <= 0) {
                cout << "Invalid amount. Price reduction amount must be greater than zero.\n";
                return;
            }

            if (reduceAmount > list[i].price) {
                cout << "Invalid reduction. Price cannot be negative.\n";
                return;
            }

            list[i].price -= reduceAmount;
            cout << "New price for " << list[i].name << ": $" << list[i].price << endl;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Product with ID " << id << " not found.\n";
    }
}
void CheckStock(Product list[], int jumlah) {
    cout << "\n===== Status Stock =====\n";
    for (int i = 0; i < jumlah; i++) {
        cout << list[i].name << " | ";
        cout << "stock: " << list[i].stock << endl;

        if (list[i].stock < 5) {
            cout << "Stock is low. Please restock.\n";
        } else {
            cout << "Stock is sufficient.\n";
        }
        cout << endl;
    }
}
void addTransaction(Product list[], int jumlah, Transaction transactions[], int &transactionCount) {
    
    int id, buyQuantity;
    cout << "Enter product ID for the transaction: ";
    cin >> id;

    bool found = false;
    for (int i = 0; i < jumlah; i++) {
        if (list[i].id == id) {
            cout << "Enter quantity to purchase: ";
            cin >> buyQuantity;

            if (buyQuantity <= 0) {
                cout << "Invalid quantity. Must be greater than zero.\n";
                return;
            }

            if (buyQuantity > list[i].stock) {
                cout << "Insufficient stock. Available stock: " << list[i].stock << endl;
                return;
            }

            // Update stock
            list[i].stock -= buyQuantity;

            // Record transaction
            transactions[transactionCount].productId = list[i].id;
            transactions[transactionCount].productName = list[i].name;
            transactions[transactionCount].quantity = buyQuantity;
            transactions[transactionCount].productPrice = list[i].price;
            transactions[transactionCount].totalPrice = buyQuantity * list[i].price;

            transactionCount++;

            cout << "Transaction completed successfully!\n";
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Product with ID " << id << " not found.\n";
    }
}
void displayTransactions(Transaction transactions[], int transactionCount) {
    cout << "\n===== Transaction History =====\n";
    for (int i = 0; i < transactionCount; i++) {
        cout << "Product ID : " << transactions[i].productId << endl;
        cout << "Product Name : " << transactions[i].productName << endl;
        cout << "Quantity : " << transactions[i].quantity << endl;
        cout << "Price per Unit : $" << transactions[i].productPrice << endl;
        cout << "Total Price : $" << transactions[i].totalPrice << endl;
    }
    cout << "Total Sales : $" << calculateTotal(transactions, transactionCount) << endl;
}
int calculateTotal(Transaction transactions[], int transactionCount) {
    int total = 0;
    for (int i = 0; i < transactionCount; i++) {
        total += transactions[i].totalPrice;
    }
    return total;
}

int main(){
    const int MAX_PRODUCTS = 100;
    const int MAX_TRANSACTIONS = 100;
    Transaction transactions[MAX_TRANSACTIONS];
    Product listProduct[MAX_PRODUCTS];

    int jumlah = 0;
    int transactionCount = 0;
    int pilihan;

    do {
        cout << "====== Product Management System ======\n";
        cout << "1. Display Products\n";
        cout << "2. Add New Product\n";
        cout << "3. Search Product by ID\n";
        cout << "4. Check Stock Status\n";
        cout << "5. Add Stock\n";
        cout << "6. Reduce Stock\n";
        cout << "7. Add Transaction\n";
        cout << "8. Display Transaction History\n";
        cout << "9. calculate Total Sales\n";
        cout << "10. Increase Product Price\n";
        cout << "11. Reduce Product Price\n";
        cout << "12. Exit\n";
        cout << "Enter your choice: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                displayProducts(listProduct, jumlah);
                break;
            case 2:
                tambahProduk(listProduct, jumlah, MAX_PRODUCTS);
                break;
            case 3:
                searchProduct(listProduct, jumlah, MAX_PRODUCTS);
                break;
            case 4:
                CheckStock(listProduct, jumlah);
                break;
            case 5:
                addStock(listProduct, jumlah);
                break;
            case 6:
                reduceStock(listProduct, jumlah);
                break;
            case 7:
                addTransaction(listProduct, jumlah, transactions, transactionCount);
                break;
            case 8:
                displayTransactions(transactions, transactionCount);
                break;
            case 9:
                cout << "Total Sales : $" << calculateTotal(transactions, transactionCount) << endl;
                break;
            case 10:
                increasePrice(listProduct, jumlah);
                break;
            case 11:
                reducePrice(listProduct, jumlah);
                break;
            case 12:
                cout << "Exiting the program.\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }

    } while (pilihan != 12);
    return 0;
}