#ifndef HOPDONGTHUE_H
#define HOPDONGTHUE_H

#include <string>
#include <vector>
#include "NguoiThue.h"
#include "Ngay.h"

class HopDongThue {
private:
    std::string maHD;
    std::string maPhong;
    Ngay ngayBatDau;
    Ngay ngayKetThuc;
    double giaThue;
    int soNguoiToiDa;
    bool dangHieuLuc;
    std::vector<NguoiThue> dsNguoiO;

public:
    HopDongThue();
    HopDongThue(std::string maHD, std::string maPhong, Ngay ngayBatDau,
                Ngay ngayKetThuc, double giaThue, int soNguoiToiDa);

    // Tra ve "" neu thanh cong, nguoc lai tra ve noi dung loi
    std::string themNguoiOGhep(const NguoiThue& nt);
    std::string traPhong(const Ngay& ngayTra);   // ngay tra khong duoc truoc ngay bat dau

    void kiemTraTrangThai() const;
    void xuat() const;

    std::string getMaHD() const;
    std::string getMaPhong() const;
    Ngay getNgayBatDau() const;
    Ngay getNgayKetThuc() const;
    int soNgayThue() const;             // ngayKetThuc - ngayBatDau (dung operator-)
    double getGiaThue() const;
    int getSoNguoiToiDa() const;
    bool isDangHieuLuc() const;
    const std::vector<NguoiThue>& getDsNguoiO() const;
};

#endif
