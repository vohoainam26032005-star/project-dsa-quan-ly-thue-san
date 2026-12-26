// man_hinh_giai_thuat.cpp - Man hinh 5: DSLK doi va ket qua giai thuat. Phien C - Nam (tuan 7-8).
//
// Nua tren : danh sach lien ket doi chua tat ca phieu dat (head <-> ... <-> tail).
// Nua duoi : ket qua cua lenh giai thuat chay gan nhat
//              TOPK        heap (ve dang cay va mang) + bang xep hang
//              THONG_KE    doanh thu tung san da sap xep
//              GOI_Y_LUOT  tham lam,  GOI_Y_TIEN  quy hoach dong: cac phieu ung vien tren truc gio
#include "do_hoa.h"

#include <graphics.h>
#include <cstdio>

// ================================================================ DSLK doi

static void veNutDS(const TrangThaiVe& tt, const PhieuDat& p, int x, int y, int rong, int cao) {
    int nen = mauTheoSdt(p.sdt);
    int rongPrev = 14;                                  // hai ngan prev / next hai ben, ngan data o giua
    hop(x, y, x + rong, y + cao, nen, COLOR(55, 65, 81));
    hop(x, y, x + rongPrev, y + cao, COLOR(255, 255, 255), COLOR(55, 65, 81));
    hop(x + rong - rongPrev, y, x + rong, y + cao, COLOR(255, 255, 255), COLOR(55, 65, 81));
    char buf[24];
    std::sprintf(buf, "#%d", p.id);
    int xg = x + rong / 2;
    chuGiua(xg, y + 5, std::string(buf) + " " + p.maSan, MAU_CHU, 13, nen);
    chuGiua(xg, y + 24, inNgay(p.ngay), MAU_CHU, 13, nen);
    chuGiua(xg, y + 43, inGio(p.batDau), MAU_CHU, 13, nen);
    if (p.id == tt.ketQua.idPhieu) vienNoiBat(x, y, x + rong, y + cao);
}

static void veDSLK(const TrangThaiVe& tt, int top) {
    char buf[128];
    std::sprintf(buf, "Danh sach lien ket doi - tat ca phieu dat (%d nut)", tt.tongSoPhieu);
    chu(40, top + 10, buf, MAU_CHU, 20);
    int y = top + 62, cao = 64, rong = 92, khe = 28;
    int x = 40 + 34;
    if (tt.soPhieu == 0) {
        chu(40, y + 20, "head = tail = NULL (danh sach rong)", MAU_CHU_PHU, 16);
        return;
    }
    // nhieu hon 9 nut thi ve 4 nut dau, "...", 4 nut cuoi
    int toiDa = 9, n = tt.soPhieu;
    bool cat = n > toiDa;
    int soO = cat ? toiDa : n;
    chu(40, y + cao / 2 - 9, "NULL", MAU_CHU_PHU, 11);
    for (int i = 0; i < soO; i++) {
        if (cat && i == toiDa / 2) {
            std::sprintf(buf, "+%d nut", tt.tongSoPhieu - (toiDa - 1));
            chuGiua(x + rong / 2, y + cao / 2 - 9, buf, MAU_CHU_PHU, 14);
        }
        else {
            int k = (cat && i > toiDa / 2) ? n - (toiDa - i) : i;
            veNutDS(tt, tt.dsPhieu[k], x, y, rong, cao);
        }
        if (i == 0) chu(x, y - 20, "head", MAU_NHAN, 14);
        if (i == soO - 1) chu(x + rong - rongChu("tail", 14), y - 20, "tail", MAU_CANH_BAO, 14);
        if (i + 1 < soO) {
            muiTen(x + rong + 1, y + 20, x + rong + khe - 1, y + 20, MAU_NHAN);         // next
            muiTen(x + rong + khe - 1, y + 44, x + rong + 1, y + 44, MAU_CHU_PHU);      // prev
        }
        x += rong + khe;
    }
    chu(x - khe + 6, y + cao / 2 - 9, "NULL", MAU_CHU_PHU, 11);
}

