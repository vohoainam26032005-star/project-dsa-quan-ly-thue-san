// bang_gia.h - Bang gia theo khung gio va loai khach. Vu.
//
//   data/bang_gia.csv:  Tu,Den,GiaThuong,GiaHSSV
//                       05:00,16:00,80000,60000
//                       16:00,23:00,120000,100000
// Cac khung gio noi tiep nhau: gio mo cua la dau khung thu nhat, gio dong cua la cuoi khung cuoi cung.
#ifndef BANG_GIA_H
#define BANG_GIA_H

#include "../include/kieu_nghiep_vu.h"
#include "../ds/DynamicArray.h"
#include "csv.h"

class BangGia {
    DynamicArray<KhungGia> khung;           // tang dan theo gio
public:
    // Tra ve false neu khong mo duoc file, gia sai, hoac cac khung gio khong noi tiep nhau.
    bool nap(const char* tenFile) {
        khung.clear();
        std::ifstream f(tenFile);
        if (!f) return false;
        std::string dong, cot[4];
        int soDong = 0;
        docDong(f, dong, soDong);           // bo dong tieu de
        while (docDong(f, dong, soDong)) {
            tachCot(dong, cot, 4);
            KhungGia k;
            k.tu = docGio(cot[0]);
            k.den = docGio(cot[1]);
            k.giaThuong = std::atoi(cot[2].c_str());
            k.giaHSSV = std::atoi(cot[3].c_str());
            bool noiTiep = khung.isEmpty() || khung[khung.getLen() - 1].den == k.tu;
            if (k.tu < 0 || k.den <= k.tu || k.giaThuong <= 0 || k.giaHSSV <= 0 || !noiTiep) {
                khung.clear();
                return false;
            }
            khung.addLast(k);
        }
        return !khung.isEmpty();
    }

    int getLen() const { return khung.getLen(); }
    const KhungGia& operator[](int i) const { return khung[i]; }

    int gioMo() const { return khung.isEmpty() ? 0 : khung[0].tu; }
    int gioDong() const { return khung.isEmpty() ? 0 : khung[khung.getLen() - 1].den; }

    // Cat khoang [batDau, ketThuc) theo tung khung gio roi cong tien tung phan.
    // Vd khach thuong 15:00-17:00 = 1 gio x 80000 + 1 gio x 120000 = 200000
    double tinhTien(int batDau, int ketThuc, bool hssv) const {
        double tien = 0;
        for (int i = 0; i < khung.getLen(); i++) {
            int tu = batDau > khung[i].tu ? batDau : khung[i].tu;
            int den = ketThuc < khung[i].den ? ketThuc : khung[i].den;
            int gia = hssv ? khung[i].giaHSSV : khung[i].giaThuong;
            if (tu < den) tien += (double)gia * (den - tu) / 60;
        }
        return tien;
    }
};

#endif
