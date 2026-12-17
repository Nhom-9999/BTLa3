#pragma once
#include <string>
#include "Dulieu.h"

class menu{
    public:
    explicit menu(std::string tep = "dulieu.txt");
    void chay();
private:
khodulieu kho;
std::string tepdulieu;

void hienthi() const;
void themphong();
void themnguoithue();
void laphopdong();
void nhapchiso();
void taohoadon();
void thutien();
void danhsachphongno() const;
void thongkethu() const;
void luu() const;
};