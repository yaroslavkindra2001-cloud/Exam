#pragma once
#include "structs.h"


void print_cars(car cars[], int size);

void edit_cars(car*& cars, int& size); 



void print_employees(employee employees[], int size);

void edit_employees(employee*& employees, int& size);


void print_sales(sale sales[], int size);

void edit_sales(sale*& sales, int& size, employee employees[], int emp_size, car cars[], int car_size);


void save_all(employee employees[], int emp_size, car cars[], int car_size, sale sales[], int sale_size);
void load_all(employee*& employees, int& emp_size, car*& cars, int& car_size, sale*& sales, int& sale_size);


int total_sales_sum(sale sales[], int sale_size);
