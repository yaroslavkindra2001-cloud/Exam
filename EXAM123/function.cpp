#include "func.h"
#include <iostream>
using namespace std;

#pragma region cars_func

void print_cars(car cars[], int size) {
    cout << "Cars: " << size << "\n\n";
    for (int i = 0; i < size; i++) {
        cout << i + 1 << ". " << cars[i].Name << " "
            << cars[i].Model << " (" << cars[i].date.year << ") "
            << "Self: " << cars[i].Self_price << " Price: " << cars[i].price << "\n";
    }
}

void edit_cars(car*& cars, int& size) {
    char choice;
    cout << "Remove/Add (r/a): ";
    cin >> choice;

    switch (choice) {
    case 'a': {
        car* newArr = new car[size + 1];
        for (int i = 0; i < size; i++) newArr[i] = cars[i];

        cin.ignore(1000, '\n');
        cout << "Manufacturer: "; cin.getline(newArr[size].Name, 20);
        cout << "Day: "; cin >> newArr[size].date.day;
        cout << "Month: "; cin >> newArr[size].date.month;
        cout << "Year: "; cin >> newArr[size].date.year;
        cin.ignore(1000, '\n');
        cout << "Model: "; cin.getline(newArr[size].Model, 20);
        cout << "Self price: "; cin >> newArr[size].Self_price;
        cout << "Potential price: "; cin >> newArr[size].price;

        delete[] cars;
        cars = newArr;
        size++;
        cout << "Car added!\n";
        break;
    }
    case 'r': {
        if (size == 0) { cout << "List empty!\n"; break; }
        int index; cout << "Enter index: "; cin >> index; index--;
        if (index < 0 || index >= size) { cout << "Invalid!\n"; break; }

        car* newArr = new car[size - 1];
        for (int i = 0, j = 0; i < size; i++) if (i != index) newArr[j++] = cars[i];

        delete[] cars;
        cars = newArr;
        size--;
        cout << "Car removed!\n";
        break;
    }
    default: cout << "Error!\n"; break;
    }
}

#pragma endregion


#pragma region employee_func
void print_employees(employee employees[], int size) {
    cout << "Employees: " << size << "\n\n";
    for (int i = 0; i < size; i++) {
        cout << i + 1 << ". " << employees[i].Full_name << ", "
            << employees[i].Job_title << ", "
            << employees[i].Number << ", "
            << employees[i].Email << "\n";
    }
}

void edit_employees(employee*& employees, int& size) {
    char choice;
    cout << "Remove/Add (r/a): ";
    cin >> choice;

    switch (choice) {
    case 'a': {
        employee* newArr = new employee[size + 1];
        for (int i = 0; i < size; i++) newArr[i] = employees[i];

        cin.ignore(1000, '\n');
        cout << "Full name: "; cin.getline(newArr[size].Full_name, 50);
        cout << "Job title: "; cin.getline(newArr[size].Job_title, 40);
        cout << "Phone number: "; cin.getline(newArr[size].Number, 13);
        cout << "Email: "; cin.getline(newArr[size].Email, 40);

        delete[] employees;
        employees = newArr;
        size++;
        cout << "Employee added!\n";
        break;
    }
    case 'r': {
        if (size == 0) { cout << "List empty!\n"; break; }
        int index; cout << "Enter index: "; cin >> index; index--;
        if (index < 0 || index >= size) { cout << "Invalid!\n"; break; }

        employee* newArr = new employee[size - 1];
        for (int i = 0, j = 0; i < size; i++) if (i != index) newArr[j++] = employees[i];

        delete[] employees;
        employees = newArr;
        size--;
        cout << "Employee removed!\n";
        break;
    }
    default: cout << "Error!\n"; break;
    }
}
#pragma endregion


#pragma region sale_func
void print_sales(sale sales[], int size) {
    cout << "Sales: " << size << "\n\n";
    for (int i = 0; i < size; i++) {
        cout << i + 1 << ". Seller: " << sales[i].seller.Full_name
            << ", Car: " << sales[i].name_car.Name << " " << sales[i].name_car.Model
            << ", Date: " << sales[i].sale_date.day << "." << sales[i].sale_date.month << "." << sales[i].sale_date.year
            << ", Price: " << sales[i].real_price
            << ", Profit: " << sales[i].real_price - sales[i].name_car.Self_price << "\n";
    }
}

