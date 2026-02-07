#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <algorithm> // For std::remove_if
#include <fstream>   // For file handling
#include <sstream>   // For string stream operations
#include <ctime>     // For current date
#include <limits>    // For numeric_limits
#include <iomanip>   // For std::setprecision, std::fixed
#include <stdexcept> // For std::invalid_argument and std::out_of_range
#include <regex>     // For regular expressions for input validation

using namespace std;

// ---------------------- Base Product Class ----------------------
class Product {
protected:
    string name;
    double price;
    string subCategory;

public:
    Product() {}
    Product(string n, double p, string subCat) : name(n), price(p), subCategory(subCat) {}

    virtual void display() const {
        cout << left << setw(25) << name
             << setw(15) << fixed << setprecision(2) << price
             << setw(25) << subCategory << "\n";
    }

    string getName() const { return name; }
    string getSubCategory() const { return subCategory; }
    double getPrice() const { return price; }

    void update(string n, double p, string subCat) {
        name = n;
        price = p;
        subCategory = subCat;
    }

    // Serialize for file
    string serialize() const {
        return name + "|" + to_string(price) + "|" + subCategory;
    }

    // Deserialize for file with error handling for stod
    static Product deserialize(const string& line) {
        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);

        if (pos1 == string::npos || pos2 == string::npos || pos1 >= pos2) {
            cerr << "Warning: Malformed line in product file (missing delimiters or invalid structure): '" << line << "'." << endl;
            return Product("CORRUPT_PRODUCT_NAME", 0.0, "CORRUPT_SUBCATEGORY");
        }

        string n = line.substr(0, pos1);
        string price_str = line.substr(pos1 + 1, pos2 - pos1 - 1);
        string sub = line.substr(pos2 + 1);
        double p = 0.0;

        try {
            p = stod(price_str);
        } catch (const std::invalid_argument& e) {
            cerr << "Warning: Invalid price format for product '" << n << "'; using 0.0." << endl;
            p = 0.0;
        } catch (const std::out_of_range& e) {
            cerr << "Warning: Price out of range for product '" << n << "'; using 0.0." << endl;
            p = 0.0;
        }

        return Product(n, p, sub);
    }
};

// Derived product classes
class Mobile : public Product {
public:
    Mobile() {}
    Mobile(string n, double p, string subCat) : Product(n, p, subCat) {}
};

class Tablet : public Product {
public:
    Tablet() {}
    Tablet(string n, double p, string subCat) : Product(n, p, subCat) {}
};

class Clothes : public Product {
public:
    Clothes() {}
    Clothes(string n, double p, string subCat) : Product(n, p, subCat) {}
};

class Groceries : public Product {
public:
    Groceries() {}
    Groceries(string n, double p, string subCat) : Product(n, p, subCat) {}
};

class Watch : public Product {
public:
    Watch() {}
    Watch(string n, double p, string subCat) : Product(n, p, subCat) {}
};

class Fashion : public Product {
public:
    Fashion() {}
    Fashion(string n, double p, string subCat) : Product(n, p, subCat) {}
};

class Shoes : public Product {
public:
    Shoes() {}
    Shoes(string n, double p, string subCat) : Product(n, p, subCat) {}
};

// ---------------------- CartItem Class ----------------------
class CartItem {
public:
    string name;
    double price;
    string subCategory;

    CartItem(string n, double p, string sub) : name(n), price(p), subCategory(sub) {}

    void display() const {
        cout << left << setw(25) << name
             << setw(15) << fixed << setprecision(2) << price
             << setw(25) << subCategory << "\n";
    }

    string serialize() const {
        return name + "|" + to_string(price) + "|" + subCategory;
    }

    static CartItem deserialize(const string& line) {
        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);

        if (pos1 == string::npos || pos2 == string::npos || pos1 >= pos2) {
            cerr << "Warning: Malformed line in cart file: '" << line << "'. Skipping.\n";
            return CartItem("CORRUPT_ITEM_NAME", 0.0, "CORRUPT_SUBCATEGORY");
        }

