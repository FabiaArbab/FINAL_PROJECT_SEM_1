#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <windows.h>
#include <limits>
#include <algorithm>
#include <ctime>

using namespace std;

// ================= COLOR =================

void setColor(int c) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}


// ================= DATA STRUCTURES =================
struct Product{
    string name;
    string mainCategory;
    string subCategory;
    int quantity;
    float price;
};

struct Employee {
    string name;
    string position;
    float salary;
};

struct User {
    string username;
    string password;
    string role;   // "Admin", "Manager", "Cashier"
};

struct Supplier {
    string name;
    string product;
    int quantity;
    float purchasePrice;
};

// ================= GLOBAL DATA =================
vector<Product> inventory;
vector<Employee> employees;
vector<Supplier> suppliers;

float morningProfit = 0;
float nightProfit = 0;
User currentUser;

const string INVENTORY_FILE = "C:/Users/Administrator/CLionProjects/final-project/inventory_system.txt";
const string EMPLOYEE_FILE  = "C:/Users/Administrator/CLionProjects/final-project/employee.txt";
const string INVOICE_FILE = "C:/Users/Administrator/CLionProjects/final-project/invoice.txt";

// Forward declaration
Product* findProduct(const string& name);

// ================= FILE HANDLING =================
void saveToFile() {
    // Save inventory + profits to INVENTORY_FILE
    ofstream invFile("C:/Users/Administrator/CLionProjects/final-project/inventory_system.txt", ios::trunc);
    if (!invFile) {
        setColor(12);
        cout << "[ERROR] Could not open INVENTORY_FILE for writing.\n";
        setColor(7);
        return;
    }

    invFile << morningProfit << " " << nightProfit << endl;

    for (auto &p : inventory) {
        invFile << p.name << "|"
                << p.mainCategory << "|"
                << p.subCategory << "|"
                << p.quantity << "|"
                << p.price << endl;
    }
    invFile.close();

    // Save inventory + profits to invoice.txt
    ofstream invoiceFile("C:/Users/Administrator/CLionProjects/final-project/invoice.txt");
    if (!invoiceFile) {
        setColor(12);
        cout << "[ERROR] Could not open invoice.txt for writing.\n";
        setColor(7);
        return;
    }

    invoiceFile << morningProfit << " " << nightProfit << endl;
    for (auto &p : inventory) {
        invoiceFile << p.name << "|" << p.mainCategory << "|" << p.subCategory
                    << "|" << p.quantity << "|" << p.price << endl;
    }
    invoiceFile.close();

    // Save employees to employee.txt
    ofstream empFile("C:/Users/Administrator/CLionProjects/final-project/employee.txt");
    if (!empFile) {
        setColor(12);
        cout << "[ERROR] Could not open employee.txt for writing.\n";
        setColor(7);
        return;
    }

    for (auto &e : employees) {
        empFile << e.name << "|" << e.position << "|" << e.salary << endl;
    }
    empFile.close();

    setColor(10);
    cout << "[OK] Data saved successfully!" << endl;
    setColor(7);
}


void loadFromFile() {
    ifstream file("C:/Users/Administrator/CLionProjects/final-project/invoice.txt");
    if (!file) return;

    inventory.clear();
    file >> morningProfit >> nightProfit;
    file.ignore(numeric_limits<streamsize>::max(), '\n');

    string line;
    while (getline(file, line)) {
        Product p;
        vector<string> d;
        size_t pos;
        while ((pos = line.find('|')) != string::npos) {
            d.push_back(line.substr(0, pos));
            line.erase(0, pos + 1);
        }
        d.push_back(line);

        if (d.size() == 5) {
            p.name         = d[0];
            p.mainCategory = d[1];
            p.subCategory  = d[2];
            p.quantity     = stoi(d[3]);
            p.price        = stof(d[4]);
            inventory.push_back(p);
        }
    }
    file.close();

    ifstream empFile("C:/Users/Administrator/CLionProjects/final-project/employee.txt");
    if (!empFile) return;

    employees.clear();
    while (getline(empFile, line)) {
        Employee e;
        vector<string> d;
        size_t pos;
        while ((pos = line.find('|')) != string::npos) {
            d.push_back(line.substr(0, pos));
            line.erase(0, pos + 1);
        }
        d.push_back(line);
        if (d.size() == 3) {
            e.name     = d[0];
            e.position = d[1];
            e.salary   = stof(d[2]);
            employees.push_back(e);
        }
    }
    empFile.close();
}

