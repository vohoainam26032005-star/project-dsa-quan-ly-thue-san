// man_hinh_cay.cpp - Man hinh 2: cay san BST/AVL. Phien C - Nam (tuan 7).
//
// Chuong trinh dung cay AVL; phim B de xem cay BST chen cung thu tu (de thay BST bi lech).
// Moi nut la mot san (khoa = ma san). Hoanh do = thu tu duyet trung thu tu nen
// cac canh khong bao gio cat nhau, tung do = tang cua nut.
// To do: duong di tu goc den san vua duoc lenh dung toi (duong tim kiem).
#include "do_hoa.h"

#include <graphics.h>
#include <cstdio>

void veManHinhCay(const TrangThaiVe& tt, int top, int bottom) {
    int trang = COLOR(255, 255, 255);
    const NutVe* nut = tt.xemBST ? tt.nutBST : tt.nut;
    int soNut = tt.xemBST ? tt.soNutBST : tt.soNut;
    chu(40, top + 14, tt.xemBST ? "Cay BST - cung du lieu, khong can bang (chi de so sanh)"
                                : "Cay AVL - danh sach san, khoa la ma san", MAU_CHU, 22);
    if (soNut == 0) {
        chu(40, top + 60, "Cay rong: chua nap duoc san.csv", MAU_CANH_BAO, 16);
        return;
    }

    // ---- duong tim kiem: tu nut vua dung di nguoc len goc
    bool trenDuong[VE_MAX_NUT];
    int dich = -1, maxTang = 0, soSoSanh = 0;
    for (int i = 0; i < soNut; i++) {
        trenDuong[i] = false;
        if (nut[i].tang > maxTang) maxTang = nut[i].tang;
        if (!tt.sanVuaDung.empty() && nut[i].khoa == tt.sanVuaDung) dich = i;
    }
    for (int i = dich; i >= 0 && !trenDuong[i]; i = nut[i].cha) { trenDuong[i] = true; soSoSanh++; }

    char buf[160];
    std::sprintf(buf, "So nut: %d   |   Chieu cao: %d   |   So canh moi nut: he so can bang = cao(trai) - cao(phai)   |   phim B: xem %s",
                 soNut, maxTang, tt.xemBST ? "AVL" : "BST");
    chu(40, top + 46, buf, MAU_CHU_PHU, 15);
    if (tt.loaiVuaChay == LENH_TIM_TRONG)
        chu(40, top + 70, "TIM_TRONG duyet ca cay theo trung thu tu, nut xanh la san con trong", MAU_OK, 16);
    else if (dich >= 0) {
        std::sprintf(buf, "Tim san %s: di qua %d nut tu goc (duong mau do)", tt.sanVuaDung.c_str(), soSoSanh);
        chu(40, top + 70, buf, MAU_NOI_BAT, 16);
    }

    // ---- toa do
    int yCay = top + 130, yDuyet = bottom - 46;
    int o = (RONG_CUA_SO - 80) / soNut;
    int dy = maxTang > 0 ? (yDuyet - 70 - yCay) / maxTang : 0;
    if (dy > 90) dy = 90;
    int r = 26;
    if (r > o / 2 + 6) r = o / 2 + 6;
    if (maxTang > 0 && r > dy * 2 / 5) r = dy * 2 / 5;
    if (r < 9) r = 9;
    int x[VE_MAX_NUT], y[VE_MAX_NUT];
    for (int i = 0; i < soNut; i++) {
        x[i] = 40 + o * nut[i].thuTu + o / 2;
        y[i] = yCay + dy * nut[i].tang;
    }

    // ---- canh truoc, nut sau
    for (int i = 0; i < soNut; i++) {
        int c = nut[i].cha;
        if (c < 0) continue;
        bool noi = trenDuong[i];
        setcolor(noi ? MAU_NOI_BAT : MAU_CHU_PHU);
        setlinestyle(SOLID_LINE, 0, noi ? 3 : 1);
        line(x[c], y[c], x[i], y[i]);
    }
    for (int i = 0; i < soNut; i++) {
        int nen = trang, vien = MAU_NHAN;
        bool sanTrong = false;
        for (int k = 0; k < tt.soSanTrong; k++) if (tt.sanTrong[k] == nut[i].khoa) sanTrong = true;
        if (sanTrong) { nen = COLOR(187, 247, 208); vien = MAU_OK; }
        else if (trenDuong[i]) { nen = i == dich ? MAU_NOI_BAT : MAU_NEN_NOI_BAT; vien = MAU_NOI_BAT; }
        setcolor(vien);
        setlinestyle(SOLID_LINE, 0, 2);
        setfillstyle(SOLID_FILL, nen);
        fillellipse(x[i], y[i], r, r);
        int co = r >= 20 ? 16 : 12;
        chuGiua(x[i], y[i] - co * 13 / 20, nut[i].khoa, i == dich && !sanTrong ? trang : MAU_CHU, co, nen);
        // he so can bang: |bf| > 1 la mat can bang (AVL khong bao gio co)
        int bf = nut[i].canBang;
        std::sprintf(buf, "%d", bf);
        // con trai thi ghi ben trai, con phai ghi ben phai de khong de len canh noi voi cha
        bool conTrai = nut[i].cha >= 0 && nut[i].thuTu < nut[nut[i].cha].thuTu;
        int xBf = conTrai ? x[i] - r - 5 - rongChu(buf, 13) : x[i] + r + 5;
        chu(xBf, y[i] - r - 3, buf, (bf > 1 || bf < -1) ? MAU_LOI : MAU_CHU_PHU, 13);
    }
    setlinestyle(SOLID_LINE, 0, 1);

    // ---- ket qua duyet trung thu tu, thang cot voi tung nut
    chu(40, yDuyet - 24, "Duyet trung thu tu (LNR) cho ma san tang dan:", MAU_CHU_PHU, 14);
    for (int i = 0; i < soNut; i++) {
        int rong = o > 70 ? 60 : o - 4;
        hop(x[i] - rong / 2, yDuyet, x[i] + rong / 2, yDuyet + 28, trang, MAU_VIEN);
        chuGiua(x[i], yDuyet + 4, nut[i].khoa, MAU_CHU, o > 45 ? 15 : 10, trang);
    }
}
