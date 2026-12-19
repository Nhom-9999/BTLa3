
#ifndef PHONGFACTORY_H
#define PHONGFACTORY_H

#include "PhongTro.h"

class PhongFactory {
public:
    static PhongTro* taoPhong(int loai, string so, double dt,
                              double gia, string tt);
};

#endif
