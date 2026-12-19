
#include "QuanLyPhong.h"

// KIEM TRA SO PHONG
bool QuanLyPhong::kiemTraSoPhong(string so) {
    for (int i = 0; i < dsPhong.size(); i++) {
        if (dsPhong[i]->getSoPhong() == so) {
            return false;
        }
    }
    return true;
}

// THEM PHONG
void QuanLyPhong::ThemPhong(PhongTro* p) {
    if (p == NULL) {
        cout << "Phong khong hop le!";
        return;
    }

    if (p->getSoPhong().empty()) {
        cout << "So phong khong duoc de trong!";
        delete p;
        return;
    }

    if (p->getDienTich() <= 0 || p->getGiaThue() <= 0) {
        cout << "Dien tich hoac gia thue khong hop le!";
        delete p;
        return;
    }

    if (!kiemTraSoPhong(p->getSoPhong())) {
        cout << "So phong da ton tai!";
        delete p;
        return;
    }

    dsPhong.push_back(p);

    cout << "Them phong thanh cong!";
}

// TIM KIEM PHONG
PhongTro* QuanLyPhong::timKiemPhong(string so) {
    for (int i = 0; i < dsPhong.size(); i++) {
        if (dsPhong[i]->getSoPhong() == so) {
            return dsPhong[i];
        }
    }

    return NULL;
}

// HIEN THI DANH SACH
void QuanLyPhong::hienThiDanhSach() {
    if (dsPhong.empty()) {
        cout << "Danh sach phong trong!";
        return;
    }

    for (int i = 0; i < dsPhong.size(); i++) {
        cout << "\n===== PHONG " << i + 1 << " =====";
        dsPhong[i]->hienThiThongTin();
        cout << endl;
    }
}

QuanLyPhong::~QuanLyPhong() {
    for (int i = 0; i < dsPhong.size(); i++) {
        delete dsPhong[i];
    }
}
