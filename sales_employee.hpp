#ifndef SALES_EMPLOYEE_HPP
#define SALES_EMPLOYEE_HPP
#include <string>
using namespace std;
const int MAX_ITEMS=100;
struct MenuItem{
    string id, name;
    int price;
    int stock;
};
class Sales_Employee{
    private:
    string uname_se;
    MenuItem items[MAX_ITEMS];
    MenuItem orderItems[MAX_ITEMS];
    int orderQty[MAX_ITEMS];
    int orderCount,itemCount;
    public:
    Sales_Employee();
    Sales_Employee(string uname_se,int orderCount,int itemCount);
    void menu();
    void display_menu();
    void take_order();
    void invoice();
};
#endif