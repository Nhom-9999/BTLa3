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

// HOA DON: thuoc tinh private, chi thay doi qua cac ham ben duoi
class HoaDon {
private:
    string MaPhong;
    string Thang;

    vector<KhoanThuHoaDon> DsKhoanThu;
    vector<PhanBoTien> DsPhanBo;

    long long TongTien;
    bool DaThanhToan;

public:
    HoaDon();
    HoaDon(string maPhong, string thang);

    // Getter
    string getMaPhong() const;
    string getThang() const;
    const vector<KhoanThuHoaDon>& getDsKhoanThu() const;
    const vector<PhanBoTien>& getDsPhanBo() const;
    long long getTongTien() const;
    bool isDaThanhToan() const;

    // Thao tac tren hoa don
    void themKhoanThu(const KhoanThuHoaDon& kt);
    void themPhanBo(const PhanBoTien& pb);
    void setTongTien(long long tong);   // khong nhan so am
    bool thanhToan();                   // false neu hoa don da thanh toan truoc do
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
    bool lap(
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

    // Truy cap de luu/tai du lieu (KhoDuLieu)
    const vector<HoaDon>& getDsHoaDon() const { return DsHoaDon; }
    void themHoaDon(const HoaDon& hd) { DsHoaDon.push_back(hd); }

    virtual ~HoaDonThang();
};

#endif