#ifndef KHOANTHU_H
#define KHOANTHU_H

#include<iostream>
#include<string>
using namespace std;

// 1. LOP CHA TRUU TUONG
class KhoanThu {
protected:
    string TenKhoanThu;

public:
    // Constructor
    KhoanThu(string ten);

    // Getter
    string getTenKhoanThu() const;

    // Ham thuan ao
    virtual double tinhTien() const = 0;

    // Hien thi thong tin chung
    void hienThiThongTinChung() const;

    // Hien thi thong tin
    virtual void hienThiThongTin() const;

    // Destructor ao
    virtual ~KhoanThu();
};


// 2. LOP TIEN PHONG
class TienPhong : public KhoanThu {
private:
    double GiaThue;

public:
    TienPhong(double gia);

    double tinhTien() const override;
};


// 3. LOP TIEN DIEN
class TienDien : public KhoanThu {
private:
    double ChiSoCu;
    double ChiSoMoi;
    double DonGia;

public:
    TienDien(double cu, double moi, double gia);

    double tinhTien() const override;
};


// 4. LOP TIEN NUOC
class TienNuoc : public KhoanThu {
private:
    double SoKhoiNuoc;
    double DonGia;

public:
    TienNuoc(double khoi, double gia);

    double tinhTien() const override;
};


// 5. LOP TIEN NUOC THEO DAU NGUOI
class TienNuocTheoDauNguoi : public TienNuoc {
private:
    int SoNguoi;
    double TienMoiNguoi;

public:
    TienNuocTheoDauNguoi(int nguoi, double tien);

    double tinhTien() const override;
};


// 6. LOP TIEN DICH VU
class TienDichVu : public KhoanThu {
private:
    double SoTienDichVu;

public:
    TienDichVu(double tien);

    double tinhTien() const override;
};

#endif
