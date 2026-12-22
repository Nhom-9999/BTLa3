#include "KhoanThu.h"

// 1. LOP CHA TRUU TUONG

// Constructor
KhoanThu::KhoanThu(string ten) {
    TenKhoanThu = ten;
}

// Getter
string KhoanThu::getTenKhoanThu() const {
    return TenKhoanThu;
}

// Hien thi thong tin chung
void KhoanThu::hienThiThongTinChung() const {
    cout << "\nTen khoan thu: " << TenKhoanThu;
    cout << "\nSo tien: " << tinhTien();
}

// Hien thi thong tin
void KhoanThu::hienThiThongTin() const {
    hienThiThongTinChung();
}

// Destructor ao
KhoanThu::~KhoanThu() {}


// 2. LOP TIEN PHONG

TienPhong::TienPhong(double gia)
    : KhoanThu("Tien phong") {
    GiaThue = gia;
}

double TienPhong::tinhTien() const {
    return GiaThue;
}


// 3. LOP TIEN DIEN

TienDien::TienDien(double cu, double moi, double gia)
    : KhoanThu("Tien dien") {
    ChiSoCu = cu;
    ChiSoMoi = moi;
    DonGia = gia;
}

double TienDien::tinhTien() const {
    return (ChiSoMoi - ChiSoCu) * DonGia;
}


// 4. LOP TIEN NUOC

TienNuoc::TienNuoc(double khoi, double gia)
    : KhoanThu("Tien nuoc") {
    SoKhoiNuoc = khoi;
    DonGia = gia;
}

double TienNuoc::tinhTien() const {
    return SoKhoiNuoc * DonGia;
}


// 5. LOP TIEN NUOC THEO DAU NGUOI

TienNuocTheoDauNguoi::TienNuocTheoDauNguoi(int nguoi, double tien)
    : TienNuoc(nguoi, tien) {                      
    TenKhoanThu = "Tien nuoc theo dau nguoi";      
    SoNguoi = nguoi;
    TienMoiNguoi = tien;
}
double TienNuocTheoDauNguoi::tinhTien() const {
    return SoNguoi * TienMoiNguoi;
}


// 6. LOP TIEN DICH VU

TienDichVu::TienDichVu(double tien)
    : KhoanThu("Tien dich vu") {
    SoTienDichVu = tien;
}

double TienDichVu::tinhTien() const {
    return SoTienDichVu;
}