// ================================================================ TOPK

static void veTopK(const TrangThaiVe& tt, int top, int bottom) {
    int trang = COLOR(255, 255, 255);
    char buf[64];
    chu(40, top + 34, "Min-heap giu k khach nhieu luot nhat, goc la nguoi it luot nhat trong nhom", MAU_CHU_PHU, 14);

    // ---- cay: nut i co con 2i+1, 2i+2
    int soTang = 0;
    while ((1 << soTang) - 1 < tt.soHeap) soTang++;
    int xT = 40, rongT = 620, yT = top + 86;
    int yMang = bottom - 46;
    int dy = soTang > 1 ? (yMang - 50 - yT) / (soTang - 1) : 0;
    if (dy > 66) dy = 66;
    int x[VE_MAX_MUC], y[VE_MAX_MUC];
    for (int i = 0; i < tt.soHeap; i++) {
        int tang = 0;
        while ((1 << (tang + 1)) - 1 <= i) tang++;
        int thu = i - ((1 << tang) - 1), so = 1 << tang;
        x[i] = xT + rongT * (2 * thu + 1) / (2 * so);
        y[i] = yT + dy * tang;
        if (i > 0) {
            int c = (i - 1) / 2;
            setcolor(MAU_CHU_PHU);
            setlinestyle(SOLID_LINE, 0, 1);
            line(x[c], y[c], x[i], y[i]);
        }
    }
    for (int i = 0; i < tt.soHeap; i++) {
        int nen = i == 0 ? COLOR(219, 234, 254) : trang;
        std::string s = tt.heap[i].ten.size() > 4 ? ".." + tt.heap[i].ten.substr(tt.heap[i].ten.size() - 4) : tt.heap[i].ten;
        hop(x[i] - 36, y[i] - 18, x[i] + 36, y[i] + 20, nen, i == 0 ? MAU_NHAN : MAU_VIEN);
        std::sprintf(buf, "%.0f luot", tt.heap[i].giaTri);
        chuGiua(x[i], y[i] - 16, buf, MAU_CHU, 13, nen);
        chuGiua(x[i], y[i] + 1, s, MAU_CHU_PHU, 12, nen);
    }
    // ---- mang chua heap, ngay duoi cay
    if (soTang > 0 && yT + dy * (soTang - 1) + 62 < yMang) yMang = yT + dy * (soTang - 1) + 62;
    int o = tt.soHeap > 0 ? 600 / tt.soHeap : 0;
    if (o > 80) o = 80;
    for (int i = 0; i < tt.soHeap; i++) {
        hop(40 + i * o, yMang, 40 + (i + 1) * o, yMang + 24, trang, MAU_VIEN);
        std::sprintf(buf, "%.0f", tt.heap[i].giaTri);
        chuGiua(40 + i * o + o / 2, yMang + 3, buf, MAU_CHU, 14, trang);
        std::sprintf(buf, "[%d]", i);
        chuGiua(40 + i * o + o / 2, yMang + 27, buf, MAU_CHU_PHU, 11);
    }

    // ---- bang ket qua
    int xB = 720, yB = top + 64;
    chu(xB, yB - 24, "Ket qua (lay dan tu heap ra, dao nguoc)", MAU_CHU_PHU, 14);
    int cao = 28;
    if (tt.soMuc > 0 && cao * tt.soMuc > bottom - yB - 6) cao = (bottom - yB - 6) / tt.soMuc;
    for (int i = 0; i < tt.soMuc; i++) {
        int ya = yB + i * cao;
        hop(xB, ya, xB + 420, ya + cao, trang, MAU_VIEN);
        std::sprintf(buf, "%d", i + 1);
        chu(xB + 10, ya + cao / 2 - 10, buf, MAU_NHAN, 15, trang);
        chu(xB + 44, ya + cao / 2 - 10, tt.muc[i].ten, MAU_CHU, 15, trang);
        std::sprintf(buf, "%.0f luot", tt.muc[i].giaTri);
        chu(xB + 410 - rongChu(buf, 15), ya + cao / 2 - 10, buf, MAU_CHU, 15, trang);
    }
}