        string n = line.substr(0, pos1);
        string price_str = line.substr(pos1 + 1, pos2 - pos1 - 1);
        string sub = line.substr(pos2 + 1);
        double p = 0.0;

        try {
            p = stod(price_str);
        } catch (...) {
            cerr << "Warning: Invalid price in cart item '" << n << "', using 0.0." << endl;
            p = 0.0;
        }

        return CartItem(n, p, sub);
    }
};

// ---------------------- Cart Class ----------------------
class Cart {
private:
    vector<CartItem> items;

public:
    void addItem(const CartItem& item) {
        items.push_back(item);
        cout << "Added to cart successfully.\n";
    }

    void viewCart() const {
        if (items.empty()) {
            cout << "\n--- Your Cart ---\nCart is empty.\n-----------------\n";
            return;
        }
        cout << "\n--- Your Cart ---\n";
        cout << left << setw(25) << "Item Name" << setw(15) << "Price (Rs)" << setw(25) << "Subcategory" << "\n";
        cout << string(65, '-') << "\n";
        for (const auto& item : items) item.display();
        cout << string(65, '-') << "\n";
        cout << left << setw(40) << "Total Amount:" << fixed << setprecision(2) << getTotal() << "\n";
        cout << "-----------------\n";
    }

    double getTotal() const {
        double total = 0;
        for (const auto& item : items) {
            total += item.price;
        }
        return total;
    }

    void clearCart() { items.clear(); }

    void saveToFile(const string& filename) {
        ofstream fout(filename);
        if (!fout.is_open()) {
            cerr << "Cannot open " << filename << " to save cart.\n";
            return;
        }
        for (const auto& item : items) fout << item.serialize() << "\n";
        fout.close();
    }

    void loadFromFile(const string& filename) {
        items.clear();
        ifstream fin(filename);
        if (!fin.is_open()) return;
        string line;
        while (getline(fin, line)) {
            if (!line.empty()) items.push_back(CartItem::deserialize(line));
        }
        fin.close();
    }

    const vector<CartItem>& getItems() const { return items; }
};

// ---------------------- User Base Class ----------------------
class User {
protected:
    string username;
    string password;

public:
    User(string uname, string pass) : username(uname), password(pass) {}
    virtual ~User () = default;

    string getUsername() const { return username; }
    bool checkPassword(string pass) const { return password == pass; }

    virtual void displayMenu() = 0;
    virtual string serialize() const { return username + "|" + password; }
};

// ---------------------- RegisteredCustomer ----------------------
class RegisteredCustomer : public User {
private:
    string phoneNumber;
    string cnic;
    string email;

public:
    RegisteredCustomer(string uname, string pass, string phone, string cnic_, string email_)
        : User(uname, pass), phoneNumber(phone), cnic(cnic_), email(email_) {}

    void displayMenu() override {
        cout << "Registered Customer Menu handled separately.\n";
    }

    string getPhoneNumber() const { return phoneNumber; }
    string getCnic() const { return cnic; }
    string getEmail() const { return email; }

    string serialize() const override {
        return username + "|" + password + "|" + phoneNumber + "|" + cnic + "|" + email;
    }

    static RegisteredCustomer deserialize(const string& line) {
        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);
        size_t pos3 = line.find('|', pos2 + 1);
        size_t pos4 = line.find('|', pos3 + 1);

        if (pos1 == string::npos || pos2 == string::npos || pos3 == string::npos || pos4 == string::npos) {
            cerr << "Malformed registered customer data. Skipping line.\n";
            return RegisteredCustomer("CORRUPT_USER", "CORRUPT_PASS", "", "", "");
        }

        string uname = line.substr(0, pos1);
        string pass = line.substr(pos1 + 1, pos2 - pos1 - 1);
        string phone = line.substr(pos2 + 1, pos3 - pos2 - 1);
        string cnic = line.substr(pos3 + 1, pos4 - pos3 - 1);
        string email = line.substr(pos4 + 1);

        return RegisteredCustomer(uname, pass, phone, cnic, email);
    }
};

