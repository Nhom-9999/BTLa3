#include "QuanLyKhoanThu.h"

// THEM KHOAN THU (khong in gi, Menu tu bao ket qua)
bool QuanLyKhoanThu::ThemKhoanThu(KhoanThu* k) {
    if (k == NULL) return false;
    if (k->tinhTien() < 0) {
        delete k;
        return false;
    }
    dsKhoanThu.push_back(k);
    return true;
}

const vector<KhoanThu*>& QuanLyKhoanThu::getDsKhoanThu() const {
    return dsKhoanThu;
}

// HIEN THI DANH SACH
void QuanLyKhoanThu::hienThiDanhSach() {
    if (dsKhoanThu.empty()) {
        cout << "Danh sach khoan thu trong!";
        return;
    }
    for (size_t i = 0; i < dsKhoanThu.size(); i++) {
        cout << "\n===== KHOAN THU " << i + 1 << " =====";
        dsKhoanThu[i]->hienThiThongTin();
        cout << endl;
    }
}

// TINH TONG TIEN
double QuanLyKhoanThu::tinhTongTien() {
    double tong = 0;
    for (size_t i = 0; i < dsKhoanThu.size(); i++) tong += dsKhoanThu[i]->tinhTien();
    return tong;
}

// DESTRUCTOR
QuanLyKhoanThu::~QuanLyKhoanThu() {
    for (size_t i = 0; i < dsKhoanThu.size(); i++) delete dsKhoanThu[i];
}
