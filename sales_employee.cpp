#include "../include/sales_employee.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <algorithm>
#include <iomanip>
#include <chrono>
#include <ctime>
using namespace std;

Sales_Employee::Sales_Employee()
{
    uname_se = "";
    orderCount = 0;
    itemCount = 0;
}
Sales_Employee::Sales_Employee(string uname, int orderCount, int itemCount)
{
    this->uname_se = uname;
    this->orderCount = 0;
    this->itemCount = 0;
}

void Sales_Employee::menu()
{
    int choice;
    do
    {
        cout << "\n===== Sales Menu =====\n";
        cout << "1. Display menu\n";
        cout << "2. Take Order\n";
        cout << "0. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case (1):
            display_menu();
            break;
        case (2):
            take_order();
            break;
        case (0):
            cout << "Logging out...\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

void Sales_Employee::display_menu()
{
    itemCount = 0;
    ifstream file("../TXT/menu.txt");
    if (!file.is_open())
    {
        cout << "Unable to open menu.txt" << endl;
        return;
    }
    string line;
    cout << "+----+----------------------+--------+----------+" << endl;
    cout << "| ID | Item Name            | Price  | In Stock |" << endl;
    cout << "+----+----------------------+--------+----------+" << endl;
    while (getline(file, line))
    {
        int comma_count = count(line.begin(), line.end(), ',');
        if (comma_count < 3 || itemCount == MAX_ITEMS)
        {
            continue;
        }
        stringstream ss(line);
        string id, name, price, stock;
        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, price, ',');
        getline(ss, stock, ',');
        items[itemCount++] = {id, name, stoi(price), stoi(stock)};
        cout << "| " << setw(2) << right << id << " "
             << "| " << setw(20) << left << name << " "
             << "| " << setw(6) << right << price << " | "
             << setw(8) << right << stock << " |\n";
    }
    cout << "+----+----------------------+--------+----------+\n";
    file.close();
}

void Sales_Employee::take_order()
{
    orderCount = 0;
    display_menu();
    string food_id;
    int quantity;
    while (true)
    {
        cout << "Enter ID for the food of your choice (Press 0 to finish): ";
        cin >> food_id;
        if (food_id == "0")
        {
            break;
        }
        cout << "Enter the quantity for selected item: ";
        cin >> quantity;
        bool found = false;
        for (int i = 0; i < itemCount; i++)
        {
            if (items[i].id == food_id)
            {
                found = true;
                if (items[i].stock >= quantity && quantity > 0)
                {
                    items[i].stock -= quantity;

                    orderItems[orderCount] = items[i];
                    orderQty[orderCount] = quantity;
                    orderCount++;
                    cout << "Order added to cart" << endl;
                }
                else
                {
                    cout << "Not enough stock or invalid quantity" << endl;
                }
                break;
            }
        }
        if (!found)
        {
            cout << "Item not found" << endl;
        }
    }
    ofstream write("../TXT/menu.txt");
    for (int i = 0; i < itemCount; i++)
    {
        write << items[i].id << "," << items[i].name << "," << items[i].price << "," << items[i].stock << endl;
    }
    write.close();

    invoice();
}

void Sales_Employee::invoice()
{
    if (orderCount == 0)
    {
        cout << "No items were ordered" << endl;
        return;
    }

    ofstream write_sales("../TXT/sales.txt", ios::app);
    if (!write_sales)
    {
        cout << "Unable to write to sales.txt" << endl;
        return;
    }

    cout << "--- INVOICE ---" << endl;
    int subtotal = 0;
    int total = 0;

    auto now = chrono::system_clock::now();
    time_t time_now = chrono::system_clock::to_time_t(now);
    tm *local_time = localtime(&time_now);
    char time_buffer[20];
    strftime(time_buffer, sizeof(time_buffer), "%Y-%m-%d %H:%M:%S", local_time);
    string timestamp(time_buffer);

    for (int i = 0; i < orderCount; i++)
    {
        subtotal = orderQty[i] * orderItems[i].price;
        cout << orderItems[i].name << " x " << orderQty[i] << " = " << subtotal << " PKR" << endl;
        write_sales << orderItems[i].name << ',' << orderQty[i] << ',' << subtotal << ',' << timestamp << endl;

        total += subtotal;
    }

    cout << "---------------------" << endl;
    cout << "Total Amount: " << total << " PKR" << endl;

    write_sales.close();
}