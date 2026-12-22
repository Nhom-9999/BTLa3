#ifndef NGUOITHUE_H
#define NGUOITHUE_H

#include <string>

class NguoiThue {
private:
    std::string cccd;   // string: CCCD 12 so va SDT bat dau bang 0 khong vua kieu int
    std::string ten;
    std::string sdt;

public:
    NguoiThue();
    NguoiThue(std::string cccd, std::string ten, std::string sdt);

    void xuat() const;

    std::string getTen() const;
    std::string getCCCD() const;
    std::string getSDT() const;

    void setTen(std::string tenMoi);
    void setSDT(std::string sdtMoi);
};

#endif