// ================================================================ THONG_KE

static void veThongKe(const TrangThaiVe& tt, int top, int bottom) {
    chu(40, top + 34, "Doanh thu tung san, sap xep giam dan bang quick sort (da ghi ra bao_cao.csv)", MAU_CHU_PHU, 14);
    double lonNhat = tt.soMuc > 0 ? tt.muc[0].giaTri : 0;
    int y0 = top + 66, cao = tt.soMuc > 0 ? (bottom - 10 - y0) / tt.soMuc : 0;
    if (cao > 34) cao = 34;
    int x0 = 110, rong = 820;
    for (int i = 0; i < tt.soMuc; i++) {
        int ya = y0 + i * cao;
        chu(40, ya + cao / 2 - 11, tt.muc[i].ten, MAU_CHU, 15);
        int w = lonNhat > 0 ? (int)(rong * tt.muc[i].giaTri / lonNhat) : 0;
        if (w > 0) hop(x0, ya + 4, x0 + w, ya + cao - 4, MAU_NHAN, MAU_NHAN);
        chu(x0 + w + 10, ya + cao / 2 - 11, inTien(tt.muc[i].giaTri) + " d", MAU_CHU, 14);
    }
    setcolor(MAU_CHU_PHU);
    line(x0, y0, x0, y0 + cao * tt.soMuc);
}

// ================================================================ GOI_Y

