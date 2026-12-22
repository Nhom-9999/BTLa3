
#include "PhongFactory.h"

// TAO PHONG THEO LOAI
PhongTro* PhongFactory::taoPhong(int loai, string so, double dt,
                                  double gia, string tt) {
    switch (loai) {
        case 1:
            return new PhongThuong(so, dt, gia, tt);

        case 2:
            return new PhongGacLung(so, dt, gia, tt);

        case 3:
            return new PhongKhepKin(so, dt, gia, tt);

        default:
            return NULL;
    }
}
