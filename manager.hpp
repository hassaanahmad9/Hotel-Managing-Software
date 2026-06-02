#ifndef MANAGER_HPP
#define MANAGER_HPP
#include <string>
#include <iostream>
using namespace std;
class Manager {
    private:
    string uname_m;
    public:
    Manager();
    Manager(string uname);
    void menu();
    void order_items();
    void increase_quantity();
    void view_sales_rep();
};
#endif