static void veGoiY(const TrangThaiVe& tt, int top, int bottom) {
    bool qhd = tt.loaiGiaiThuat == LENH_GOI_Y_TIEN;
    chu(40, top + 34, qhd ? "OPT(j) = max( OPT(j-1), tien(j) + OPT(p(j)) );  p(j) = so phieu ket thuc truoc hoac dung luc phieu j bat dau"
                          : "Xet theo gio ket thuc tang dan: phieu nao bat dau sau khi phieu vua chon ket thuc thi chon",
        MAU_CHU_PHU, 14);
    if (tt.soUngVien == 0) { chu(40, top + 70, "Khong co phieu nao de xep", MAU_CANH_BAO, 16); return; }

    // truc gio vua khit cac phieu
    int tu = 24 * 60, den = 0;
    for (int i = 0; i < tt.soUngVien; i++) {
        const PhieuDat& p = tt.ungVien[i].phieu;
        if (p.batDau < tu) tu = p.batDau;
        if (p.ketThuc > den) den = p.ketThuc;
    }
    tu = tu / 60 * 60;
    den = (den + 59) / 60 * 60;
    int x0 = 210, x1 = qhd ? 850 : 990, yTruc = top + 58, y0 = yTruc + 20;
    int cao = (bottom - 34 - y0) / tt.soUngVien;
    if (cao > 34) cao = 34;
    int yCuoi = y0 + cao * tt.soUngVien;
    int trang = COLOR(255, 255, 255);
    hop(x0, y0, x1, yCuoi, trang, MAU_VIEN);
    int buoc = (den - tu) / 60 > 10 ? 2 : 1;
    for (int h = tu / 60; h <= den / 60; h += buoc) {
        int x = x0 + (h * 60 - tu) * (x1 - x0) / (den - tu);
        setcolor(COLOR(226, 230, 236));
        line(x, y0 + 1, x, yCuoi - 1);
        chuGiua(x, yTruc, inGio(h * 60), MAU_CHU_PHU, 12);
    }
    chu(40, yTruc, "j", MAU_CHU_PHU, 13);
    chu(66, yTruc, "phieu", MAU_CHU_PHU, 13);
    int xTien = x1 + 90, xP = x1 + 150, xOpt = x1 + 290;        // canh phai
    chu(xTien - rongChu("tien(j)", 13), yTruc, "tien(j)", MAU_CHU_PHU, 13);
    if (qhd) {
        chu(xP - rongChu("p(j)", 13), yTruc, "p(j)", MAU_CHU_PHU, 13);
        chu(xOpt - rongChu("OPT(j)", 13), yTruc, "OPT(j)", MAU_CHU_PHU, 13);
    }
    char buf[48];
    for (int i = 0; i < tt.soUngVien; i++) {
        const UngVienVe& u = tt.ungVien[i];
        int ya = y0 + i * cao, yc = ya + cao / 2 - 10;
        std::sprintf(buf, "%d", i + 1);
        chu(40, yc, buf, MAU_CHU, 14);
        std::sprintf(buf, "#%d%s", u.phieu.id, u.dangCho ? " (cho)" : "");
        chu(66, yc, buf, u.chon ? MAU_OK : MAU_CHU, 14);
        int xa = x0 + (u.phieu.batDau - tu) * (x1 - x0) / (den - tu);
        int xb = x0 + (u.phieu.ketThuc - tu) * (x1 - x0) / (den - tu);
        int nen = u.chon ? COLOR(134, 239, 172) : COLOR(229, 231, 235);
        hop(xa, ya + 4, xb, ya + cao - 4, nen, u.chon ? MAU_OK : MAU_CHU_PHU);
        std::string gio = inGio(u.phieu.batDau) + "-" + inGio(u.phieu.ketThuc);
        int co = rongChu(gio, 12) < xb - xa - 6 ? 12 : 10;
        if (rongChu(gio, co) < xb - xa - 4) chuGiua((xa + xb) / 2, ya + cao / 2 - co * 3 / 4, gio, MAU_CHU, co, nen);
        std::string t = inTien(u.tien);
        chu(xTien - rongChu(t, 14), yc, t, MAU_CHU, 14);
        if (qhd) {
            std::sprintf(buf, "%d", u.p);
            chu(xP - rongChu(buf, 14), yc, buf, MAU_CHU, 14);
            t = inTien(u.opt);
            chu(xOpt - rongChu(t, 14), yc, t, u.chon ? MAU_OK : MAU_CHU, 14);
        }
    }
    std::sprintf(buf, "Chon %d phieu (mau xanh), tong tien ", tt.soLuotChon);
    chu(40, yCuoi + 8, buf + inTien(tt.tienChon) + " d", MAU_OK, 16);
}

void veManHinhGiaiThuat(const TrangThaiVe& tt, int top, int bottom) {
    veDSLK(tt, top);
    int giua = top + 150;
    setcolor(MAU_VIEN);
    line(40, giua, RONG_CUA_SO - 40, giua);

    std::string ten;
    switch (tt.loaiGiaiThuat) {
        case LENH_TOPK:       ten = "Heap - top k khach nhieu luot nhat"; break;
        case LENH_THONG_KE:   ten = "Sap xep - thong ke doanh thu"; break;
        case LENH_GOI_Y_LUOT: ten = "Tham lam - xep duoc nhieu luot nhat"; break;
        case LENH_GOI_Y_TIEN: ten = "Quy hoach dong - doanh thu lon nhat"; break;
        default:
            chu(40, giua + 14, "Giai thuat", MAU_CHU, 20);
            chu(40, giua + 46, "Ket qua hien o day sau khi chay lenh TOPK, THONG_KE, GOI_Y_LUOT hoac GOI_Y_TIEN.", MAU_CHU_PHU, 15);
            return;
    }
    chu(40, giua + 8, ten, MAU_CHU, 20);
    chu(40 + rongChu(ten, 20) + 16, giua + 13, "[" + tt.lenhGiaiThuat + "]", MAU_CHU_PHU, 15);
    if (tt.loaiGiaiThuat == LENH_TOPK) veTopK(tt, giua, bottom);
    else if (tt.loaiGiaiThuat == LENH_THONG_KE) veThongKe(tt, giua, bottom);
    else veGoiY(tt, giua, bottom);
}
