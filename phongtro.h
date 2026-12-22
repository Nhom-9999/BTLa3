
#ifndef PHONGTRO_H
#define PHONGTRO_H

#include<iostream>
#include<string>
using namespace std;

// 1. LOP CHA TRUU TUONG
class PhongTro {
protected:
    string SoPhong;
    double DienTich;
    double GiaThue;
    string TrangThai;

public:
    PhongTro(string so, double dt, double gia, string tt);

    string getSoPhong() const;
    double getDienTich() const;
    double getGiaThue() const;
    string getTrangThai() const;

    void setDienTich(double dt);
    void setGiaThue(double gia);
    void setTrangThai(string tt);

    void hienThiThongTinChung() const;

    virtual void hienThiThongTin() const = 0;

    virtual ~PhongTro();
};

// 2. LOP PHONG THUONG
class PhongThuong : public PhongTro {
public:
    PhongThuong(string so, double dt, double gia, string tt);

    void hienThiThongTin() const override;
};

// 3. LOP PHONG GAC LUNG
class PhongGacLung : public PhongThuong {
public:
    PhongGacLung(string so, double dt, double gia, string tt);

    void hienThiThongTin() const override;
};

// 4. LOP PHONG KHEP KIN
class PhongKhepKin : public PhongGacLung {
public:
    PhongKhepKin(string so, double dt, double gia, string tt);

    void hienThiThongTin() const override;
};

#endif
