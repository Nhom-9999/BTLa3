
#ifndef HOADONTHANG_H
#define HOADONTHANG_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Luu thong tin tung khoan thu da duoc tinh tien
struct KhoanThuHoaDon {
    string TenKhoanThu;
    long long SoTien;
};

// Luu tien phai tra cua tung nguoi
struct PhanBoTien {
    string MaNguoi;
    long long TienPhaiTra;
};

// HOA DON
class HoaDon {
public:
    string MaPhong;
    string Thang;

    vector<KhoanThuHoaDon> DsKhoanThu;
    vector<PhanBoTien> DsPhanBo;

    long long TongTien;
    bool DaThanhToan;

    HoaDon();
};

// HOA DON THANG 

class HoaDonThang {
protected:
    vector<HoaDon> DsHoaDon;

    // Cac buoc xu ly trong Template Method
    virtual long long TinhTongTien(
        const vector<KhoanThuHoaDon>& dsKhoanThu) const;

    virtual void ChiaTien(
        HoaDon& hd,
        const vector<string>& dsNguoi) const;

public:
    // Ham lap hoa don theo Template Method
    void lap(
        string MaPhong,
        string thang,
        const vector<KhoanThuHoaDon>& dsKhoanThu,
        const vector<string>& dsNguoi
    );

    // Danh sach phong chua thanh toan
    void DanhSachPhongNo() const;

    // Thanh toan hoa don
    void ThanhToan(string MaPhong, string thang);

    // Thong ke doanh thu theo thang
    void ThongKeDoanhThu(string thang) const;

    // Hien thi chi tiet hoa don
    void HienThiHoaDon(string MaPhong, string thang) const;

    virtual ~HoaDonThang();
};

#endif

