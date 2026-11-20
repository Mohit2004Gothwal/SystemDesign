#include<bits/stdc++.h>
using namespace std;

// Prodcut class representing any item in eCommerce
class Product{
public:
    string name;
    double price;
    Product(string name, double price){
        this->name = name;
        this->price = price;
    }
};

// 1. ShoppingCart: obly repsobsible for Cart related business logic
class ShoppingCart{
private:
    vector<Product*> products;
public:
    void addProduct(Product* p){
        products.push_back(p);
    }
    const vector<Product*>& getProducts(){
        return products;
    }

    // calculate total price in cart
    double calculateTotal(){
        double total = 0;
        for(auto p : products){
            total += p->price;
        }
        return total;
    }
};

// 2. ShoppingCartPrinter: Only responsible for printing invoices
class ShoppingCartPrinter{
    private:
    ShoppingCart* cart;
public:
    ShoppingCartPrinter(ShoppingCart* cart){
        this->cart = cart;
    }

    void printInvoice(){
        cout<<"Shopping Cart Invoice"<<endl;
        for(auto p : cart->getProducts()){
            cout<<"Product Name: "<<p->name<<", Price: "<<p->price<<endl;
        }
        cout<<"Total Price: "<<cart->calculateTotal()<<endl;
    }
};

// 3. ShoppingCartStorage: Only responsible for saving cart to DB
class ShoppingCartStorage{
private:
    ShoppingCart* cart;
public:
    ShoppingCartStorage(ShoppingCart* cart){
        this->cart = cart;
    }   
    void saveToDatabase(){
        cout<< "Saving Shopping Cart to Database..."<<endl;
    }
};
int main(){
    ShoppingCart* cart = new ShoppingCart();

    cart->addProduct(new Product("Laptop", 1000));
    cart->addProduct(new Product("Mouse", 50));

    ShoppingCartPrinter* printer = new ShoppingCartPrinter(cart);
    printer->printInvoice();

    ShoppingCartStorage* storage = new ShoppingCartStorage(cart);
    storage->saveToDatabase();

    return 0;
}