
#include<iostream>
#include "PhongFactory.h"
#include "QuanLyPhong.h"

using namespace std;

int main() {
    QuanLyPhong ql;

    PhongTro* p1 = PhongFactory::taoPhong(
        1, "P101", 25, 2000000, "Trong"
    );

    PhongTro* p2 = PhongFactory::taoPhong(
        2, "P102", 30, 3000000, "Da thue"
    );

    PhongTro* p3 = PhongFactory::taoPhong(
        3, "P103", 35, 4000000, "Trong"
    );

    ql.ThemPhong(p1);
    ql.ThemPhong(p2);
    ql.ThemPhong(p3);

    cout << "\n\nDANH SACH PHONG TRO";
    ql.hienThiDanhSach();

    return 0;
}