// ================= INVENTORY FUNCTIONS =================
void saveInventory() {
    ofstream f("C:/Users/Administrator/CLionProjects/final-project/inventory_system.txt");
    for (auto &p : inventory)
        f << p.name << "|" << p.quantity << "|" << p.price << endl;
    f.close();
}

void loadInventory() {
    ifstream f("C:/Users/Administrator/CLionProjects/final-project/inventory_system.txt");
    if (!f) return;
    inventory.clear();

    string line;
    while (getline(f, line)) {
        Product p;
        int pos;
        vector<string> d;
        while ((pos = (int)line.find('|')) != string::npos) {
            d.push_back(line.substr(0, pos));
            line.erase(0, pos + 1);
        }
        d.push_back(line);
        if (d.size() == 3) {
            p.name         = d[0];
            p.quantity     = stoi(d[1]);
            p.price        = stof(d[2]);
            p.mainCategory = "Unknown";
            p.subCategory  = "Unknown";
            inventory.push_back(p);
        }
    }
    f.close();
}

// ================= LOGIN =================
bool login() {
    vector<User> users = {
        {"admin",   "admin123",   "Admin"},
        {"manager", "manager123", "Manager"},
        {"cashier", "cashier123", "Cashier"}
    };

    int choice;
    string password;

    setColor(9);
    cout << "\n=========== LOGIN MENU ===========\n";
    setColor(7);

    setColor(8);
    cout << " 1. Admin\t\t2. Manager\t\t3. Cashier\n";
    // paswword for admin(admin123) for manager(manager123) for cashier(cashier123)
    setColor(7);

    setColor(8);
    cout << "Choice: ";
    setColor(7);
    cin >> choice;

    if (choice < 1 || choice > 3) {
        setColor(12);
        cout << "Invalid choice!\n";
        setColor(7);
        return false;
    }

    User selectedUser = users[choice - 1];

    setColor(9);
    cout << "Enter password for " << selectedUser.role << ": ";
    setColor(7);
    cin >> password;

    if (password == selectedUser.password) {
        currentUser = selectedUser;
        setColor(10);
        cout << "Login successful! Welcome, " << currentUser.role << ".\n";
        setColor(7);
        return true;
    } else {
        setColor(12);
        cout << "Incorrect password!\n";
        setColor(7);
        return false;
    }
}

// ================= PRODUCT MANAGEMENT =================

void addProduct() {
    Product p;

    setColor(11);
    cout << "\n========== ADD PRODUCT ==========\n";
    setColor(7);

    setColor(9);
    cout << "Product Name: ";
    setColor(7);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, p.name);

    // Select main category
    setColor(13);
    cout << "Main Categories:\n";
    setColor(7);

    setColor(14);
    cout << "1. Fresh Food\n2. Packaged Goods\n3. Household Items\n";
    setColor(7);

    setColor(9);
    cout << "Choice: ";
    setColor(7);

    int mainChoice;
    cin >> mainChoice;

    setColor(7);
    switch (mainChoice) {
        case 1:
            p.mainCategory = "Fresh Food";
            setColor(13);
            cout << "1. Fruits\t\t2. Vegetables\t\t3. Dairy\t\t4. Meat\nChoice: ";
            setColor(7);
            break;
        case 2:
            p.mainCategory = "Packaged Goods";
            setColor(13);
            cout << "1. Snacks\t\t2. Beverages\t\t3. Grains\t\t4. Spices\nChoice: ";
            setColor(7);
            break;
        case 3:
            p.mainCategory = "Household Items";
            setColor(13);
            cout << "1. Cleaning\t\t2. Toiletries\nChoice: ";
            setColor(7);
            break;
        default:
            setColor(13);
            cout << "Invalid category. Returning to menu..." << endl;
            setColor(7);
            return;
    }

    int subChoice;
    cin >> subChoice;
    p.subCategory = (mainChoice == 1) ? (subChoice == 1 ? "Fruits"     : subChoice == 2 ? "Vegetables" : subChoice == 3 ? "Dairy" : "Meat") :
                     (mainChoice == 2) ? (subChoice == 1 ? "Snacks"     : subChoice == 2 ? "Beverages" : subChoice == 3 ? "Grains" : "Spices") :
                                         (subChoice == 1 ? "Cleaning"   : "Toiletries");

    setColor(9);
    cout << "Quantity: ";
    setColor(7);
    cin >> p.quantity;

    setColor(9);
    cout << "Price: ";
    setColor(7);
    cin >> p.price;

    inventory.push_back(p);
    saveToFile();

    setColor(10);
    cout << "\nProduct Added Successfully!" << endl;
    setColor(7);
}

