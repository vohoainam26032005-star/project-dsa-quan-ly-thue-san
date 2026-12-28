// man_hinh_san.cpp - Man hinh 1: 8 san cau long tai mot thoi diem va lich ca ngay. Nam.
//
// Nua tren : 8 san nhin tu tren xuong. Xanh la = trong, xanh duong va co nguoi = dang co khach.
// Nua duoi : lich trong ngay, moi hang mot san, nen vang = gio gia thap, nen tim = gio gia cao.
#include "do_hoa.h"

#include <graphics.h>

// Phieu cua san `ma` chua thoi diem (ngay, gio), NULL neu san trong
static const PhieuDat* phieuLuc(const TrangThaiVe& tt, const std::string& ma, int ngay, int gio) {
    for (int i = 0; i < tt.soPhieu; i++) {
        const PhieuDat& p = tt.dsPhieu[i];
        if (p.maSan == ma && p.ngay == ngay && p.batDau <= gio && gio < p.ketThuc) return &p;
    }
    return NULL;
}

// ================================================================ dong tren cung: ngay, gio, bang gia
static void veDongDau(const TrangThaiVe& tt, int ngayXem, int gioXem) {
    int y = DAU_VUNG + 8;
    chu(LE, y, inGio(gioXem), CHU, 44, true);
    int x = LE + rongChu(inGio(gioXem), 44, true) + 16;
    std::string ngay = ngayXem > 0 ? "Ngày " + inNgay(ngayXem) : "";
    chu(x, y + 14, ngay, CHU_PHU, 27);
    x += rongChu(ngay, 27) + 30;
    if (tt.soCho > 0) {
        std::string s = "Hàng chờ: " + so(tt.soCho);
        int w = rongChu(s, 22, true) + 28;
        hopBo(x, y + 11, x + w, y + 43, 16, CHO);
        chu(x + 14, y + 16, s, TRANG, 22, true);
    }

    // bang gia, khung gio dang xem duoc to dam
    x = RONG - LE;
    for (int i = tt.soKhung - 1; i >= 0; i--) {
        const KhungGia& k = tt.khung[i];
        bool dang = k.tu <= gioXem && gioXem < k.den;
        if (tt.soKhung > 2 && !dang) continue;                  // nhieu khung qua thi chi du cho cho khung dang xem
        std::string gio = so(k.tu / 60) + "h - " + so(k.den / 60) + "h";
        std::string gia = inTien(k.giaThuong), sv = inTien(k.giaHSSV);
        int w = 358, nen = dang ? NHAN_NHAT : TRANG;
        x -= w;
        hopBo(x, y + 2, x + w, y + 46, 22, nen, dang ? NHAN : VIEN, dang ? 2 : 1);
        if (i == 0) veMatTroi(x + 26, y + 24, 7);
        else veMatTrang(x + 26, y + 24, 11, nen);
        chu(x + 48, y + 13, gio, CHU_PHU, 21);
        chuPhai(x + 212, y + 11, gia, CHU, 24, true);
        int wn = veNhanHSSV(x + 224, y + 15);
        chu(x + 224 + wn + 5, y + 14, sv, CHU, 19);
        x -= 14;
    }
}

// ================================================================ 8 san
static void veMotSan(const TrangThaiVe& tt, int i, int x, int y, int w, int h, int ngayXem, int gioXem) {
    const San& s = tt.dsSan[i];
    const PhieuDat* p = phieuLuc(tt, s.ma, ngayXem, gioXem);
    if (p != NULL && p->id == tt.ketQua.idPhieu) hopBo(x - 5, y - 5, x + w + 5, y + h + 5, 12, NHAN);   // phieu vua them
    veSan(x, y, x + w, y + h, p == NULL ? SAN_TRONG : SAN_BAN);

    if (p != NULL) {                                            // 4 nguoi danh doi, ao theo mau cua khach
        int mau = mauKhach(p->sdt), xg = x + w / 2, dx = w / 4;
        veNguoi(xg - dx - 18, y + h / 2 - 8, 42, mau);
        veNguoi(xg - dx + 22, y + h - 22, 42, mau);
        veNguoi(xg + dx + 18, y + h / 2 - 8, 42, mau);
        veNguoi(xg + dx - 22, y + h - 22, 42, mau);
    }
    for (int k = 0; k < tt.soSanTrong; k++)                     // TIM_TRONG: danh dau san tim duoc
        if (tt.sanTrong[k] == s.ma) {
            tron(x + w / 2, y + h / 2, 24, NHAN, TRANG, 3);
            doan(x + w / 2 - 10, y + h / 2, x + w / 2 - 2, y + h / 2 + 9, TRANG, 4);
            doan(x + w / 2 - 2, y + h / 2 + 9, x + w / 2 + 12, y + h / 2 - 9, TRANG, 4);
        }

    // chu thich ngay duoi san
    int yc = y + h + 7;
    chu(x + 2, yc, s.ma, CHU, 25, true);
    int xc = x + 2 + rongChu(s.ma, 25, true) + 10;
    if (p == NULL) chu(xc, yc + 2, "Trống", SAN_TRONG, 23);
    else {
        chu(xc, yc + 2, tenNgan(tt, p->sdt) + ",  " + inKhoang(*p), CHU, 22);
        chuPhai(x + w - 2, yc + 2, inTien(p->tien), CHU_PHU, 22);
    }
}

