#include <iostream>
#include <fstream>
#include <sstream>
#include "../include/admin.hpp"
#include "../include/manager.hpp"
#include "../include/sales_employee.hpp"
#include "../include/chef.hpp"

using namespace std;
string verifycreds(const string &username, const string &password)
{
    ifstream file("../TXT/credentials.txt");
    if (!file)
    {
        return "Error";
    }
    string line;
    while (getline(file, line))
    {
        stringstream ss(line);
        string uname, pass, role;
        getline(ss, uname, ',');
        getline(ss, pass, ',');
        getline(ss, role, ',');
        if (uname == username && pass == password)
        {
            return role;
        }
    }
    return "";
}
int main()
{
    string uname, pass, role;
    int choice;
    bool exit = false;
    while (exit == false)
    {
        cout << "\nWelcome To Food Management System" << endl;
        cout << "\tLogin Below" << endl;
        cout << "\nIf You Want To Exit Username(0) Pass(0)" << endl;
        cout << "\nEnter Your Username: ";
        cin >> uname;
        cout << "Enter Password: ";
        cin >> pass;
        role = verifycreds(uname, pass);
        if (role == "Admin")
        {
            Admin obj1;
            obj1.menu();
        }
        else if (role == "Manager")
        {
            Manager obj1;
            obj1.menu();
        }
        else if (role == "Chef")
        {
            Chef obj1;
            obj1.menu();
        }
        else if (role == "Sales_Employee")
        {
            Sales_Employee obj1;
            obj1.menu();
        }
        else if (role == "Error")
        {
            cout << "Error Opening File" << endl;
        }
        else
        {
            if (uname == "0" && pass == "0")
            {
                cout << "Thank You For Using Our System. Goodbye!" << endl;
                break;
            }
            char c1;
            cout << "Invalid Cedentials!" << endl;
            cout << "Do you want to login again (L) or exit program (E): ";
            cin >> c1;
            if (c1 == 'E' || c1 == 'e')
            {
                exit = true;
                cout << "Thank You For Using Our System. Goodbye!" << endl;
            }
        }
    }
}
