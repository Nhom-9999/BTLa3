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
    // Constructor
    PhongTro(string so, double dt, double gia, string tt) {
        SoPhong = so;
        DienTich = dt;
        GiaThue = gia;
        TrangThai = tt;
    }

    // Getter
    string getSoPhong() const {
        return SoPhong;
    }

    double getDienTich() const {
        return DienTich;
    }

    double getGiaThue() const {
        return GiaThue;
    }

    string getTrangThai() const {
        return TrangThai;
    }

    // Setter
    void setDienTich(double dt) {
        DienTich = dt;
    }

    void setGiaThue(double gia) {
        GiaThue = gia;
    }

    void setTrangThai(string tt) {
        TrangThai = tt;
    }

    // Hien thi thong tin chung
    void hienThiThongTinChung() const {
        cout << "\nSo phong: " << SoPhong;
        cout << "\nDien tich: " << DienTich;
        cout << "\nGia thue: " << GiaThue;
        cout << "\nTrang thai: " << TrangThai;
    }

    // Ham thuan ao
    virtual void hienThiThongTin() const = 0;

    // Destructor ao
    virtual ~PhongTro() {}
};


// 2. LOP PHONG THUONG
class PhongThuong : public PhongTro {
public:
    PhongThuong(string ma, double dt, double gia, string tt)
        : PhongTro(ma, dt, gia, tt) {}

    void hienThiThongTin() const override {
        cout << "\nLoai phong: Phong thuong";
        hienThiThongTinChung();
    }
};


// 3. LOP PHONG GAC LUNG
class PhongGacLung : public PhongTro {
public:
    PhongGacLung(string ma, double dt, double gia, string tt)
        : PhongTro(ma, dt, gia, tt) {}

    void hienThiThongTin() const override {
        cout << "\nLoai phong: Phong gac lung";
        hienThiThongTinChung();
    }
};


// 4. LOP PHONG KHEP KIN
class PhongKhepKin : public PhongTro {
public:
    PhongKhepKin(string ma, double dt, double gia, string tt)
        : PhongTro(ma, dt, gia, tt) {}

    void hienThiThongTin() const override {
        cout << "\nLoai phong: Phong khep kin";
        hienThiThongTinChung();
    }
};


