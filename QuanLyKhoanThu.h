#ifndef QUANLYKHOANTHU_H
#define QUANLYKHOANTHU_H

#include <iostream>
#include <vector>
#include "KhoanThu.h"
using namespace std;

// QUAN LY KHOAN THU (giu cac khoan thu cua MOT hoa don)
class QuanLyKhoanThu {
private:
    vector<KhoanThu*> dsKhoanThu;

public:
    QuanLyKhoanThu() {}
    QuanLyKhoanThu(const QuanLyKhoanThu&) = delete;            // giu con tro tho, cam sao chep
    QuanLyKhoanThu& operator=(const QuanLyKhoanThu&) = delete;

    bool ThemKhoanThu(KhoanThu* k);                  // false neu khong hop le (k bi huy)
    const vector<KhoanThu*>& getDsKhoanThu() const;  // de Menu doi sang HoaDonThang
    void hienThiDanhSach();
    double tinhTongTien();

    ~QuanLyKhoanThu();
};

#endif