// ---------------------- Admin Class ----------------------
class Admin {
private:
    string username = "Admin123";
    string password = "12345";

public:
    vector<Mobile> mobileList;
    vector<Tablet> tabletList;
    vector<Clothes> clothesList;
    vector<Groceries> groceriesList;
    vector<Watch> watchList;
    vector<Fashion> fashionList;
    vector<Shoes> shoesList;
    vector<RegisteredCustomer> registeredCustomers;

    const string mobileFile = "mobiles.txt";
    const string tabletFile = "tablets.txt";
    const string clothesFile = "clothes.txt";
    const string groceriesFile = "groceries.txt";
    const string watchFile = "watches.txt";
    const string fashionFile = "fashions.txt";
    const string shoesFile = "shoes.txt";
    const string customerFile = "customers.txt";

    Admin() {
        loadAll();
        loadCustomers();
    }

    void saveAll() {
        saveCategory(mobileFile, mobileList);
        saveCategory(tabletFile, tabletList);
        saveCategory(clothesFile, clothesList);
        saveCategory(groceriesFile, groceriesList);
        saveCategory(watchFile, watchList);
        saveCategory(fashionFile, fashionList);
        saveCategory(shoesFile, shoesList);
        saveCustomers();
    }

    void loadAll() {
        loadCategory(mobileFile, mobileList);
        loadCategory(tabletFile, tabletList);
        loadCategory(clothesFile, clothesList);
        loadCategory(groceriesFile, groceriesList);
        loadCategory(watchFile, watchList);
        loadCategory(fashionFile, fashionList);
        loadCategory(shoesFile, shoesList);
    }

    template<typename T>
    void saveCategory(const string& filename, const vector<T>& list) {
        ofstream fout(filename);
        if (!fout.is_open()) {
            cerr << "Error: Could not open " << filename << " for saving products.\n";
            return;
        }
        for (const auto& p : list) {
            fout << p.serialize() << "\n";
        }
        fout.close();
    }

    template<typename T>
    void loadCategory(const string& filename, vector<T>& list) {
        list.clear();
        ifstream fin(filename);
        if (!fin.is_open()) return;
        string line;
        while (getline(fin, line)) {
            if (!line.empty()) {
                Product p = Product::deserialize(line);
                if (p.getName() != "CORRUPT_PRODUCT_NAME") {
                    list.push_back(T(p.getName(), p.getPrice(), p.getSubCategory()));
                }
            }
        }
        fin.close();
    }

    void saveCustomers() {
        ofstream fout(customerFile);
        if (!fout.is_open()) {
            cerr << "Error: Could not open " << customerFile << " for saving customers.\n";
            return;
        }
        for (const auto& cust : registeredCustomers) {
            fout << cust.serialize() << "\n";
        }
        fout.close();
    }

    void loadCustomers() {
        registeredCustomers.clear();
        ifstream fin(customerFile);
        if (!fin.is_open()) return;
        string line;
        while (getline(fin, line)) {
            if (!line.empty()) {
                RegisteredCustomer rc = RegisteredCustomer::deserialize(line);
                if (rc.getUsername() != "CORRUPT_USER") {
                    registeredCustomers.push_back(rc);
                }
            }
        }
        fin.close();
    }

    bool login(const string& user, const string& pass) {
        return user == username && pass == password;
    }

    bool customerLogin(const string& user, const string& pass) {
        for (const auto& cust : registeredCustomers) {
            if (cust.getUsername() == user && cust.checkPassword(pass)) {
                return true;
            }
        }
        return false;
    }

    RegisteredCustomer* findCustomerByUsername(const string& username) {
        for (auto& cust : registeredCustomers) {
            if (cust.getUsername() == username) {
                return &cust;
            }
        }
        return nullptr;
    }

