// man_hinh_giai_thuat.cpp - Man hinh 5: DSLK doi va ket qua giai thuat. Nam.
//
// Nua tren : danh sach lien ket doi chua tat ca phieu dat (head <-> ... <-> tail).
// Nua duoi : ket qua cua lenh giai thuat chay gan nhat
//              TOPK        min-heap va bang xep hang
//              THONG_KE    doanh thu tung san da sap xep
//              GOI_Y_LUOT  tham lam,  GOI_Y_TIEN  quy hoach dong: cac phieu ung vien tren truc gio
#include "do_hoa.h"

#include <graphics.h>

static const int Y_GIUA = 264;                 // duong ngan hai nua

// ================================================================ DSLK doi
static void veDSLK(const TrangThaiVe& tt) {
    int y = DAU_VUNG + 10;
    chu(LE, y, "Danh sách phiếu", CHU, 34, true);
    chuPhai(RONG - LE, y + 8, "Danh sách liên kết đôi, " + so(tt.tongSoPhieu) + " nút", CHU_PHU, 24);
    int cao = 78, rong = 100, khe = 38, ya = y + 78;
    if (tt.soPhieu == 0) { chu(LE, ya + 20, "head = tail = NULL", CHU_PHU, 26); return; }

    // nhieu hon 10 nut thi ve 5 nut dau, "+N", 4 nut cuoi
    int toiDa = 10, n = tt.soPhieu;
    bool cat = n > toiDa;
    int soO = cat ? toiDa : n, x = LE;
    for (int i = 0; i < soO; i++) {
        if (cat && i == 5) chuGiua(x + rong / 2, ya + 20, "+" + so(tt.tongSoPhieu - toiDa + 1), CHU_PHU, 34, true);
        else {
            const PhieuDat& p = tt.dsPhieu[cat && i > 5 ? n - (toiDa - i) : i];
            bool vua = p.id == tt.ketQua.idPhieu;
            hopBo(x, ya, x + rong, ya + cao, 10, TRANG, vua ? NHAN : mauKhach(p.sdt), vua ? 4 : 2);
            chuGiua(x + rong / 2, ya + 6, "#" + so(p.id) + " " + p.maSan, CHU, 22, true);
            chuGiua(x + rong / 2, ya + 29, tenNgan(tt, p.sdt), mauKhach(p.sdt), 21, true);
            chuGiua(x + rong / 2, ya + 51, inNgay(p.ngay) + " " + inGio(p.batDau), CHU_PHU, 17);
        }
        if (i == 0 && soO > 1) chuGiua(x + rong / 2, ya - 25, "head", CHINH, 21, true);
        if (i == soO - 1) chuGiua(x + rong / 2, ya - 25, i == 0 ? "head = tail" : "tail", CHO, 21, true);
        if (i + 1 < soO) {
            muiTen(x + rong + 4, ya + 26, x + rong + khe - 4, ya + 26, CHINH);          // next
            muiTen(x + rong + khe - 4, ya + 52, x + rong + 4, ya + 52, CHU_PHU);        // prev
        }
        x += rong + khe;
    }
}

// ================================================================ TOPK
static void veTopK(const TrangThaiVe& tt) {
    // ---- min-heap: nut i co con 2i+1, 2i+2
    int soTang = 0;
    while ((1 << soTang) - 1 < tt.soHeap) soTang++;
    int rongCay = 560, yG = Y_GIUA + 120;
    int dy = soTang > 1 ? (CUOI_VUNG - 90 - yG) / (soTang - 1) : 0;
    if (dy > 150) dy = 150;
    int r = soTang > 3 ? 24 : 36, x[VE_MAX_MUC], y[VE_MAX_MUC];
    for (int i = 0; i < tt.soHeap; i++) {
        int tang = 0;
        while ((1 << (tang + 1)) - 1 <= i) tang++;
        int thu = i - ((1 << tang) - 1), soNut = 1 << tang;
        x[i] = LE + rongCay * (2 * thu + 1) / (2 * soNut);
        y[i] = yG + dy * tang;
        if (i > 0) doan(x[(i - 1) / 2], y[(i - 1) / 2], x[i], y[i], COLOR(160, 172, 165), 3);
    }
    for (int i = 0; i < tt.soHeap; i++) {
        if (i == 0) tron(x[i], y[i], r + 5, NHAN);
        veKhach(x[i], y[i], r, tt.heap[i].ma, tt.heap[i].ten);
        tron(x[i] + r * 3 / 4, y[i] - r * 3 / 4, 14, CHU, TRANG, 1);
        chuGiua(x[i] + r * 3 / 4, y[i] - r * 3 / 4 - 10, so((int)tt.heap[i].giaTri), TRANG, 20, true);
        chuGiua(x[i], y[i] + r + 5, tenNgan(tt.heap[i].ten, tt.heap[i].ma), CHU, 22);
    }
    if (tt.soHeap > 0) chu(x[0] + r + 24, y[0] - 12, "gốc: ít lượt nhất", CHO, 22);

    // ---- bang xep hang: so phieu bieu dien bang cac qua cau
    int xb = 700, yb = Y_GIUA + 76, o = tt.soMuc > 0 ? (CUOI_VUNG - 16 - yb) / tt.soMuc : 0;
    if (o > 92) o = 92;
    for (int i = 0; i < tt.soMuc; i++) {
        int ya = yb + i * o, yg = ya + o / 2, rk = o > 64 ? 26 : o * 2 / 5, ho = o > 44 ? 4 : 1;
        hopBo(xb, ya + ho, RONG - LE, ya + o - ho, 12, TRANG, i == 0 ? NHAN : VIEN, i == 0 ? 3 : 1);
        int co = o > 56 ? 34 : o * 3 / 5;
        chuGiua(xb + 34, yg - co / 2, so(i + 1), i == 0 ? CHO : CHU_PHU, co, true);
        veKhach(xb + 90, yg, rk, tt.muc[i].ma, tt.muc[i].ten);
        co = o > 44 ? 26 : o * 3 / 5;
        chu(xb + 134, yg - co / 2, tt.muc[i].ten == "" ? tt.muc[i].ma : tt.muc[i].ten, CHU, co, true);
        int luot = (int)tt.muc[i].giaTri;
        chuPhai(RONG - LE - 20, yg - co / 2, so(luot) + " phiếu", CHU, co);
        if (o > 64) for (int k = 0; k < luot && k < 6; k++) veCau(RONG - LE - 130 - k * 30, yg - 2, 26, COLOR(205, 214, 208));
    }
}

