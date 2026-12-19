#ifndef QUAN_LY_PHONG_TRO_H
#define QUAN_LY_PHONG_TRO_H

#include <string>
#include <vector>

class NguoiThue {
private:
    int cccd;
    std::string ten;
    int sdt;

public:
    NguoiThue();
    NguoiThue(int cccd, std::string ten, int sdt);

    void nhap();
    void xuat() const;

    // Cac ham getter
    std::string getTen() const;
    int getCCCD() const;
    int getSDT() const;

    // Cac ham setter
    void setTen(std::string tenMoi);
    void setSDT(int sdtMoi);
};

class HopDongThue {
private:
    std::string maHD;
    std::string maPhong;
    std::string ngayBatDau;
    std::string ngayKetThuc;
    double giaThue;
    int soNguoiToiDa;
    bool dangHieuLuc;
    std::vector<NguoiThue> dsNguoiO;

public:
    HopDongThue();

    bool taoHopDong(const std::vector<NguoiThue>& dsNguoiThueHeThong);
    void themNguoiOGhep(const NguoiThue& nt);
    void traPhong(const std::string& ngayTra);
    void kiemTraTrangThai() const;
    void xuat() const;

    std::string getMaHD() const;
    std::string getMaPhong() const;
    bool isDangHieuLuc() const;
};

// Cac ham ho tro
int timNguoiThueTheoCCCD(const std::vector<NguoiThue>& ds, int cccd);
int timHopDong(const std::vector<HopDongThue>& ds, const std::string& ma);

#endif
