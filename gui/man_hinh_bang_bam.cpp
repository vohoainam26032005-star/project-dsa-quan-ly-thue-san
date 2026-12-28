// man_hinh_bang_bam.cpp - Man hinh 3: bang bam khach hang. Nam.
//
// Hang o vuong nam ngang la mang bucket, moi bucket tha xuong mot chuoi khach (chaining).
// Mau cam: bucket va khach vua duoc lenh dung toi.
#include "do_hoa.h"

#include <graphics.h>
#include <cstdio>

void veManHinhBangBam(const TrangThaiVe& tt) {
    int y = DAU_VUNG + 10;
    chu(LE, y, "Bảng băm", CHU, 40, true);
    if (tt.soBucket == 0) return;

    // ---- he so tai: thanh day dan, vach do la nguong rehash
    double tai = (double)tt.soKhach / tt.soBucket;
    char buf[48];
    std::sprintf(buf, "%d khách / %d bucket = %.2f", tt.soKhach, tt.soBucket, tai);
    for (int i = 0; buf[i] != '\0'; i++) if (buf[i] == '.') buf[i] = ',';           // so thap phan kieu Viet Nam
    int bw = 260, bx = RONG - LE - bw, by = y + 24;
    chuPhai(bx - 18, y + 14, buf, CHU, 25);
    hopBo(bx, by, bx + bw, by + 16, 8, COLOR(222, 228, 224));
    if (tai > 0) hopBo(bx, by, bx + 16 + (int)((bw - 16) * tai), by + 16, 8, SAN_TRONG);
    int xn = bx + 8 + (bw - 16) * 3 / 4;
    doan(xn, by - 7, xn, by + 22, LOI, 3);
    chuGiua(xn, by - 27, "0,75", LOI, 18, true);

    // ---- khach vua dung toi va cach tinh bucket
    const KhachVe* vua = tt.sdtVuaDung == "" ? NULL : timKhach(tt, tt.sdtVuaDung);
    if (vua != NULL) {
        std::string s = "hash(" + vua->sdt + ") = " + so(vua->bucket);
        int x = LE + rongChu("Bảng băm", 40, true) + 36, w = rongChu(s, 26, true) + 36;
        hopBo(x, y + 4, x + w, y + 46, 21, NHAN_NHAT);
        chu(x + 18, y + 12, s, CHO, 26, true);
    }

    // ---- cac bucket: ve nhieu nhat 80, moi hang 40
    int soVe = tt.soBucket < 80 ? tt.soBucket : 80, soHang = soVe > 40 ? 2 : 1;
    int moiHang = (soVe + soHang - 1) / soHang;
    int o = (RONG - 2 * LE) / moiHang;
    if (o > 170) o = 170;
    bool daydu = o >= 70;                                       // du cho de ghi ten khach
    int xDau = (RONG - o * moiHang) / 2, yDau = DAU_VUNG + 100;
    int caoHang = (CUOI_VUNG - yDau) / soHang;
    int caoBucket = daydu ? 44 : 26, r = daydu ? 25 : o / 2 - 3;
    int buoc = daydu ? 142 : 2 * r + 14;                        // khoang cach 2 khach trong chuoi
    int toiDa = (caoHang - caoBucket - 20) / buoc;
    if (r > 25) r = 25;
    int dau = vua != NULL ? vua->bucket / 80 * 80 : 0;          // bang lon: chon nhom 80 bucket co khach vua dung
    for (int b = dau; b < dau + soVe && b < tt.soBucket; b++) {
        int x = xDau + (b - dau) % moiHang * o, ya = yDau + (b - dau) / moiHang * caoHang, xg = x + o / 2;
        bool noi = vua != NULL && vua->bucket == b;
        hopBo(x + 2, ya, x + o - 2, ya + caoBucket, daydu ? 8 : 4, noi ? NHAN : CHINH);
        chuGiua(xg, ya + (daydu ? 9 : 5), so(b), TRANG, daydu ? 26 : (b > 999 ? 13 : 16), true);

        int dem = 0;
        for (int i = 0; i < tt.soKhachVe; i++) {
            const KhachVe& k = tt.khach[i];
            if (k.bucket != b) continue;
            dem++;
            if (k.viTri >= toiDa) continue;
            int yk = ya + caoBucket + k.viTri * buoc;           // dau mui ten
            bool chon = vua != NULL && k.sdt == vua->sdt;
            if (daydu) {
                muiTen(xg, yk + 3, xg, yk + 26, chon ? NHAN : CHU_PHU);
                int yt = yk + 28;
                hopBo(x + 2, yt, x + o - 2, yt + 110, 10, TRANG, chon ? NHAN : VIEN, chon ? 3 : 1);
                veKhach(xg, yt + 33, r, k.sdt, k.ten);
                chuGiua(xg, yt + 61, tenNgan(k.ten, k.sdt), CHU, 21, true);
                if (k.hssv) veNhanHSSV(xg, yt + 85, true);
                else chuGiua(xg, yt + 83, k.ten == "" ? "khách mới" : ".." + k.sdt.substr(k.sdt.length() - 4), CHU_PHU, 17);
                if (k.soLuot > 0) {                             // so phieu dang dat
                    tron(xg + 24, yt + 14, 11, NHAN, TRANG, 1);
                    chuGiua(xg + 24, yt + 5, so(k.soLuot), TRANG, 17, true);
                }
            }
            else {
                doan(xg, yk + 2, xg, yk + 12, chon ? NHAN : CHU_PHU, 2);
                if (chon) tron(xg, yk + 12 + r, r + 3, NHAN);
                veKhach(xg, yk + 12 + r, r, k.sdt, k.ten);
            }
        }
        if (dem == 0) chuGiua(xg, ya + caoBucket + 8, "–", CHU_PHU, 20);
        if (dem > toiDa) chuGiua(xg, ya + caoHang - 20, "+" + so(dem - toiDa), CHU_PHU, 16);
    }
}
