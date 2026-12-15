#include <iostream>
#include <string>
using namespace std;

struct Product {
    int id;
    string name;
    int stock;
    int price; 
};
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
int main(){
    const int MAX_PRODUCTS = 100;
    Product listProduct[MAX_PRODUCTS];

    int jumlah = 0;
    int pilihan;

    do {
        cout << "====== Product Management System ======\n";
        cout << "1. Display Products\n";
        cout << "2. Add New Product\n";
        cout << "3. Search Product by ID\n";
        cout << "4. Exit\n";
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
                cout << "Exiting the program.\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }

    } while (pilihan != 4);
    return 0;
}