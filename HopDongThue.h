#ifndef HOPDONGTHUE_H
#define HOPDONGTHUE_H

#include <string>
#include <vector>
#include "NguoiThue.h"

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
    HopDongThue(std::string maHD, std::string maPhong, std::string ngayBatDau,
                std::string ngayKetThuc, double giaThue, int soNguoiToiDa);

    // Tra ve "" neu thanh cong, nguoc lai tra ve noi dung loi
    std::string themNguoiOGhep(const NguoiThue& nt);
    std::string traPhong(const std::string& ngayTra);

    void kiemTraTrangThai() const;
    void xuat() const;

    std::string getMaHD() const;
    std::string getMaPhong() const;
    std::string getNgayBatDau() const;
    std::string getNgayKetThuc() const;
    double getGiaThue() const;
    int getSoNguoiToiDa() const;
    bool isDangHieuLuc() const;
    const std::vector<NguoiThue>& getDsNguoiO() const;
};

#endif
