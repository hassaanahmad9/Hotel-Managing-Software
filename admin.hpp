#ifndef ADMIN_HPP
#define ADMIN_HPP
#include <string>
using namespace std;
class Admin {
    private:
    string uname;
    public:
    Admin();
    Admin(string uname);
    void menu();
    void add_employees();
    void remove_employees();
    void view_employee_records();
    void view_logs();
};
#endif