void viewProducts() {
    if (inventory.empty()) {
        setColor(12);
        cout << "\nInventory is empty!" << endl;
        setColor(7);
        return;
    }

    setColor(11);
    cout << "\n============== INVENTORY LIST ==============\n\n";
    setColor(7);

    setColor(14);
    cout << left << setw(15) << "Name"
         << setw(18) << "Category"
         << setw(18) << "SubCategory"
         << setw(8)  << "Qty"
         << setw(10) << "Price" << endl;
    setColor(7);

    setColor(9);
    cout << string(70, '-') << endl;
    setColor(7);

    for (auto &p : inventory) {
        setColor(7);
        cout << left << setw(15) << p.name;

        setColor(8);
        cout << setw(18) << p.mainCategory
             << setw(18) << p.subCategory;

        if (p.quantity <= 5) setColor(12); else setColor(7);
        cout << setw(8) << p.quantity
             << setw(10) << fixed << setprecision(2) << p.price;

        if (p.quantity <= 5) {
            setColor(12);
            cout << " LOW";
        }
        cout << endl;
        setColor(7);
    }
}

void searchProduct() {
    string name;
    setColor(9);
    cout << "\nEnter product name: ";
    setColor(7);

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, name);

    for (auto &p : inventory) {
        if (p.name == name) {
            setColor(10);
            cout << " \nProduct Found" << endl;
            setColor(7);

            setColor(9);
            cout << "Name: ";        setColor(7); cout << p.name << endl;
            setColor(9);
            cout << "Category: ";    setColor(7); cout << p.mainCategory << endl;
            setColor(9);
            cout << "SubCategory: "; setColor(7); cout << p.subCategory << endl;
            setColor(9);
            cout << "Quantity: ";    setColor(7); cout << p.quantity << endl;
            setColor(9);
            cout << "Price: ";       setColor(7); cout << p.price << endl;
            return;
        }
    }

    setColor(12);
    cout << "Product not found!" << endl;
    setColor(7);
}


void updateStock() {
    string name;
    setColor(9);
    cout << "\nEnter product name: ";
    setColor(7);

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, name);

    for (auto &p : inventory) {
        if (p.name == name) {
            setColor(9);
            cout << "New Quantity: ";
            setColor(7);
            cin >> p.quantity;
            saveToFile();

            setColor(10);
            cout << "Stock Updated Successfully!" << endl;
            setColor(7);
            return;
        }
    }

    setColor(12);
    cout << "Product not found!" << endl;
    setColor(7);
}


// ================= BILLING =================
void generateInvoice(const string& pname, int qty, float total) {
    ofstream bill("C:/Users/Administrator/CLionProjects/final-project/invoice.txt", ios::app);
    time_t now = time(0);
    bill << "Invoice Date: " << ctime(&now);
    bill << "Product: " << pname << "\nQty: " << qty
         << "\nTotal: Rs " << total << "\n-------------------\n";
    bill.close();
}

