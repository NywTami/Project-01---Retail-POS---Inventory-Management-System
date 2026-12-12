#include <iostream>
#include <string>
using namespace std;

struct Product {
    int id;
    string name;
    int stock;
    int price; 
};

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
int main(){
    Product listProduct[5] = {
        {1, "Laptop", 10, 1500},
        {2, "Smartphone", 20, 800},
        {3, "Tablet", 15, 600},
        {4, "Headphones", 30, 200},
        {5, "Smartwatch", 25, 300}
    };


    displayProducts(listProduct, 5);

    return 0;
}