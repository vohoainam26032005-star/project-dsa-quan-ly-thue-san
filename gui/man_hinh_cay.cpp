// man_hinh_cay.cpp - Man hinh 2: cay san BST/AVL. Nam.
//
// Moi nut la mot san (khoa = ma san). Hoanh do = thu tu duyet trung thu tu nen cac canh
// khong bao gio cat nhau, tung do = tang cua nut. So trong o tron nho = he so can bang.
// Mau cam: duong di tu goc den san vua duoc lenh dung toi.
#include "do_hoa.h"

#include <graphics.h>

void veManHinhCay(const TrangThaiVe& tt) {
    const NutVe* nut = tt.xemBST ? tt.nutBST : tt.nut;
    int soNut = tt.xemBST ? tt.soNutBST : tt.soNut;
    int y = DAU_VUNG + 10;
    chu(LE, y, tt.xemBST ? "Cây BST" : "Cây AVL", CHU, 40, true);
    if (soNut == 0) { chu(LE, y + 60, "Cây rỗng", CHO, 26); return; }

    // ---- duong tim kiem: tu nut can tim di nguoc len goc
    bool trenDuong[VE_MAX_NUT];
    int dich = -1, maxTang = 0, soBuoc = 0;
    for (int i = 0; i < soNut; i++) {
        trenDuong[i] = false;
        if (nut[i].tang > maxTang) maxTang = nut[i].tang;
        if (tt.sanVuaDung != "" && nut[i].khoa == tt.sanVuaDung) dich = i;
    }
    for (int i = dich; i >= 0 && !trenDuong[i]; i = nut[i].cha) { trenDuong[i] = true; soBuoc++; }

    // ---- hai con so chinh o goc phai
    std::string a = "Chiều cao " + so(maxTang);
    int x = RONG - LE - rongChu(a, 28, true) - 36;
    hopBo(x, y, RONG - LE, y + 44, 22, tt.xemBST ? COLOR(250, 222, 218) : CHINH_NHAT);
    chu(x + 18, y + 8, a, tt.xemBST ? LOI : CHINH, 28, true);
    if (dich >= 0) {
        std::string b = "Tìm " + tt.sanVuaDung + ": " + so(soBuoc) + " bước";
        int w = rongChu(b, 28, true) + 36;
        x -= w + 14;
        hopBo(x, y, x + w, y + 44, 22, NHAN_NHAT);
        chu(x + 18, y + 8, b, CHO, 28, true);
    }

    // ---- toa do cac nut
    int yGoc = DAU_VUNG + 110, yDuoi = CUOI_VUNG - 100;
    int o = (RONG - 2 * LE) / soNut;
    int dy = maxTang > 0 ? (yDuoi - yGoc) / maxTang : 0;
    if (dy > 130) dy = 130;
    int w = 116, h = 62;                                        // moi nut la mot mat san nho
    if (h > dy - 12 && maxTang > 0) { h = dy - 12; w = h * 2; }
    if (w > o + 20) { w = o + 20; h = w / 2; }
    int px[VE_MAX_NUT], py[VE_MAX_NUT];
    for (int i = 0; i < soNut; i++) {
        px[i] = LE + o * nut[i].thuTu + o / 2;
        py[i] = yGoc + dy * nut[i].tang;
    }

    // ---- canh truoc, nut sau
    for (int i = 0; i < soNut; i++) {
        int c = nut[i].cha;
        if (c >= 0) doan(px[c], py[c], px[i], py[i], trenDuong[i] ? NHAN : COLOR(160, 172, 165), trenDuong[i] ? 5 : 2);
    }
    for (int i = 0; i < soNut; i++) {
        int x1 = px[i] - w / 2, y1 = py[i] - h / 2, x2 = px[i] + w / 2, y2 = py[i] + h / 2;
        if (trenDuong[i]) hopBo(x1 - 5, y1 - 5, x2 + 5, y2 + 5, 12, NHAN);
        bool trong = false;
        for (int k = 0; k < tt.soSanTrong; k++) if (tt.sanTrong[k] == nut[i].khoa) trong = true;
        if (trong) hopBo(x1 - 5, y1 - 5, x2 + 5, y2 + 5, 12, COLOR(130, 200, 160));
        hopBo(x1, y1, x2, y2, 8, i == dich ? CHO : SAN_TRONG, TRANG, 2);
        int co = h > 40 ? 32 : h * 3 / 4;
        chuGiua(px[i], py[i] - co / 2, nut[i].khoa, TRANG, co, true);
        // he so can bang: AVL luon la -1, 0, 1; BST co the vuot ra ngoai
        int bf = nut[i].canBang, r = h > 40 ? 15 : 11;
        bool lech = bf > 1 || bf < -1;
        tron(x2 - 4, y1 + 2, r, lech ? LOI : TRANG, lech ? TRANG : VIEN, 1);
        chuGiua(x2 - 4, y1 + 2 - r * 2 / 3, so(bf), lech ? TRANG : CHU, r * 4 / 3, true);
    }

    // ---- duyet trung thu tu, thang cot voi tung nut
    int yd = CUOI_VUNG - 42;
    for (int i = 0; i < soNut; i++) {
        hopBo(px[i] - 34, yd, px[i] + 34, yd + 30, 15, TRANG, VIEN);
        chuGiua(px[i], yd + 4, nut[i].khoa, CHU, 22);
        if (nut[i].thuTu + 1 < soNut) muiTen(px[i] + 40, yd + 15, px[i] + o - 40, yd + 15, CHU_PHU, 1);
    }
    chu(LE, yd - 28, "Duyệt trung thứ tự (LNR)", CHU_PHU, 20);
}