// ================================================================ THONG_KE
static void veThongKe(const TrangThaiVe& tt) {
    double lon = tt.soMuc > 0 ? tt.muc[0].giaTri : 0;
    int y0 = Y_GIUA + 74, o = tt.soMuc > 0 ? (CUOI_VUNG - 14 - y0) / tt.soMuc : 0;
    if (o > 60) o = 60;
    int x0 = LE + 70, rong = RONG - LE - x0 - 160;
    for (int i = 0; i < tt.soMuc; i++) {
        int ya = y0 + i * o;
        chu(LE, ya + o / 2 - 14, tt.muc[i].ma, CHU, 26, true);
        int w = lon > 0 ? (int)(rong * tt.muc[i].giaTri / lon) : 0;
        hop(x0, ya + 6, x0 + 3, ya + o - 6, VIEN);
        if (w > 0) hopBo(x0, ya + 6, x0 + w, ya + o - 6, 6, i == 0 ? NHAN : SAN_TRONG);
        chu(x0 + w + 14, ya + o / 2 - 13, inTien(tt.muc[i].giaTri), w > 0 ? CHU : CHU_PHU, 25, i == 0);
    }
}

// ================================================================ GOI_Y
static void veGoiY(const TrangThaiVe& tt) {
    bool qhd = tt.loaiGiaiThuat == LENH_GOI_Y_TIEN;
    if (tt.soUngVien == 0) { chu(LE, Y_GIUA + 90, "Không có phiếu nào để xếp", CHO, 26); return; }

    // truc gio vua khit cac phieu
    int tu = 24 * 60, den = 0;
    for (int i = 0; i < tt.soUngVien; i++) {
        const PhieuDat& p = tt.ungVien[i].phieu;
        if (p.batDau < tu) tu = p.batDau;
        if (p.ketThuc > den) den = p.ketThuc;
    }
    tu = tu / 60 * 60;
    den = (den + 59) / 60 * 60;
    int x0 = LE + 150, x1 = qhd ? 960 : RONG - LE - 130, yTruc = Y_GIUA + 74, y0 = yTruc + 28;
    int o = (CUOI_VUNG - 70 - y0) / tt.soUngVien;
    if (o > 62) o = 62;
    int yCuoi = y0 + o * tt.soUngVien;
    int buoc = (den - tu) / 60 > 12 ? 2 : 1;
    for (int h = tu / 60; h <= den / 60; h += buoc) {
        int x = x0 + (h * 60 - tu) * (x1 - x0) / (den - tu);
        doan(x, y0, x, yCuoi, VIEN);
        chuGiua(x, yTruc, so(h) + "h", CHU_PHU, 20);
    }
    int xTien = x1 + 130, xP = x1 + 220, xOpt = RONG - LE;      // canh phai
    chuPhai(xTien, yTruc, "tiền", CHU_PHU, 20);
    if (qhd) {
        chuPhai(xP, yTruc, "p(j)", CHU_PHU, 20);
        chuPhai(xOpt, yTruc, "OPT(j)", CHU_PHU, 20);
    }
    for (int i = 0; i < tt.soUngVien; i++) {
        const UngVienVe& u = tt.ungVien[i];
        const PhieuDat& p = u.phieu;
        int ya = y0 + i * o, yc = ya + o / 2 - 12;
        if (u.chon) hopBo(LE - 8, ya + 2, RONG - LE + 8, ya + o - 2, 8, CHINH_NHAT);
        chu(LE, yc, so(i + 1), CHU_PHU, 22);
        chu(LE + 28, yc - 2, "#" + so(p.id), CHU, 25, true);
        if (u.dangCho) chu(LE + 84, yc + 2, "chờ", CHO, 20);
        int xa = x0 + (p.batDau - tu) * (x1 - x0) / (den - tu), xb = x0 + (p.ketThuc - tu) * (x1 - x0) / (den - tu);
        hopBo(xa, ya + 7, xb, ya + o - 7, 8, u.chon ? SAN_TRONG : COLOR(196, 204, 199));
        int mauChu = u.chon ? TRANG : CHU;
        std::string gio = inKhoang(p);
        if (rongChu(gio, 20, true) > xb - xa - 8) gio = inGio(p.batDau);
        if (rongChu(gio, 20, true) <= xb - xa - 4) chuGiua((xa + xb) / 2, yc + 1, gio, mauChu, 20, true);
        chuPhai(xTien, yc, inTien(u.tien), CHU, 23, u.chon);
        if (qhd) {
            chuPhai(xP, yc, so(u.p), CHU, 23);
            chuPhai(xOpt, yc, inTien(u.opt), u.chon ? CHINH : CHU, 23, u.chon);
        }
    }
    chu(LE, yCuoi + 14, "Chọn " + so(tt.soLuotChon) + "/" + so(tt.soUngVien) + " phiếu, được " + inTien(tt.tienChon), CHINH, 32, true);
}

