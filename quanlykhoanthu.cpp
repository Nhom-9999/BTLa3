#include "quanlykhoanthu.h"

// THEM KHOAN THU
void QuanLyKhoanThu::ThemKhoanThu(KhoanThu* k) {
    if (k == NULL) {
        cout << "Khoan thu khong hop le!";
        return;
    }

    if (k->tinhTien() < 0) {
        cout << "So tien khong hop le!";
        delete k;
        return;
    }

    dsKhoanThu.push_back(k);

    cout << "Them khoan thu thanh cong!";
}


// HIEN THI DANH SACH
void QuanLyKhoanThu::hienThiDanhSach() {
    if (dsKhoanThu.empty()) {
        cout << "Danh sach khoan thu trong!";
        return;
    }

    for (int i = 0; i < dsKhoanThu.size(); i++) {
        cout << "\n===== KHOAN THU " << i + 1 << " =====";
        dsKhoanThu[i]->hienThiThongTin();
        cout << endl;
    }
}


// TINH TONG TIEN
double QuanLyKhoanThu::tinhTongTien() {
    double tong = 0;

    for (int i = 0; i < dsKhoanThu.size(); i++) {
        tong += dsKhoanThu[i]->tinhTien();
    }

    return tong;
}


// DESTRUCTOR
QuanLyKhoanThu::~QuanLyKhoanThu() {
    for (int i = 0; i < dsKhoanThu.size(); i++) {
        delete dsKhoanThu[i];
    }
}