void edit_sales(sale*& sales, int& size, employee employees[], int emp_size, car cars[], int car_size) {
    char choice;
    cout << "Remove/Add (r/a): ";
    cin >> choice;

    switch (choice) {
    case 'a': {
        if (emp_size == 0 || car_size == 0) { cout << "Need employees and cars\n"; break; }

        sale* newArr = new sale[size + 1];
        for (int i = 0; i < size; i++) newArr[i] = sales[i];

        int emp_index, car_index;
        cout << "Select employee index: "; cin >> emp_index; emp_index--;
        cout << "Select car index: "; cin >> car_index; car_index--;
        if (emp_index < 0 || emp_index >= emp_size || car_index < 0 || car_index >= car_size) {
            cout << "Invalid!\n"; delete[] newArr; break;
        }

        cout << "Sale date (day/month/year): ";
        cin >> newArr[size].sale_date.day >> newArr[size].sale_date.month >> newArr[size].sale_date.year;
        cout << "Real price: "; cin >> newArr[size].real_price;

        newArr[size].seller = employees[emp_index];
        newArr[size].name_car = cars[car_index];

        delete[] sales;
        sales = newArr;
        size++;
        cout << "Sale added\n";
        break;
    }
    case 'r': {
        if (size == 0) { cout << "List empty\n"; break; }
        int index; cout << "Enter number: "; cin >> index; index--;
        if (index < 0 || index >= size) { cout << "Invalid\n"; break; }

        sale* newArr = new sale[size - 1];
        for (int i = 0, j = 0; i < size; i++) if (i != index) newArr[j++] = sales[i];

        delete[] sales;
        sales = newArr;
        size--;
        cout << "Sale removed\n";
        break;
    }
    default: cout << "Error\n"; break;
    }
}

#pragma endregion


void save_all(employee employees[], int emp_size, car cars[], int car_size, sale sales[], int sale_size) {
    FILE* file = nullptr;
    fopen_s(&file, "database.txt", "w");
    if (!file) { cout << "File error\n"; return; }

    fprintf_s(file, "%d\n", emp_size);
    for (int i = 0; i < emp_size; i++)
        fprintf_s(file, "%s|%s|%s|%s\n", employees[i].Full_name, employees[i].Job_title,
            employees[i].Number, employees[i].Email);

    fprintf_s(file, "%d\n", car_size);
    for (int i = 0; i < car_size; i++)
        fprintf_s(file, "%s|%d %d %d|%s|%d|%d\n", cars[i].Name, cars[i].date.day, cars[i].date.month,
            cars[i].date.year, cars[i].Model, cars[i].Self_price, cars[i].price);

    fprintf_s(file, "%d\n", sale_size);
    for (int i = 0; i < sale_size; i++)
        fprintf_s(file, "%s|%s|%d %d %d|%d\n", sales[i].seller.Full_name, sales[i].name_car.Name,
            sales[i].sale_date.day, sales[i].sale_date.month, sales[i].sale_date.year, sales[i].real_price);

    fclose(file);
    cout << "Saved\n";
}

void load_all(employee*& employees, int& emp_size, car*& cars, int& car_size, sale*& sales, int& sale_size)
{
    FILE* file = nullptr;
    fopen_s(&file, "database.txt", "r");
    if (!file) {
        cout << "No file\n";
        return;
    }


    fscanf_s(file, "%d\n", &emp_size);
    employees = new employee[emp_size];
    for (int i = 0; i < emp_size; i++) {
        fscanf_s(file, " %49[^|]|%39[^|]|%12[^|]|%39[^\n]\n",
            employees[i].Full_name, (unsigned)_countof(employees[i].Full_name),
            employees[i].Job_title, (unsigned)_countof(employees[i].Job_title),
            employees[i].Number, (unsigned)_countof(employees[i].Number),
            employees[i].Email, (unsigned)_countof(employees[i].Email));
    }


    fscanf_s(file, "%d\n", &car_size);
    cars = new car[car_size];
    for (int i = 0; i < car_size; i++) {
        fscanf_s(file, " %19[^|]|%d %d %d|%19[^|]|%d|%d\n",
            cars[i].Name, (unsigned)_countof(cars[i].Name),
            &cars[i].date.day,
            &cars[i].date.month,
            &cars[i].date.year,
            cars[i].Model, (unsigned)_countof(cars[i].Model),
            &cars[i].Self_price,
            &cars[i].price);
    }


    fscanf_s(file, "%d\n", &sale_size);
    sales = new sale[sale_size];
    for (int i = 0; i < sale_size; i++) {
        fscanf_s(file, " %49[^|]|%19[^|]|%d %d %d|%d\n",
            sales[i].seller.Full_name, (unsigned)_countof(sales[i].seller.Full_name),
            sales[i].name_car.Name, (unsigned)_countof(sales[i].name_car.Name),
            &sales[i].sale_date.day,
            &sales[i].sale_date.month,
            &sales[i].sale_date.year,
            &sales[i].real_price);
    }

    fclose(file);
    cout << "Loaded\n";
}



int total_sales_sum(sale sales[], int sale_size) {
    int sum = 0;
    for (int i = 0; i < sale_size; i++) {
        sum += sales[i].real_price;
    }
    return sum;
}
