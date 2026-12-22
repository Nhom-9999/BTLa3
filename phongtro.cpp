
#include "PhongTro.h"

// CONSTRUCTOR
PhongTro::PhongTro(string so, double dt, double gia, string tt) {
    SoPhong = so;
    DienTich = dt;
    GiaThue = gia;
    TrangThai = tt;
}

// GETTER
string PhongTro::getSoPhong() const {
    return SoPhong;
}

double PhongTro::getDienTich() const {
    return DienTich;
}

double PhongTro::getGiaThue() const {
    return GiaThue;
}

string PhongTro::getTrangThai() const {
    return TrangThai;
}

// SETTER
void PhongTro::setDienTich(double dt) {
    DienTich = dt;
}

void PhongTro::setGiaThue(double gia) {
    GiaThue = gia;
}

void PhongTro::setTrangThai(string tt) {
    TrangThai = tt;
}

// HIEN THI THONG TIN CHUNG
void PhongTro::hienThiThongTinChung() const {
    cout << "\nSo phong: " << SoPhong;
    cout << "\nDien tich: " << DienTich;
    cout << "\nGia thue: " << (long long)GiaThue;
    cout << "\nTrang thai: " << TrangThai;
}

// DESTRUCTOR
PhongTro::~PhongTro() {}

// PHONG THUONG
PhongThuong::PhongThuong(string so, double dt, double gia, string tt)
    : PhongTro(so, dt, gia, tt) {}

void PhongThuong::hienThiThongTin() const {
    cout << "\nLoai phong: Phong thuong";
    hienThiThongTinChung();
}

// PHONG GAC LUNG
PhongGacLung::PhongGacLung(string so, double dt, double gia, string tt)
    : PhongThuong(so, dt, gia, tt) {}

void PhongGacLung::hienThiThongTin() const {
    cout << "\nLoai phong: Phong gac lung";
    hienThiThongTinChung();
}

// PHONG KHEP KIN
PhongKhepKin::PhongKhepKin(string so, double dt, double gia, string tt)
    : PhongGacLung(so, dt, gia, tt) {}

void PhongKhepKin::hienThiThongTin() const {
    cout << "\nLoai phong: Phong khep kin";
    hienThiThongTinChung();
}
