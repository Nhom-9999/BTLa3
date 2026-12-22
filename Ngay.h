#ifndef NGAY_H
#define NGAY_H

#include <iostream>
#include <string>
using namespace std;

// LOP NGAY: luu ngay/thang/nam, co cac toan tu so sanh, tru va xuat ra man hinh
class Ngay {
private:
    int ngay, thang, nam;
    int soNgay() const;                 // so ngay tinh tu 01/01/0001, dung cho operator-

public:
    Ngay();                             // mac dinh 01/01/2000
    Ngay(int ngay, int thang, int nam);

    int getNgay() const;
    int getThang() const;
    int getNam() const;

    bool laHopLe() const;               // ngay thang nam co that khong (nam 2000-2100)
    string toString() const;            // dang "dd/mm/yyyy"
    static bool tuChuoi(string s, Ngay& ketQua);   // doc tu "dd/mm/yyyy", sai thi tra ve false

    // ---- Nap chong toan tu ----
    bool operator<(const Ngay& b) const;
    bool operator==(const Ngay& b) const;
    bool operator!=(const Ngay& b) const;
    bool operator<=(const Ngay& b) const;
    bool operator>(const Ngay& b) const;
    bool operator>=(const Ngay& b) const;
    int operator-(const Ngay& b) const; // so ngay giua hai ngay: (*this) - b
};

ostream& operator<<(ostream& os, const Ngay& n);   // cho phep: cout << ngay

#endif
