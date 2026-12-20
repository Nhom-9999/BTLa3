#ifndef QUANLYKHOANTHU_H
#define QUANLYKHOANTHU_H

#include<iostream>
#include<vector>
#include "KhoanThu.h"

using namespace std;

// 7. QUAN LY KHOAN THU
class QuanLyKhoanThu {
private:
    vector<KhoanThu*> dsKhoanThu;

public:
    void ThemKhoanThu(KhoanThu* k);
    void hienThiDanhSach();
    double tinhTongTien();

    ~QuanLyKhoanThu();
};

#endif
