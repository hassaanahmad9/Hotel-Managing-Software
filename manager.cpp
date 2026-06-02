#include <iostream>
#include <fstream>
#include <sstream>
#include "../include/manager.hpp"

using namespace std;
Manager::Manager()
{
    uname_m = "";
}
Manager::Manager(string uname)
{
    this->uname_m = uname;
}
void Manager::menu()
{
    int choice;
    do
    {
        cout << "\n===== Manager Menu =====\n";
        cout << "1. Order Items\n";
        cout << "2. Increase Stock Quantity\n";
        cout << "3. View Sales Report\n";
        cout << "0. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case (1):
            order_items();
            break;
        case (2):
            increase_quantity();
            break;
        case (3):
            view_sales_rep();
            break;
        case (0):
            cout << "Logging out...." << endl;
            break;
        default:
            cout << "Invalid choice" << endl;
        }

    } while (choice != 0);
}

void Manager::order_items()
{
    string itemname, category;
    int price, quantity;

    cin.ignore();

    cout << "Enter Product Name: ";
    getline(cin, itemname);

    cout << "Enter Product Category (Meal/Dessert/Drink): ";
    getline(cin, category);

    cout << "Enter Product Price: ";
    cin >> price;

    cout << "Enter Product Quantity: ";
    cin >> quantity;

    ofstream reqs("../TXT/requests.txt", ios::app);

    if(!reqs.is_open())
    {
        cout << "Unable to open requests.txt" << endl;
        return;
    }

    if (reqs)
    {
        reqs << itemname << ',' << price << ',' << quantity << ',' << category << endl;
        cout << "Request sent to Chef!" << endl;
    }
    else
    {
        cout << "Error writing to requests.txt" << endl;
    }
    reqs.close();
}

void Manager::increase_quantity()
{
    string itemname;
    int increaseQty;

    cout << "Enter Item Name To Restock: ";
    cin.ignore();
    getline(cin, itemname);

    ifstream menu("../TXT/menu.txt");
    ofstream temp("../TXT/temp.txt");
    string line;
    bool updated = false;

    if(!menu.is_open() || !temp.is_open())
    {
        cout << "Unable to open files" << endl;
        return;
    }

    while (getline(menu, line))
    {
        stringstream ss(line);
        string id, name, priceStr, qtyStr;
        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, priceStr, ',');
        getline(ss, qtyStr, ',');

        if (name == itemname)
        {
            cout << "Enter quantity to add: ";
            cin >> increaseQty;
            int qty = stoi(qtyStr);
            qty += increaseQty;
            temp << id << ',' << name << ',' << priceStr << ',' << qty << "\n";
            updated = true;
        }
        else
        {
            temp << line << "\n";
        }
    }

    menu.close();
    temp.close();
    remove("../TXT/menu.txt");
    rename("../TXT/temp.txt", "../TXT/menu.txt");

    if (updated)
        cout << "Stock updated.\n";
    else
        cout << "Item not found.\n";
}

void Manager::view_sales_rep()
{
    ifstream logs("../TXT/sales.txt");
    string line;
    int total = 0;

    if(!logs.is_open())
    {
        cout << "Unable to open sales.txt" << endl;
        return;
    }

    cout << "\n--- Sales Report ---\n";
    while (getline(logs, line))
    {
        stringstream ss(line);
        string name, qty, amt, time;
        getline(ss, name, ',');
        getline(ss, qty, ',');
        getline(ss, amt, ',');
        getline(ss, time);
        cout << "Item: " << name << " |  Quantity: " << qty << " | Total Bill: " << amt << " | Time stamp: " << time << endl;
        total += stoi(amt);
    }

    cout << "Total Revenue: " << total << endl;

    logs.close();
}
