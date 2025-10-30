#include <iostream>

struct Date
{
    int day, month, year;
};

void hienDate(Date date)
{
    std::cout << date.day << "/" << date.month << "/" << date.year << std::endl;
}

Date nhapDate()
{
    Date date;
    std::cout << "Nhap ngay:";
    std::cin >> date.day;
    std::cout << "Nhap thang:";
    std::cin >> date.month;
    std::cout << "Nhap nam:";
    std::cin >> date.year;
    return date;
}