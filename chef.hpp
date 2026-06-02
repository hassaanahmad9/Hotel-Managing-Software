#ifndef CHEF_HPP
#define CHEF_HPP
#include <string>
using namespace std;
class Chef {
    private:
    string uname_c;
    public:
    Chef();
    Chef(string uname);
    void menu();
    void add_to_menu(const string& iname, const string& price, const string& quantity);
    void view_requests();
    void add_recipes();
    void edit_recipe();
    void view_all();
};
#endif