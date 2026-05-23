//#pragma once
//
//
//struct Date
//{
//    int day;
//    int month;
//    int year;
//};
//
//struct employee
//{
//    char Full_name[50];
//    char Job_title[40];
//    char Number[13];
//    char Email[40];
//};
//
//
//struct car
//{
//    char Name[20];
//    Date date;
//    char Model[20];
//    int Self_price;
//    int price;
//};
//
//struct deal
//{
//    employee employe;
//    Date date;
//    int price;
//};
//
//struct sale {
//    employee seller;
//    car name_car;
//    Date sale_date;
//    int real_price;
//};
//


#pragma once

struct Date {
    int day;
    int month;
    int year;
};

struct employee {
    char Full_name[50];
    char Job_title[40];
    char Number[13];
    char Email[40];
};

struct car {
    char Name[20];
    Date date;
    char Model[20];
    int Self_price;
    int price;
};

struct sale {
    employee seller;
    car name_car;
    Date sale_date;
    int real_price;
};
