#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include "../include/chef.hpp"
using namespace std;
Chef::Chef()
{
    uname_c = "";
}
Chef::Chef(string uname)
{
    this->uname_c = uname;
}

void Chef::menu()
{
    int choice;
    do
    {
        cout << "\n===== Chef Menu =====\n";
        cout << "1. View Recipe Requests" << endl;
        cout << "2. Add Recipes" << endl;
        cout << "3. Edit Recipes" << endl;
        cout << "4. View Menu with Recipes" << endl;
        cout << "0. Logout" << endl;
        cout << "\n Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case (1):
            view_requests();
            break;
        case (2):
            add_recipes();
            break;
        case (3):
            edit_recipe();
            break;
        case (4):
            view_all();
            break;
        case (0):
            cout << "Logging out...." << endl;
            break;
        default:
            cout << "Invalid Choice" << endl;
        }
    } while (choice != 0);
}

void Chef::view_requests()
{
    ifstream reqs("../TXT/requests.txt");
    string line;

    cout << "----Viewing Requests----" << endl;
    while (getline(reqs, line))
    {
        stringstream ss(line);
        string name, price, quantity, category;
        getline(ss, name, ',');
        getline(ss, price, ',');
        getline(ss, quantity, ',');
        getline(ss, category);
        cout << "Item: " << name << " | Category: " << category << " | Price: " << price << " | Qty: " << quantity << endl;
    }
    reqs.close();
}

void Chef::add_to_menu(const string &iname, const string &price, const string &quantity)
{
    ifstream menu_read("../TXT/menu.txt");
    string menu_line;
    int max_id = 0;

    if(!menu_read.is_open())
    {
        cout << "Unable to open menu.txt" << endl;
        return;
    }

    while (getline(menu_read, menu_line))
    {
        stringstream ss(menu_line);
        string id_str;
        getline(ss, id_str, ',');
        int id = stoi(id_str);
        if (id > max_id)
        {
            max_id = id;
        }
    }
    menu_read.close();

    int new_id = max_id + 1;

    ofstream menu_write("../TXT/menu.txt", ios::app);
    if(!menu_write.is_open())
    {
        cout << "Unable to open menu.txt" << endl;
        return;
    }
    menu_write << new_id << ',' << iname << ',' << price << ',' << quantity << endl;
    menu_write.close();
}

void Chef::add_recipes()
{
    string iname;
    cin.ignore();
    cout << "Enter item name: ";
    getline(cin, iname);

    fstream reqs("../TXT/requests.txt");
    ofstream temp("../TXT/temp.txt");

    if(!reqs.is_open() || !temp.is_open())
    {
        cout << "Unable to open files" << endl;
        return;
    }

    string line, price, quantity;
    bool found = false;
    while (getline(reqs, line))
    {
        stringstream ss(line);
        string name, category;
        getline(ss, name, ',');
        getline(ss, price, ',');
        getline(ss, quantity, ',');
        getline(ss, category);
        if (name == iname)
        {
            found = true;
            continue;
        }
        temp << line << endl;
    }
    reqs.close();
    temp.close();

    if (!found)
    {
        cout << "This item is not in pending requests" << endl;
        return;
    }

    string ingredients, steps;
    cout << "Enter Ingredients: ";
    getline(cin, ingredients);
    cout << "Enter Steps: ";
    getline(cin, steps);

    ofstream recipes("../TXT/recipes.txt");

    if(!recipes.is_open())
    {
        cout << "Unable to open recipes.txt" << endl;
        return;
    }

    recipes << iname << '|' << ingredients << '|' << steps << endl;
    recipes.close();

    add_to_menu(iname, price, quantity);

    remove("../TXT/requests.txt");
    rename("../TXT/temp.txt", "../TXT/requests.txt");

    cout << "Recipe added and removed from requests, and added to menu" << endl;
}

void Chef::edit_recipe()
{
    string iname;
    cin.ignore();
    cout << "Enter item name: ";
    getline(cin, iname);

    ifstream recipes("../TXT/recipes.txt");
    ofstream temp("../TXT/temp.txt");

    if(!recipes.is_open() || !temp.is_open())
    {
        cout << "Unable to open files" << endl;
        return;
    }

    string line;
    bool found = false;
    while (getline(recipes, line))
    {
        stringstream ss(line);
        string name;
        getline(ss, name, '|');
        if (name == iname)
        {
            found = true;
            string ingredients, steps;
            cout << "Enter updated ingredients: ";
            getline(cin, ingredients);
            cout << "Enter updated steps: ";
            getline(cin, steps);
            temp << iname << '|' << ingredients << '|' << steps << endl;
        }
        else
        {
            temp << line << endl;
        }
    }

    recipes.close();
    temp.close();

    if (!found)
    {
        cout << "Entered item not in recipes" << endl;
        remove("../TXT/temp.txt");
        return;
    }

    remove("../TXT/recipes.txt");
    rename("../TXT/temp.txt", "../TXT/recipes.txt");
    cout << "Recipe Updated Successfully" << endl;
}

void Chef::view_all()
{
    ifstream menu("../TXT/menu.txt");

    if (!menu.is_open())
    {
        cout << "Failed to open menu.txt\n";
        return;
    }

    cout << "\n--- MENU WITH RECIPES ---\n";

    string menu_line;
    while (getline(menu, menu_line))
    {
        stringstream ss(menu_line);
        string id, name, price, quantity;
        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, price, ',');
        getline(ss, quantity);

        cout << "\nItem: " << name << " | Price: " << price << " | Stock: " << quantity << "\n";

        ifstream recipes("../TXT/recipes.txt");
        if (!recipes.is_open())
        {
            cout << "Failed to open recipes.txt\n";
            continue;
        }

        string recipe_line;
        bool found = false;

        while (getline(recipes, recipe_line))
        {
            stringstream rs(recipe_line);
            string rname, ingredients, steps;
            getline(rs, rname, '|');
            getline(rs, ingredients, '|');
            getline(rs, steps);

            if (rname == name)
            {
                cout << "  Ingredients: " << ingredients << "\n";
                cout << "  Steps: " << steps << "\n";
                found = true;
                break;
            }
        }

        if (!found)
        {
            cout << "  Recipe not found.\n";
        }

        recipes.close();
    }

    menu.close();
}