void sellProduct() {
    string name;
    int qty;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    setColor(9);
    cout << "Product name: ";
    setColor(7);
    getline(cin, name);

    setColor(9);
    cout << "Quantity: ";
    setColor(7);
    cin >> qty;

    Product* p = findProduct(name);
    if (p && p->quantity >= qty) {
        float total = qty * p->price;
        p->quantity -= qty;
        morningProfit += total;
        generateInvoice(name, qty, total);
        saveInventory();

        setColor(10);
        cout << "Sold successfully! Bill generated.\n";
        setColor(7);
    } else {
        setColor(12);
        cout << "Insufficient stock or product not found!\n";
        setColor(7);
    }
}

Product* findProduct(const string& name) {
    for (auto &p : inventory)
        if (p.name == name)
            return &p;
    return nullptr;
}

// ================= SUPPLIER =================
void addSupplierPurchase() {
    Supplier s;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    setColor(9);
    cout << "Supplier Name: ";
    setColor(7);
    getline(cin, s.name);

    setColor(9);
    cout << "Product Supplied: ";
    setColor(7);
    getline(cin, s.product);

    setColor(9);
    cout << "Quantity: ";
    setColor(7);
    cin >> s.quantity;

    setColor(9);
    cout << "Purchase Price: ";
    setColor(7);
    cin >> s.purchasePrice;

    Product* p = findProduct(s.product);
    if (p)
        p->quantity += s.quantity;
    else
        inventory.push_back({s.product, "Unknown", "Unknown", s.quantity, s.purchasePrice});

    suppliers.push_back(s);
    saveInventory();

    setColor(10);
    cout << "Stock updated via supplier.\n";
    setColor(7);
}

// ================= PROFIT / REPORTS =================

void profitReport() {
    cout << endl;
    setColor(11);
    cout << "========= PROFIT REPORT =========" << endl;
    setColor(7);

    setColor(9);
    cout << "Morning Profit: ";
    setColor(7);
    setColor(10);
    cout << morningProfit << endl;
    setColor(7);

    setColor(9);
    cout << "Night Profit  : ";
    setColor(7);
    setColor(10);
    cout << nightProfit << endl;
    setColor(7);

    setColor(9);
    cout << "Total Profit  : ";
    setColor(7);
    setColor(10);
    cout << morningProfit + nightProfit << endl;
    setColor(7);
}

void resetSystem() {
    inventory.clear();
    morningProfit = nightProfit = 0;
    saveToFile();

    setColor(12);
    cout << "System Reset Successfully!" << endl;
    setColor(7);
}

void endOfYearSale() {
    setColor(11);
    cout << "\n========== END OF YEAR SALE ==========\n";
    setColor(7);

    setColor(9);
    float discountPercentage;
    cout << "Enter discount percentage (0-100): ";
    setColor(7);
    cin >> discountPercentage;

    if (discountPercentage < 0 || discountPercentage > 100) {
        setColor(12);
        cout << "Invalid discount percentage!" << endl;
        setColor(7);
        return;
    }

    for (auto &p : inventory) {
        p.price -= p.price * (discountPercentage / 100);
    }

    saveToFile();

    setColor(10);
    cout << "All product prices have been updated with the applied discount!" << endl;
    setColor(7);
}

void checkReorderThreshold() {
    setColor(11);
    cout << "\n========== REORDER CHECK ==========\n";
    setColor(7);

    setColor(9);
    int reorderThreshold;
    cout << "Enter reorder threshold: ";
    setColor(7);
    cin >> reorderThreshold;

    bool lowStock = false;

    for (const auto &p : inventory) {
        if (p.quantity < reorderThreshold) {
            lowStock = true;
            setColor(12);
            cout << "Low stock for: " << p.name << " | Current Quantity: " << p.quantity << endl;
            setColor(7);
        }
    }

    if (!lowStock) {
        setColor(10);
        cout << "No items below reorder threshold!" << endl;
        setColor(7);
    }
}