// Chua chay giai thuat nao: gioi thieu 4 giai thuat
static void veGioiThieu() {
    static const char* ten[4] = {"Heap", "Sắp xếp", "Tham lam", "Quy hoạch động"};
    static const char* viec[4] = {"Khách đặt nhiều nhất", "Doanh thu từng sân", "Xếp nhiều lượt nhất", "Xếp nhiều tiền nhất"};
    static const char* lenh[4] = {"TOPK", "THONG_KE", "GOI_Y_LUOT", "GOI_Y_TIEN"};
    int w = 318, khe = (RONG - 2 * LE - 4 * w) / 3;
    for (int i = 0; i < 4; i++) {
        int x = LE + i * (w + khe), y = Y_GIUA + 120, xg = x + w / 2;
        hopBo(x, y, x + w, y + 260, 16, TRANG, VIEN, 1);
        int yb = y + 118;                                       // hinh nho minh hoa
        if (i == 0) {
            doan(xg, yb - 62, xg - 46, yb - 12, CHU_PHU, 3);  doan(xg, yb - 62, xg + 46, yb - 12, CHU_PHU, 3);
            tron(xg, yb - 66, 19, NHAN);  tron(xg - 46, yb - 14, 19, SAN_TRONG);  tron(xg + 46, yb - 14, 19, SAN_TRONG);
        }
        else if (i == 1) for (int k = 0; k < 4; k++) hopBo(xg - 62 + k * 33, yb - 90 + k * 22, xg - 38 + k * 33, yb + 4, 4, k == 0 ? NHAN : SAN_TRONG);
        else if (i == 2) for (int k = 0; k < 3; k++) hopBo(xg - 75 + k * 52, yb - 80 + k * 28, xg - 31 + k * 52, yb - 60 + k * 28, 6, SAN_TRONG);
        else { hopBo(xg - 75, yb - 80, xg + 45, yb - 60, 6, SAN_TRONG);  hopBo(xg - 40, yb - 52, xg - 5, yb - 32, 6, VIEN);  hopBo(xg + 50, yb - 24, xg + 80, yb - 4, 6, SAN_TRONG); }
        chuGiua(xg, y + 142, ten[i], CHU, 32, true);
        chuGiua(xg, y + 180, viec[i], CHU, 23);
        chuGiua(xg, y + 214, lenh[i], CHU_PHU, 20);
    }
}

void veManHinhGiaiThuat(const TrangThaiVe& tt) {
    veDSLK(tt);
    doan(LE, Y_GIUA, RONG - LE, Y_GIUA, VIEN);
    std::string ten, phu;
    switch (tt.loaiGiaiThuat) {
        case LENH_TOPK:       ten = "Heap: khách đặt nhiều nhất"; phu = "min-heap giữ K khách, gốc là người dễ bị thay nhất"; break;
        case LENH_THONG_KE:   ten = "Sắp xếp: doanh thu từng sân"; phu = "quick sort, giảm dần"; break;
        case LENH_GOI_Y_LUOT: ten = "Tham lam: xếp nhiều lượt nhất"; phu = "luôn chọn phiếu kết thúc sớm nhất"; break;
        case LENH_GOI_Y_TIEN: ten = "Quy hoạch động: xếp nhiều tiền nhất"; phu = "OPT(j) = max( OPT(j-1),  tiền(j) + OPT(p(j)) )"; break;
        default:
            chu(LE, Y_GIUA + 20, "Giải thuật", CHU, 34, true);
            veGioiThieu();
            return;
    }
    chu(LE, Y_GIUA + 18, ten, CHU, 34, true);
    chuPhai(RONG - LE, Y_GIUA + 26, phu, CHU_PHU, 23);
    if (tt.loaiGiaiThuat == LENH_TOPK) veTopK(tt);
    else if (tt.loaiGiaiThuat == LENH_THONG_KE) veThongKe(tt);
    else veGoiY(tt);
}
