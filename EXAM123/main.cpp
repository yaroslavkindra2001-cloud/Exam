#include <iostream>
#include "structs.h"
#include "func.h"
using namespace std;






int main() {
    system("chcp 65001");
    int action;


    int size_cars = 0;
    car* cars = new car[size_cars];

    int size_employees = 0;
    employee* employees = new employee[size_employees];

    int size_sales = 0;
    sale* sales = new sale[size_sales];

    do {
        cout << "\n--- Avto\n";
        cout << "1. View cars list\n"
            << "2. Edit cars list\n"
            << "3. View employees list\n"
            << "4. Edit employees list\n"
            << "5. View sales list\n"
            << "6. Edit sales list\n"
            << "7 total sum\n"
            << "8. Load from file\n"
            << "9. Save to file\n"
            << "0. Exit\n";
        cout << "Select action: ";
        cin >> action;
        cout << endl;

        switch (action) {
        case 1:
            print_cars(cars, size_cars);
            break;
        case 2:
            edit_cars(cars, size_cars);
            break;
        case 3:
            print_employees(employees, size_employees);
            break;
        case 4:
            edit_employees(employees, size_employees);
            break;
        case 5:
            print_sales(sales, size_sales);
            break;
        case 6:
            edit_sales(sales, size_sales, employees, size_employees, cars, size_cars);
            break;
        case 7: 
            int total = total_sales_sum(sales, size_sales);
            cout << "Total sales sum: " << total << endl;
            break;
        case 8:
            load_all(employees, size_employees, cars, size_cars, sales, size_sales);
            break;
        case 9:
            save_all(employees, size_employees, cars, size_cars, sales, size_sales);
            break;
        case 0:
            cout << "Exit\n";
            break;
        default:
            cout << "Error action\n";
            break;
        }
    } while (action != 0);


    delete[] cars;
    delete[] employees;
    delete[] sales;

    return 0;
}