void inventorySummaryReport() {
    setColor(11);
    cout << "\n========== INVENTORY SUMMARY ==========\n";
    setColor(7);

    float totalValue = 0;
    int lowStockCount = 0;

    setColor(14);
    cout << left << setw(15) << "Name"
         << setw(15) << "Category"
         << setw(8)  << "Qty"
         << setw(10) << "Price" << endl;
    setColor(7);

    setColor(9);
    cout << string(50, '-') << endl;
    setColor(7);

    for (const auto &p : inventory) {
        totalValue += p.quantity * p.price;
        if (p.quantity <= 5) lowStockCount++;

        setColor(7);
        cout << left << setw(15) << p.name;

        setColor(8);
        cout << setw(15) << p.mainCategory;

        if (p.quantity <= 5) setColor(12); else setColor(7);
        cout << setw(8)  << p.quantity;

        setColor(7);
        cout << setw(10) << fixed << setprecision(2) << p.price << endl;
        setColor(7);
    }

    setColor(9);
    cout << "Total Inventory Value: ";
    setColor(7);
    setColor(10);
    cout << totalValue << endl;
    setColor(7);

    setColor(9);
    cout << "Total Low Stock Items: ";
    setColor(7);
    setColor(10);
    cout << lowStockCount << endl;
    setColor(7);
}

// ================= EMPLOYEE =================
void addEmployee() {
    Employee e;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    setColor(9);
    cout << "Name: ";
    setColor(7);
    getline(cin, e.name);

    setColor(9);
    cout << "Position: ";
    setColor(7);
    getline(cin, e.position);

    setColor(9);
    cout << "Salary: ";
    setColor(7);
    cin >> e.salary;

    employees.push_back(e);
    saveToFile();

    setColor(10);
    cout << "Employee added successfully!" << endl;
    setColor(7);
}

void viewEmployees() {
    if (employees.empty()) {
        setColor(12);
        cout << "No employees found." << endl;
        setColor(7);
        return;
    }

    setColor(11);
    cout << "\n========== EMPLOYEES ==========" << endl;
    setColor(7);

    for (auto &e : employees) {
        setColor(10);
        cout << e.name;
        setColor(7);
        cout << " | " << e.position << " | Rs ";
        setColor(10);
        cout << e.salary << endl;
        setColor(7);
    }
}

void updateEmployee() {
    string name;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    setColor(9);
    cout << "Employee name: ";
    setColor(7);
    getline(cin, name);

    for (auto &e : employees) {
        if (e.name == name) {
            setColor(9);
            cout << "New Position: ";
            setColor(7);
            cin.ignore();
            getline(cin, e.position);

            setColor(9);
            cout << "New Salary: ";
            setColor(7);
            cin >> e.salary;

            saveToFile();

            setColor(10);
            cout << "Employee updated successfully!" << endl;
            setColor(7);
            return;
        }
    }

    setColor(12);
    cout << "Employee not found!" << endl;
    setColor(7);
}

void deleteEmployee() {
    string name;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    setColor(9);
    cout << "Employee name: ";
    setColor(7);
    getline(cin, name);

    size_t oldSize = employees.size();

    employees.erase(remove_if(employees.begin(), employees.end(),
        [&](Employee &e){ return e.name == name; }), employees.end());

    saveToFile();

    if (employees.size() < oldSize) {
        setColor(10);
        cout << "Employee deleted successfully!" << endl;
    } else {
        setColor(12);
        cout << "Employee not found!" << endl;
    }
    setColor(7);
}

// ================= PERMISSIONS =================
bool isActionAllowed(int choice) {
    // Admin: everything
    if (currentUser.role == "Admin") return true;

    // Manager: everything except Reset (7)
    if (currentUser.role == "Manager") {
        if (choice == 7) return false;
        return (choice >= 1 && choice <= 16);
    }

    // Cashier: only 2 (View), 3 (Search), 5 (Sell), 6 (Profit), 16 (Exit)
    if (currentUser.role == "Cashier") {
        return (choice == 2 || choice == 3 || choice == 5 || choice == 6 || choice == 16);
    }

    return false;
}

