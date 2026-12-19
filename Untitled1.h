
#ifndef UNTITLED1_H
#define UNTITLED1_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// PHONG TRO 

class PhongTro {
public:
    string MaPhong;
    long long TienPhong;
    int SoDien;
    int SoNuoc;

    PhongTro(string ma, long long tien, int dien, int nuoc);
};

// KHOAN THU 

class KhoanThu {
public:
    virtual long long TinhTien(
        const PhongTro& p, int SoNguoi) const = 0;

    virtual ~KhoanThu();
};

// Tien nuoc theo khoi
class TienNuocTheoKhoi : public KhoanThu {
public:
    long long TinhTien(
        const PhongTro& p, int SoNguoi) const;
};

// Tien nuoc theo dau nguoi
class TienNuocTheoNguoi : public KhoanThu {
public:
    long long TinhTien(
        const PhongTro& p, int SoNguoi) const;
};

// PHAN BO 
struct PhanBo {
    string MaNguoi;
    long long TienPhaiTra;
};

// HOA DON 
class HoaDon {
public:
    string MaPhong;
    string thang;
    long long TongTien;
    vector<PhanBo> dsPhanBo;
    bool DaThanhToan;

    HoaDon();
};

// HOA DON THANG

class HoaDonThang {
protected:
    vector<HoaDon> dsHoaDon;

    virtual KhoanThu* TaoKhoanNuoc() const = 0;

public:
    void lap(
        const PhongTro& p,
        const vector<string>& dsNguoi,
        string thang
    );

    void DanhSachPhongNo() const;

    void ThanhToan(string MaPhong, string thang);

    void ThongKeDoanhThu(string thang) const;

    virtual ~HoaDonThang();
};

// HOA DON THEO KHOI 

class HoaDonTheoKhoi : public HoaDonThang {
protected:
    KhoanThu* TaoKhoanNuoc() const;
};

// HOA DON THEO DAU NGUOI 

class HoaDonTheoNguoi : public HoaDonThang {
protected:
    KhoanThu* TaoKhoanNuoc() const;
};

#endif

