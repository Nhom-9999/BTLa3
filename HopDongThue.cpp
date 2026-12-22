#include "HopDongThue.h"
#include <iomanip>
#include <iostream>
using namespace std;

HopDongThue::HopDongThue() : giaThue(0), soNguoiToiDa(1), dangHieuLuc(true) {}

HopDongThue::HopDongThue(string maHD, string maPhong, string ngayBatDau,
                         string ngayKetThuc, double giaThue, int soNguoiToiDa)
    : maHD(maHD), maPhong(maPhong), ngayBatDau(ngayBatDau), ngayKetThuc(ngayKetThuc),
      giaThue(giaThue), soNguoiToiDa(soNguoiToiDa <= 0 ? 1 : soNguoiToiDa), dangHieuLuc(true) {}

string HopDongThue::themNguoiOGhep(const NguoiThue& nt) {
    if (!dangHieuLuc) return "Hop dong da ket thuc, khong the them nguoi.";
    if ((int)dsNguoiO.size() >= soNguoiToiDa)
        return "Phong da du so nguoi toi da (" + to_string(soNguoiToiDa) + " nguoi).";
    for (size_t i = 0; i < dsNguoiO.size(); i++)
        if (dsNguoiO[i].getCCCD() == nt.getCCCD()) return "Nguoi thue nay da co trong hop dong.";
    dsNguoiO.push_back(nt);
    return "";
}

string HopDongThue::traPhong(const string& ngayTra) {
    if (!dangHieuLuc) return "Hop dong nay da duoc tra phong truoc do.";
    ngayKetThuc = ngayTra;
    dangHieuLuc = false;
    return "";
}

void HopDongThue::kiemTraTrangThai() const {
    cout << "Ma HD: " << maHD << " | Phong: " << maPhong << endl;
    cout << "  Trang thai: " << (dangHieuLuc ? "DANG THUE (Hieu luc)" : "DA TRA PHONG (Het hieu luc)") << endl;
    cout << "  So nguoi o ghep: " << dsNguoiO.size() << " / " << soNguoiToiDa;
    if (dangHieuLuc && (int)dsNguoiO.size() < soNguoiToiDa)
        cout << " (Con trong " << (soNguoiToiDa - (int)dsNguoiO.size()) << " cho)";
    else if (dangHieuLuc)
        cout << " (Da du nguoi)";
    cout << endl;
}

void HopDongThue::xuat() const {
    cout << "------------------------------------------------------------\n";
    cout << "Ma HD: " << maHD << " | Phong: " << maPhong
         << " | Gia: " << fixed << setprecision(0) << giaThue << " VND\n";
    cout << "Thoi han: " << ngayBatDau << " -> " << ngayKetThuc << endl;
    cout << "Trang thai: " << (dangHieuLuc ? "DANG THUE" : "DA TRA PHONG")
         << " | So nguoi: " << dsNguoiO.size() << "/" << soNguoiToiDa << endl;
    cout << "Danh sach nguoi o:\n";
    for (size_t i = 0; i < dsNguoiO.size(); i++)
        cout << "  - " << dsNguoiO[i].getTen()
             << " | CCCD: " << dsNguoiO[i].getCCCD()
             << " | SDT: " << dsNguoiO[i].getSDT() << endl;
}

string HopDongThue::getMaHD() const { return maHD; }
string HopDongThue::getMaPhong() const { return maPhong; }
string HopDongThue::getNgayBatDau() const { return ngayBatDau; }
string HopDongThue::getNgayKetThuc() const { return ngayKetThuc; }
double HopDongThue::getGiaThue() const { return giaThue; }
int HopDongThue::getSoNguoiToiDa() const { return soNguoiToiDa; }
bool HopDongThue::isDangHieuLuc() const { return dangHieuLuc; }
const vector<NguoiThue>& HopDongThue::getDsNguoiO() const { return dsNguoiO; }
