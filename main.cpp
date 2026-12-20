#include<iostream>
#include "KhoanThu.h"
#include "QuanLyKhoanThu.h"

using namespace std;

int main() {

    // 1. TAO DOI TUONG QUAN LY KHOAN THU
    QuanLyKhoanThu ql;

    // 2. THEM TIEN PHONG
    ql.ThemKhoanThu(new TienPhong(2000000));

    // 3. THEM TIEN DIEN
    ql.ThemKhoanThu(new TienDien(100, 150, 3500));

    // 4. THEM TIEN NUOC
    ql.ThemKhoanThu(new TienNuoc(10, 15000));

    // 5. THEM TIEN NUOC THEO DAU NGUOI
    ql.ThemKhoanThu(new TienNuocTheoDauNguoi(3, 30000));

    // 6. THEM TIEN DICH VU
    ql.ThemKhoanThu(new TienDichVu(100000));

    // 7. HIEN THI DANH SACH KHOAN THU
    cout << "\n\n========== DANH SACH KHOAN THU ==========\n";
    ql.hienThiDanhSach();

    // 8. TINH TONG TIEN
    cout << "\n\n========== TONG TIEN ==========\n";
    cout << "Tong tien cac khoan thu: " << ql.tinhTongTien();

    return 0;
}
