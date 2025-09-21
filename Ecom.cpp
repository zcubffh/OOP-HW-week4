#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Discountable {
public:
    virtual double applyDiscount(double rate) = 0; 
    virtual ~Discountable() {}
};

class Product : public Discountable {
protected:
    int productID;
    string name;
    double price;
    int stock;

public:
    Product(int id, string n, double p, int s)
        : productID(id), name(n), price(p), stock(s) {}

    virtual ~Product() {}

    virtual void displayInfo() {
        cout << "Product ID: " << productID
             << ", Name: " << name
             << ", Price: $" << price
             << ", Stock: " << stock << endl;
    }

    virtual void updateStock(int quantity) {
        stock += quantity;
    }

    int getID() const { return productID; }
    double getPrice() const { return price; }
    int getStock() const { return stock; }

    double applyDiscount(double rate) override {
        price = price - (price * rate);
        return price;
    }

    bool operator==(const Product& other) const {
        return this->productID == other.productID;
    }
};

class Electronics : public Product {
private:
    int warrantyPeriod; 
    int power;          

public:
    Electronics(int id, string n, double p, int s, int w, int pw)
        : Product(id, n, p, s), warrantyPeriod(w), power(pw) {}

    void displayInfo() override {
        cout << "[Electronics] ";
        Product::displayInfo();
        cout << "Warranty: " << warrantyPeriod << " months"
             << ", Power: " << power << "W" << endl;
    }

    void updateStock(int quantity) override {
        stock += quantity;
        cout << "Updated stock for Electronics with special handling." << endl;
    }
};

template <typename T>
class InventoryList {
private:
    vector<T> list;

public:
    void add(T item) {
        list.push_back(item);
    }

    void remove(int index) {
        if (index >= 0 && index < (int)list.size()) {
            list.erase(list.begin() + index);
        }
    }

    int size() const { return list.size(); }

    T get(int index) const {
        if (index >= 0 && index < (int)list.size())
            return list[index];
        throw out_of_range("Index out of range");
    }

    void displayAll() const {
        for (auto& item : list) {
            item->displayInfo();
        }
    }
};

class ShoppingCart : public Discountable {
private:
    InventoryList<Product*> items;
    double totalPrice = 0.0;

public:
    ShoppingCart& operator+=(Product* p) {
        if (p->getStock() > 0) {
            items.add(p);
            totalPrice += p->getPrice();
            cout << "Added product ID " << p->getID() << " to cart." << endl;
        } else {
            cout << "Cannot add product ID " << p->getID() << ": Out of stock!" << endl;
        }
        return *this;
    }

    double applyDiscount(double rate) override {
        totalPrice = totalPrice - (totalPrice * rate);
        return totalPrice;
    }

    void displayCart() {
        cout << "\n--- Shopping Cart ---" << endl;
        items.displayAll();
        cout << "Total Price: $" << totalPrice << endl;
    }
};

class Order {
private:
    int orderID;
    ShoppingCart cart;
    string status;

public:
    Order(int id, ShoppingCart c) : orderID(id), cart(c), status("Pending") {}

    void placeOrder() {
        status = "Confirmed";
        cout << "Order " << orderID << " placed successfully!" << endl;
    }

    void displayOrderDetails() {
        cout << "\n=== Order Details ===" << endl;
        cout << "Order ID: " << orderID << ", Status: " << status << endl;
        cart.displayCart();
    }
};

int main() {
    Product* p1 = new Product(101, "Book", 15.5, 10);
    Electronics* e1 = new Electronics(201, "Laptop", 1200.0, 5, 24, 65);

    p1->displayInfo();
    e1->displayInfo();

    cout << "\nCheck if p1 == e1? " << ((*p1 == *e1) ? "Yes" : "No") << endl;

    ShoppingCart cart;
    cart += p1;   
    cart += e1;   

    cart.displayCart();

    cout << "\nApplying 10% discount..." << endl;
    cart.applyDiscount(0.1);
    cart.displayCart();

    Order order1(1, cart);
    order1.placeOrder();
    order1.displayOrderDetails();

    delete p1;
    delete e1;
    return 0;
}