    void addProductMenu() {
        cout << "\nAdd Product Menu\n";
        cout << "1. Mobile\n2. Tablet\n3. Clothes\n4. Groceries\n5. Watch\n6. Fashion\n7. Shoes\n8. Cancel\nChoice: ";
        int choice;
        while (!(cin >> choice) || choice < 1 || choice > 8) {
            cout << "Invalid choice. Enter number between 1 and 8: ";
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (choice == 8) {
            cout << "Product addition cancelled.\n";
            return;
        }
        string name, subCat;
        double price;
        cout << "Enter product name: ";
        getline(cin, name);
        cout << "Enter price (non-negative): ";
        while (!(cin >> price) || price < 0) {
            cout << "Invalid price. Enter a non-negative number: ";
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter subcategory: ";
        getline(cin, subCat);
        switch (choice) {
            case 1: mobileList.emplace_back(name, price, subCat); break;
            case 2: tabletList.emplace_back(name, price, subCat); break;
            case 3: clothesList.emplace_back(name, price, subCat); break;
            case 4: groceriesList.emplace_back(name, price, subCat); break;
            case 5: watchList.emplace_back(name, price, subCat); break;
            case 6: fashionList.emplace_back(name, price, subCat); break;
            case 7: shoesList.emplace_back(name, price, subCat); break; 	}
        saveAll();
        cout << "Product added successfully.\n";
    }

    void viewAllProducts() {
        auto printCategory = [](const string& title, const vector<const Product*>& list) {
            cout << "\n" << title << " (" << list.size() << " products):\n";
            if (list.empty()) {
                cout << "No products in this category.\n";
                return;
            }
            cout << left << setw(25) << "Name" << setw(15) << "Price" << setw(25) << "Subcategory" << "\n";
            cout << string(65, '=') << "\n";
            for (const auto& p : list) p->display();
        };

        auto prepareList = [](const auto& concreteList) {
            vector<const Product*> ptrList;
            for (const auto& p : concreteList) ptrList.push_back(&p);
            return ptrList;
        };

        printCategory("Mobiles", prepareList(mobileList));
        printCategory("Tablets", prepareList(tabletList));
        printCategory("Clothes", prepareList(clothesList));
        printCategory("Groceries", prepareList(groceriesList));
        printCategory("Watches", prepareList(watchList));
        printCategory("Fashion", prepareList(fashionList));
        printCategory("Shoes", prepareList(shoesList));
    }

    void deleteProduct() {
        cout << "Enter product name to delete: ";
        string name; getline(cin, name);
        bool found = false;

        auto removeProduct = [&](auto& list) {
            auto it = remove_if(list.begin(), list.end(), [&](const auto& p){ return p.getName() == name; });
            if (it != list.end()) {
                list.erase(it, list.end());
                found = true;
            }
        };

        removeProduct(mobileList);
        removeProduct(tabletList);
        removeProduct(clothesList);
        removeProduct(groceriesList);
        removeProduct(watchList);
        removeProduct(fashionList);
        removeProduct(shoesList);

        if (found) {
            saveAll();
            cout << "Product '" << name << "' deleted.\n";
        } else cout << "Product not found.\n";
    }

    void updateProduct() {
        cout << "Enter product name to update: ";
        string name; getline(cin, name);
        bool found = false;

        auto updateInList = [&](auto& list) {
            for (auto& p : list) {
                if (p.getName() == name) {
                    cout << "Enter new name (or empty to keep '" << p.getName() << "'): ";
                    string newName; getline(cin, newName);
                    if (newName.empty()) newName = p.getName();

                    cout << "Enter new price (or empty to keep " << fixed << setprecision(2) << p.getPrice() << "): ";
                    string priceInp; getline(cin, priceInp);
                    double newPrice = p.getPrice();
                    if (!priceInp.empty()) {
                        try {
                            double val = stod(priceInp);
                            if (val < 0) {
                                cout << "Negative price ignored.\n";
                            } else {
                                newPrice = val;
                            }
                        } catch (...) {
                            cout << "Invalid price format, keeping old price.\n";
                        }
                    }

                    cout << "Enter new subcategory (or empty to keep '" << p.getSubCategory() << "'): ";
                    string newSub; getline(cin, newSub);
                    if (newSub.empty()) newSub = p.getSubCategory();

                    p.update(newName, newPrice, newSub);
                    found = true;
                    return true;
                }
            }
            return false;
        };

        if (!updateInList(mobileList))
            if (!updateInList(tabletList))
                if (!updateInList(clothesList))
                    if (!updateInList(groceriesList))
                        if (!updateInList(watchList))
                            if (!updateInList(fashionList))
                                if (!updateInList(shoesList))
                                    found = false;

        if (found) {
            saveAll();
            cout << "Product updated.\n";
        } else cout << "Product not found.\n";
    }

    void adminMenu() {
        while (true) {
            cout << "\n--- Admin Panel ---\n1. Add Product\n2. View Products\n3. Update Product\n4. Delete Product\n5. Logout\nChoice: ";
            int choice;
            while (!(cin >> choice)) {
                cout << "Enter valid number: ";
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (choice) {
                case 1: addProductMenu(); break;
                case 2: viewAllProducts(); break;
                case 3: updateProduct(); break;
                case 4: deleteProduct(); break;
                case 5: return;
                default: cout << "Invalid choice.\n";
            }
        }
    }
};

// ---------------------- Customer Class ----------------------
class Customer {
private:
    Cart cart;
    Admin& adminRef;
    string currentLoggedInUser ;

public:
    Customer(Admin& admin, const string& loggedInUser ) : adminRef(admin), currentLoggedInUser (loggedInUser ) {
        cart.loadFromFile("cart.txt");
    }

    Customer(Admin& admin) : adminRef(admin) {
        cart.loadFromFile("cart.txt");
        currentLoggedInUser  = "Guest";
    }

    void viewCategory(const vector<const Product*>& products) {
        if (products.empty()) {
            cout << "No products available.\n";
            return;
        }
        cout << left << setw(5) << "No." << setw(25) << "Product Name" << setw(15) << "Price" << setw(25) << "Subcategory" << "\n";
        cout << string(70, '=') << "\n";
        for (size_t i = 0; i < products.size(); ++i) {
            cout << setw(5) << (i + 1);
            products[i]->display();
        }
        cout << string(70, '=') << "\n";
        cout << "Enter product number to add to cart or 0 to return: ";
        int choice;
        while (!(cin >> choice)) {
            cout << "Enter valid number: ";
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice > 0 && choice <= static_cast<int>(products.size())) {
            const Product* selected = products[choice - 1];
            cart.addItem(CartItem(selected->getName(), selected->getPrice(), selected->getSubCategory()));
            cart.saveToFile("cart.txt");
        } else if (choice != 0) cout << "Invalid choice.\n";
    }

    void customerMenu() {
        while (true) {
            cout << "\n--- Customer Menu (Logged in as: " << currentLoggedInUser  << ") ---\n";
            cout << "1. View Mobiles\n2. View Tablets\n3. View Clothes\n4. View Groceries\n5. View Watches\n";
            cout << "6. View Fashion\n7. View Shoes\n8. View Cart\n9. Checkout\n10. Logout\nChoice: ";
            int choice;
            while (!(cin >> choice)) {
                cout << "Enter valid number: ";
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            vector<const Product*> products;

            switch (choice) {
                case 1:
                    for (const auto& p : adminRef.mobileList) products.push_back(&p);
                    viewCategory(products);
                    break;
                case 2:
                    for (const auto& p : adminRef.tabletList) products.push_back(&p);
                    viewCategory(products);
                    break;
                case 3:
                    for (const auto& p : adminRef.clothesList) products.push_back(&p);
                    viewCategory(products);
                    break;
                case 4:
                    for (const auto& p : adminRef.groceriesList) products.push_back(&p);
                    viewCategory(products);
                    break;
                case 5:
                    for (const auto& p : adminRef.watchList) products.push_back(&p);
                    viewCategory(products);
                    break;
                case 6:
                    for (const auto& p : adminRef.fashionList) products.push_back(&p);
                    viewCategory(products);
                    break;
                case 7:
                    for (const auto& p : adminRef.shoesList) products.push_back(&p);
                    viewCategory(products);
                    break;
                case 8:
                    cart.viewCart();
                    break;
                case 9:
                    checkout();
                    break;
                case 10:
                    cout << "Logging out...\n";
                    return;
                default:
                    cout << "Invalid choice.\n";
                    break;
            }
        }
    }

    void checkout() {
        if (cart.getItems().empty()) {
            cout << "Your cart is empty.\n";
            return;
        }
        cout << "Cart contents:\n";
        cart.viewCart();
        cout << "Proceed to checkout? (yes/no): ";
        string ans;
        getline(cin, ans);
        transform(ans.begin(), ans.end(), ans.begin(), ::tolower);
        if (ans == "yes") {
            cout << "Checkout successful. Thank you for your purchase!\n";
            cart.clearCart();
            cart.saveToFile("cart.txt");
        } else {
            cout << "Checkout cancelled.\n";
        }
    }
};

// ---------------------- Main Function ----------------------
int main() {
    Admin admin;

    while (true) {
        cout << "\n=== TELEMART Online Shopping Portal ===\n";
        cout << "1. Admin Login\n";
        cout << "2. Customer Login\n";
        cout << "3. Customer Registration\n";
        cout << "4. Guest Access\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";

        int choice;
        while (!(cin >> choice)) {
            cout << "Please enter a valid number: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            string uname, pass;
            cout << "Admin Username: ";
            getline(cin, uname);
            cout << "Admin Password: ";
            getline(cin, pass);
            if (admin.login(uname, pass)) {
                cout << "Admin login successful.\n";
                admin.adminMenu();
            } else {
                cout << "Invalid admin credentials.\n";
            }
        } else if (choice == 2) {
            string uname, pass;
            cout << "Customer Username: ";
            getline(cin, uname);
            cout << "Customer Password: ";
            getline(cin, pass);
            if (admin.customerLogin(uname, pass)) {
                cout << "Customer login successful. Welcome, " << uname << "!\n";
                Customer cust(admin, uname);
                cust.customerMenu();
            } else {
                cout << "Invalid customer credentials.\n";
            }
        } else if (choice == 3) {
            // Registration process
            string uname, pass, phone, cnic, email;
            cout << "--- Customer Registration ---\n";
            cout << "Enter username: ";
            getline(cin, uname);

            // Check if exists
            bool exists = false;
            for (const auto &c : admin.registeredCustomers) {
                if (c.getUsername() == uname) {
                    exists = true;
                    break;
                }
            }

            if (exists) {
                cout << "Username already exists! Choose different username.\n";
                continue;
            }

            cout << "Enter password: ";
            getline(cin, pass);

            regex phone_re("^03\\d{2}-\\d{7}$");
            cout << "Enter phone (03XX-XXXXXXX): ";
            while (true) {
                getline(cin, phone);
                if (regex_match(phone, phone_re)) break;
                cout << "Invalid phone format, try again: ";
            }

            regex cnic_re("^\\d{13}$");
            cout << "Enter CNIC (13 digits): ";
            while (true) {
                getline(cin, cnic);
                if (regex_match(cnic, cnic_re)) break;
                cout << "Invalid CNIC, try again: ";
            }

            regex email_re(R"(^[^@\s]+@[^@\s]+\.[^@\s]+$)");
            cout << "Enter email: ";
            while (true) {
                getline(cin, email);
                if (regex_match(email, email_re)) break;
                cout << "Invalid email, try again: ";
            }

            admin.registeredCustomers.emplace_back(uname, pass, phone, cnic, email);
            admin.saveCustomers();
            cout << "Registration successful! You can now login.\n";

        } else if (choice == 4) {
            cout << "Continuing as Guest User.\n";
            Customer guestCustomer(admin);  // No logged in username
            guestCustomer.customerMenu();
        } else if (choice == 5) {
            cout << "Thank you for visiting TELEMART Online Shopping Portal. Goodbye!\n";
            break;
        } else {
            cout << "Invalid option, try again.\n";
        }
    }
    return 0;
}