// ================= DASHBOARD SUMMARY =================
void showDashboardSummary() {
    int totalProducts   = (int)inventory.size();
    int lowStockCount   = 0;
    int totalEmployees  = (int)employees.size();

    for (const auto &p : inventory) {
        if (p.quantity <= 5) lowStockCount++;
    }

    time_t now = time(0);
    tm *ltm = localtime(&now);

    setColor(11);
    cout << "===========================================" << endl;
    cout << "   GROCERY STORE MANAGEMENT SYSTEM" << endl;
    cout << "===========================================" << endl;
    setColor(7);

    setColor(13);
    cout << "Logged in as: ";
    setColor(7);
    setColor(10);
    cout << currentUser.role << endl;
    setColor(7);

    setColor(13);
    cout << "Date/Time   : ";
    setColor(7);
    setColor(9);
    cout << put_time(ltm, "%d-%m-%Y %H:%M:%S") << endl;
    setColor(7);

    setColor(13);
    cout << "Total Items : ";
    setColor(7);
    setColor(10);
    cout << totalProducts << "  ";
    setColor(7);

    setColor(13);
    cout << "Low Stock : ";
    setColor(7);
    setColor(10);
    cout << lowStockCount << "  ";
    setColor(7);

    setColor(13);
    cout << "Employees : ";
    setColor(7);
    setColor(10);
    cout << totalEmployees << endl;
    setColor(7);

    setColor(9);
    cout << string(43, '-') << endl;
    setColor(7);
}

// ================= MAIN =================
int main() {
    loadFromFile();
    if(!login()){
        setColor(12);
        cout << "Invalid login. Exiting.\n";
        setColor(7);
        return 0;
    }

    int choice;
    do {
        cout << endl;
        showDashboardSummary();

        // MENU
        setColor(14);
        cout << "\n1  Add Product"        << endl;
        cout << "2  View Products"       << endl;
        cout << "3  Search Product"      << endl;
        cout << "4  Update Stock"        << endl;
        cout << "5  Sell Product"        << endl;
        cout << "6  Profit"              << endl;
        cout << "7  Reset"               << endl;
        cout << "8  End of Year Sale"    << endl;
        cout << "9  Check Reorder"       << endl;
        cout << "10 Inventory Summary"   << endl;
        cout << "11 Add Employee"        << endl;
        cout << "12 View Employees"      << endl;
        cout << "13 Update Employee"     << endl;
        cout << "14 Delete Employee"     << endl;
        cout << "15 Supplier Purchase"   << endl;
        cout << "16 Exit"                << endl;
        setColor(7);

        setColor(9);
        cout << "Choice: ";
        setColor(7);
        cin >> choice;

        if (!isActionAllowed(choice)) {
            setColor(12);
            cout << "You do not have permission to perform this action." << endl;
            setColor(7);
            continue;
        }

        switch (choice) {
            case 1:
                addProduct();
                break;
            case 2:
                viewProducts();
                break;
            case 3:
                searchProduct();
                break;
            case 4:
                updateStock();
                break;
            case 5:
                sellProduct();
                break;
            case 6:
                addEmployee();
                break;
            case 7:
                viewEmployees();
                break;
            case 8:
                updateEmployee();
                break;
            case 9:
                deleteEmployee();
                break;
            case 10:
                addSupplierPurchase();
                break;
            case 11:
                endOfYearSale();
                break;
            case 12:
                checkReorderThreshold();
                break;
            case 13:
                inventorySummaryReport();
                break;
            case 14:
                deleteEmployee();
                break;
            case 15:
                resetSystem();
                break;
            case 16:

                break;
            default:
                setColor(12);
                cout << "Invalid choice! Please try again." << endl;
                setColor(7);
        }
    } while (choice != 16);

    setColor(11);
    cout << "\n....Thank you for using the Grocery Store Management System.... " << endl;
    setColor(7);
    return 0;
}