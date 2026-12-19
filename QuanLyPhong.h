
#ifndef QUANLYPHONG_H
#define QUANLYPHONG_H

#include<iostream>
#include<string>
#include<vector>
#include "PhongTro.h"

using namespace std;

// QUAN LY PHONG
class QuanLyPhong {
private:
    vector<PhongTro*> dsPhong;

public:
    bool kiemTraSoPhong(string so);
    void ThemPhong(PhongTro* p);
    PhongTro* timKiemPhong(string so);
    void hienThiDanhSach();

    ~QuanLyPhong();
};

#endif
