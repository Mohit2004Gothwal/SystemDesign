// OPEN_CLOSE PRINCIPLE
// The Open/Closed Principle states that software entities (classes, modules, functions, etc.)
// should be open for extension but closed for modification. This means that the behavior of a module can be extended without modifying its source code.

#include<bits/stdc++.h>
using namespace std;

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


// Abstract class
class Persistence{
private:
     ShoppingCart* cart;
public:
    virtual void save(ShoppingCart* cart)=0; // pure virtual function
};

class SQLPersistence: public Persistence{
public:
    void save(ShoppingCart* cart){
        cout<< "Saving Shopping Cart to SQL Database..."<<endl;
    }
};

class MongoDBPeristence: public Persistence{
public:
    void save(ShoppingCart* cart){
        cout<< "Saving Shopping Cart to MongoDB Database..."<<endl;
    }
};

class FilePersistence: public Persistence{
public:
    void save(ShoppingCart* cart){
        cout<< "Saving Shopping Cart to File..."<<endl;
    }
};
int main(){
    ShoppingCart* cart = new ShoppingCart();

    cart->addProduct(new Product("Laptop", 1000));
    cart->addProduct(new Product("Mouse", 50));

    ShoppingCartPrinter* printer = new ShoppingCartPrinter(cart);
    printer->printInvoice();
    
    
    Persistence* db = new SQLPersistence();
    Persistence* mongo = new MongoDBPeristence();
    Persistence* file = new FilePersistence();

    db->save(cart);
    mongo->save(cart);
    file->save(cart);


    return 0;
}