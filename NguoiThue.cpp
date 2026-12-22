#include "NguoiThue.h"
#include <iomanip>
#include <iostream>
using namespace std;

NguoiThue::NguoiThue() {}

NguoiThue::NguoiThue(string cccd, string ten, string sdt)
    : cccd(cccd), ten(ten), sdt(sdt) {}

void NguoiThue::xuat() const {
    cout << left << setw(20) << ten
         << setw(16) << cccd
         << setw(14) << sdt << endl;
}

string NguoiThue::getTen() const { return ten; }
string NguoiThue::getCCCD() const { return cccd; }
string NguoiThue::getSDT() const { return sdt; }

void NguoiThue::setTen(string tenMoi) { ten = tenMoi; }
void NguoiThue::setSDT(string sdtMoi) { sdt = sdtMoi; }