// ================================================================ lich trong ngay
static void veLich(const TrangThaiVe& tt, int ngayXem, int gioXem, int yTruc, int yCuoi) {
    int mo = tt.khung[0].tu, dong = tt.khung[tt.soKhung - 1].den;
    int x0 = LE + 50, x1 = RONG - LE, y0 = yTruc + 26;
    int cao = (yCuoi - y0) / tt.soSan;
    yCuoi = y0 + cao * tt.soSan;
    #define X(phut) (x0 + ((phut) - mo) * (x1 - x0) / (dong - mo))

    for (int i = 0; i < tt.soKhung; i++)
        hop(X(tt.khung[i].tu), y0, X(tt.khung[i].den), yCuoi, i == 0 ? COLOR(255, 250, 232) : COLOR(233, 235, 248));
    for (int h = mo / 60; h <= dong / 60; h++) {
        doan(X(h * 60), y0, X(h * 60), yCuoi, COLOR(222, 226, 222));
        if (h % 2 == 1) chuGiua(X(h * 60), yTruc, so(h) + "h", CHU_PHU, 18);
    }
    bool vuaVaoCho = tt.ketQua.ma == KQ_VAO_HANG_CHO;
    for (int s = 1; s <= tt.soSan; s++) doan(x0, y0 + s * cao, x1, y0 + s * cao, COLOR(222, 226, 222));
    // vach thoi diem dang xem, ung voi 8 san o tren. Ve truoc cac phieu de khong de len ten khach
    doan(X(gioXem), y0 - 4, X(gioXem), yCuoi, NHAN, 3);
    tron(X(gioXem), y0 - 3, 4, NHAN);
    for (int s = 0; s < tt.soSan; s++) {
        int ya = y0 + s * cao, yb = ya + cao;
        chu(LE, ya + cao / 2 - 11, tt.dsSan[s].ma, CHU, 20, true);
        const PhieuDat& b = tt.phieuVuaBo;                      // phieu vua huy: khung net dut do o cho cu
        if (tt.coPhieuVuaBo && b.ngay == ngayXem && b.maSan == tt.dsSan[s].ma)
            khungDut(X(b.batDau) + 1, ya + 2, X(b.ketThuc) - 1, yb - 2, LOI);
        for (int i = 0; i < tt.soPhieu; i++) {
            const PhieuDat& p = tt.dsPhieu[i];
            if (p.ngay != ngayXem || p.maSan != tt.dsSan[s].ma) continue;
            int xa = X(p.batDau) + 1, xb = X(p.ketThuc) - 1;
            bool vua = p.id == tt.ketQua.idPhieu;
            hopBo(xa, ya + 2, xb, yb - 1, 6, mauKhach(p.sdt), vua ? NHAN : -1, 3);
            std::string ten = "#" + so(p.id) + " " + tenNgan(tt, p.sdt);
            if (rongChu(ten, 17, true) > xb - xa - 8) ten = "#" + so(p.id);
            chuGiua((xa + xb) / 2, ya + cao / 2 - 8, ten, TRANG, 17, true);
        }
        for (int i = 0; vuaVaoCho && i < tt.soCho && i < VE_MAX_CHO; i++) {
            const PhieuDat& c = tt.hangCho[i];                  // phieu vua phai vao hang cho: thay ro no trung voi ai
            if (c.id == tt.ketQua.idPhieu && c.ngay == ngayXem && c.maSan == tt.dsSan[s].ma)
                khungDut(X(c.batDau) + 1, ya + 1, X(c.ketThuc) - 1, yb, CHO);
        }
    }
    #undef X
}

void veManHinhSan(const TrangThaiVe& tt, int ngayXem, int gioXem) {
    if (tt.soSan == 0 || tt.soKhung == 0) {
        chuGiua(RONG / 2, 360, "Chưa nạp được san.csv hoặc bang_gia.csv", LOI, 30, true);
        return;
    }
    veDongDau(tt, ngayXem, gioXem);
    int w = 312, h = 142, khe = (RONG - 2 * LE - 4 * w) / 3;
    for (int i = 0; i < tt.soSan; i++)
        veMotSan(tt, i, LE + i % 4 * (w + khe), DAU_VUNG + 70 + i / 4 * (h + 48), w, h, ngayXem, gioXem);
    veLich(tt, ngayXem, gioXem, DAU_VUNG + 447, CUOI_VUNG - 8);
}
