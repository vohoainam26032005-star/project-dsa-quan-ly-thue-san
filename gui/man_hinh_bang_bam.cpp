// man_hinh_bang_bam.cpp - Man hinh 3: bang bam khach hang. Phien C - Nam (tuan 7).
//
// Cot trai la mang bucket, moi bucket keo theo mot chuoi (chaining).
// To do: bucket va khach vua duoc lenh dung toi.
#include "do_hoa.h"

#include <graphics.h>
#include <cstdio>

void veManHinhBangBam(const TrangThaiVe& tt, int top, int bottom) {
    int trang = COLOR(255, 255, 255);
    chu(40, top + 14, "Bang bam khach hang (chaining) - khoa la SDT", MAU_CHU, 22);
    if (tt.soBucket == 0) {
        chu(40, top + 60, "Chua co bang bam", MAU_CANH_BAO, 16);
        return;
    }

    // ---- thong so va thanh load factor
    char buf[160];
    double tai = (double)tt.soKhach / tt.soBucket;
    std::sprintf(buf, "%d khach / %d bucket   ->   load factor = %.2f", tt.soKhach, tt.soBucket, tai);
    chu(40, top + 46, buf, MAU_CHU_PHU, 16);
    int bx = 470, bw = 240, by = top + 52;
    hop(bx, by, bx + bw, by + 14, COLOR(233, 236, 239), MAU_VIEN);
    setfillstyle(SOLID_FILL, tai > 0.75 ? MAU_LOI : MAU_OK);
    int w = (int)(bw * (tai > 1 ? 1 : tai));
    if (w > 1) bar(bx + 1, by + 1, bx + w, by + 14);
    setcolor(MAU_LOI);
    setlinestyle(SOLID_LINE, 0, 2);
    line(bx + bw * 3 / 4, by - 5, bx + bw * 3 / 4, by + 19);
    setlinestyle(SOLID_LINE, 0, 1);
    chu(bx + bw + 14, top + 46, "vuot 0.75 thi rehash   |   trong ngoac: so phieu", MAU_CHU_PHU, 15);

    // ---- bucket nao vua dung
    int bucketVua = -1;
    for (int i = 0; i < tt.soKhachVe; i++)
        if (!tt.sdtVuaDung.empty() && tt.khach[i].sdt == tt.sdtVuaDung) {
            bucketVua = tt.khach[i].bucket;
            std::sprintf(buf, " %% %d = %d  ->  vi tri %d trong chuoi", tt.soBucket, bucketVua, tt.khach[i].viTri + 1);
            chu(40, top + 70, "hash(" + tt.sdtVuaDung + ")" + buf, MAU_NOI_BAT, 16);
        }

    // ---- cac bucket: 1 cot, nhieu hon 17 bucket thi chia 2 cot
    int soCot = tt.soBucket > 17 ? 2 : 1;
    int moiCot = (tt.soBucket + soCot - 1) / soCot;
    int y0 = top + 102, cao = (bottom - 8 - y0) / moiCot;
    if (cao > 52) cao = 52;
    int rongCot = (RONG_CUA_SO - 80) / soCot;
    int rongChiSo = 54, rongO = soCot == 1 ? 260 : 150, khe = 30;
    int toiDa = (rongCot - rongChiSo) / (rongO + khe);
    int co = cao >= 34 ? 15 : (cao >= 24 ? 13 : 10);
    int dem = cao >= 34 ? 4 : 2;                     // khoang ho giua 2 hang

    for (int b = 0; b < tt.soBucket; b++) {
        int x = 40 + (b / moiCot) * rongCot, y = y0 + (b % moiCot) * cao;
        int ya = y + dem, yb = y + cao - dem, yg = (ya + yb) / 2, yc = yg - co * 13 / 20;
        bool noi = b == bucketVua;
        int nen = noi ? MAU_NOI_BAT : COLOR(219, 234, 254);
        hop(x, y, x + rongChiSo, y + cao, nen, noi ? MAU_NOI_BAT : MAU_NHAN);
        std::sprintf(buf, "%d", b);
        chuGiua(x + rongChiSo / 2, yc, buf, noi ? trang : MAU_CHU, co, nen);

        int soTrongChuoi = 0;
        for (int i = 0; i < tt.soKhachVe; i++) {
            const KhachVe& k = tt.khach[i];
            if (k.bucket != b) continue;
            soTrongChuoi++;
            if (k.viTri >= toiDa) continue;
            int xo = x + rongChiSo + khe + k.viTri * (rongO + khe);
            bool vua = k.sdt == tt.sdtVuaDung;
            int nenO = vua ? MAU_NEN_NOI_BAT : trang;
            muiTen(xo - khe + 2, yg, xo - 2, yg, noi ? MAU_NOI_BAT : MAU_CHU_PHU);
            hop(xo, ya, xo + rongO, yb, nenO, MAU_VIEN);
            std::sprintf(buf, "%s (%d)", k.sdt.c_str(), k.soLuot);
            chu(xo + 8, yc, buf, MAU_CHU, co, nenO);
            if (soCot == 1) chu(xo + 14 + rongChu(buf, co), yc, k.ten, MAU_CHU_PHU, co, nenO);
            if (vua) vienNoiBat(xo, ya, xo + rongO, yb);
        }
        if (soTrongChuoi == 0) chu(x + rongChiSo + 10, yc, "NULL", MAU_CHU_PHU, co > 13 ? 13 : co);
        if (soTrongChuoi > toiDa) {
            std::sprintf(buf, "+%d", soTrongChuoi - toiDa);
            chu(x + rongChiSo + toiDa * (rongO + khe) + 4, yc, buf, MAU_CHU_PHU, co);
        }
    }
}
