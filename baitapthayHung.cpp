#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Product {
private:
    string id;
    string name;
    double price;
    int quantity;

public:
    Product() : id(""), name(""), price(0.0), quantity(0) {}
    Product(string id, string name, double price, int quantity) 
        : id(id), name(name), price(price), quantity(quantity) {}
    
    string getId() { return id; }
    void setId(string id) { this->id = id; }
    
    string getName() { return name; }
    void setName(string name) { this->name = name; }
    
    double getPrice() { return price; }
    void setPrice(double price) { this->price = price; }
    
    int getQuantity() { return quantity; }
    void setQuantity(int quantity) { this->quantity = quantity; }
    void input() {
        cout << "Nhap ma san pham: ";
        cin.ignore();
        getline(cin, id);
        
        cout << "Nhap ten san pham: ";
        getline(cin, name);
        
        cout << "Nhap gia san pham: ";
        cin >> price;
        
        cout << "Nhap so luong: ";
        cin >> quantity;
    }
    
    void display() {
        cout << "Ma SP: " << id 
             << " | Ten SP: " << name 
             << " | Gia: " << price 
             << " | So luong: " << quantity << endl;
    }
};

class ProductManager {
private:
    vector<Product> products; 

public:
    void addProduct() {
        Product p;
        p.input();
        products.push_back(p);
        cout << "Them san pham thanh cong!" << endl;
    }
    
    void displayAll() {
        if (products.empty()) {
            cout << "Danh sach san pham rong!" << endl;
            return;
        }
        int i;
        cout << "\n=== DANH SACH SAN PHAM ===" << endl;
        for ( i = 0; i < products.size(); i++) {
            cout << i + 1 << ". ";
            products[i].display();
        }
        cout << "===========================" << endl;
    }
    
    int findIndexById(string id) {
    	int i;
        for ( i = 0; i < products.size(); i++) {
            if (products[i].getId() == id) {
                return i;
            }
        }
        return -1; 
    }
    
    void updateProduct() {
        string id;
        cout << "Nhap ma san pham can cap nhat: ";
        cin.ignore();
        getline(cin, id);
        
        int index = findIndexById(id);
        if (index == -1) {
            cout << "Khong tim thay san pham voi ma: " << id << endl;
            return;
        }
        
        cout << "Tim thay san pham: ";
        products[index].display();
        
        cout << "\nNhap thong tin moi:" << endl;
        string newName;
        double newPrice;
        int newQuantity;
        
        cout << "Nhap ten moi: ";
        getline(cin, newName);
        
        cout << "Nhap gia moi: ";
        cin >> newPrice;
        
        cout << "Nhap so luong moi: ";
        cin >> newQuantity;
        
        products[index].setName(newName);
        products[index].setPrice(newPrice);
        products[index].setQuantity(newQuantity);
        
        cout << "Cap nhat san pham thanh cong!" << endl;
    }
    
    void deleteProduct() {
        string id;
        cout << "Nhap ma san pham can xoa: ";
        cin.ignore();
        getline(cin, id);
        
        int index = findIndexById(id);
        if (index == -1) {
            cout << "Khong tim thay san pham voi ma: " << id << endl;
            return;
        }
        
        cout << "San pham can xoa: ";
        products[index].display();
        char confirm;
        cout << "Ban co chac chan muon xoa? (y/n): ";
        cin >> confirm;
        
        if (confirm == 'y' || confirm == 'Y') {
            products.erase(products.begin() + index);
            cout << "Xoa san pham thanh cong!" << endl;
        } else {
            cout << "Huy xoa san pham!" << endl;
        }
    }
};

void displayMenu() {
    cout << "\n=== QUAN LY SAN PHAM ===" << endl;
    cout << "1. Them san pham" << endl;
    cout << "2. Hien thi danh sach" << endl;
    cout << "3. Cap nhat san pham" << endl;
    cout << "4. Xoa san pham" << endl;
    cout << "5. Thoat" << endl;
    cout << "Chon chuc nang (1-5): ";
}

int main() {
    ProductManager manager;
    int choice;
    
    do {
        displayMenu();
        cin >> choice;
        
        switch (choice) {
            case 1:
                manager.addProduct();
                break;
            case 2:
                manager.displayAll();
                break;
            case 3:
                manager.updateProduct();
                break;
            case 4:
                manager.deleteProduct();
                break;
            case 5:
                cout << "Cam on ban da su dung chuong trinh! Tam biet!" << endl;
                break;
            default:
                cout << "Lua chon khong hop le! Vui long chon tu 1-5." << endl;
                break;
        }
    } while (choice != 5);
    
    return 0;
}
