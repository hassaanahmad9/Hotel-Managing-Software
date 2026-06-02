#include <iostream>
#include <fstream>
#include <sstream>
#include "../include/admin.hpp"
using namespace std;

Admin::Admin()
{
    uname = "";
}
Admin::Admin(string uname)
{
    this->uname = uname;
}

void Admin::menu()
{
    int choice;
    do
    {
        cout << "\n===== Admin Menu =====\n";
        cout << "1. Add Employee\n";
        cout << "2. Remove Employee\n";
        cout << "3. View All Employees\n";
        cout << "4. View Activity Logs\n";
        cout << "0. Logout\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case (1):
            add_employees();
            break;
        case (2):
            remove_employees();
            break;
        case (3):
            view_employee_records();
            break;
        case (4):
            view_logs();
            break;
        case (0):
            cout << "Logging out...." << endl;
            break;
        default:
            cout << "Invalid choice" << endl;
        }

    } while (choice != 0);
}

void Admin::add_employees()
{
    string user, pass, role, name;
    cout << "Enter name: ";
    cin >> name;
    cout << "Enter username: ";
    cin >> user;
    cout << "Enter password: ";
    cin >> pass;
    cout << "Enter role (Manager/Chef/Sales_Employee): ";
    cin >> role;

    ofstream creds("../TXT/credentials.txt", ios::app);
    if(!creds.is_open())
    {
        cout << "Unable to open credentials.txt" << endl;
        return;
    }

    creds << user << "," << pass << "," << role << "," << name << endl;
    cout << "Employee added successfully" << endl;

    creds.close();
}

void Admin::remove_employees()
{

    string uname;
    cout << "Enter username to remove: ";
    cin >> uname;

    ifstream creds("../TXT/credentials.txt");
    ofstream temp("temp.txt");

    if(!creds.is_open() || !temp.is_open())
    {
        cout << "Unable to open files" << endl;
        return;
    }

    string line;
    bool found = false;

    while (getline(creds, line))
    {
        if (line.find(uname + ",") == string::npos)
        {
            temp << line << "\n";
        }
        else
        {
            found = true;
        }
    }
    creds.close();
    temp.close();

    if (found)
    {
        remove("../TXT/credentials.txt");
        rename("temp.txt", "../TXT/credentials.txt");
        cout << "Employee removed.\n";
    }
    else
    {
        remove("temp.txt");
        cout << "Username not found.\n";
    }
}

void Admin::view_employee_records()
{
    ifstream creds("../TXT/credentials.txt");
    string line;

    if(!creds.is_open())
    {
        cout << "Unable to open credentials.txt" << endl;
        return;
    }

    cout << "----Employee Record----" << endl;
    while (getline(creds, line))
    {
        stringstream ss(line);
        string name, pass, username, role;
        getline(ss, username, ',');
        getline(ss, pass, ',');
        getline(ss, role, ',');
        getline(ss, name);
        cout << "Name: " << name << " | Username: " << username << " | Role: " << role << endl;
    }
    creds.close();
}

void Admin::view_logs()
{
    ifstream logs("../TXT/sales.txt");
    string line;

    if(!logs.is_open())
    {
        cout << "Unable to open sales.txt" << endl;
        return;
    }

    cout << "\n--- Logs ---\n";
    while (getline(logs, line))
    {
        stringstream ss(line);
        string name, qty, amt, time;
        getline(ss, name, ',');
        getline(ss, qty, ',');
        getline(ss, amt, ',');
        getline(ss, time);
        cout << "Item: " << name << " |  Quantity: " << qty << " | Total Bill: " << amt << " | Time stamp: " << time << endl;
    }
    logs.close();
}
