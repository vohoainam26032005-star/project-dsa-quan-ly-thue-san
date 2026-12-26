// man_hinh_lich.cpp - Man hinh 1: luoi lich san. Phien C - Nam (tuan 6).
//
// Hang = san, cot = gio (06:00 -> 22:00). Moi phieu dat la mot khoi chu nhat
// trai tu batDau den ketThuc (khoang nua mo [s, e)). Cung khach -> cung mau.
#include "do_hoa.h"

#include <graphics.h>
#include <cstdio>

static const int GIO_DAU = 6, GIO_CUOI = 22;   // khung gio hien thi
static const int LE_TRAI = 40, RONG_NHAN = 150, LE_PHAI = 30;

static int xTheoPhut(int phut, int x0, int x1) {
    int tu = GIO_DAU * 60, den = GIO_CUOI * 60;
    if (phut < tu) phut = tu;
    if (phut > den) phut = den;
    return x0 + (int)((long)(phut - tu) * (x1 - x0) / (den - tu));
}

// Ve chu neu vua, khong thi thu ban ngan hon
static void chuVua(int x, int y, int rongToiDa, const std::string& dai, const std::string& ngan,
                   int mau, int co, int nen) {
    if (rongChu(dai, co) <= rongToiDa) chu(x, y, dai, mau, co, nen);
    else if (rongChu(ngan, co) <= rongToiDa) chu(x, y, ngan, mau, co, nen);
}

void veManHinhLich(const TrangThaiVe& tt, int ngayXem, int top, int bottom) {
    // ---- Tieu de
    std::string tieuDe = "Lich dat san ngay " + (ngayXem > 0 ? inNgay(ngayXem) : std::string("--/--"));
    chu(LE_TRAI, top + 16, tieuDe, MAU_CHU, 24);
    chu(LE_TRAI + rongChu(tieuDe, 24) + 16, top + 24, "(phim <- -> de doi ngay)", MAU_CHU_PHU, 15);

    int soTrongNgay = 0;
    for (int i = 0; i < tt.soPhieu; i++) if (tt.dsPhieu[i].ngay == ngayXem) soTrongNgay++;
    char buf[96];
    std::sprintf(buf, "%d phieu trong ngay   |   hang cho: %d   |   khoang nua mo [bat dau, ket thuc)",
                 soTrongNgay, tt.soCho);
    chu(LE_TRAI, top + 50, buf, MAU_CHU_PHU, 15);

    // ---- Vung luoi
    int x0 = LE_TRAI + RONG_NHAN, x1 = RONG_CUA_SO - LE_PHAI;
    int yTruc = top + 84;                  // hang ghi gio
    int y0 = yTruc + 24;
    int soHang = tt.soSan > 0 ? tt.soSan : 1;
    int caoHang = (bottom - 26 - y0) / soHang;
    if (caoHang > 70) caoHang = 70;
    int yCuoi = y0 + caoHang * soHang;

    hop(x0, y0, x1, yCuoi, COLOR(255, 255, 255), MAU_VIEN);

    // vach gio
    for (int h = GIO_DAU; h <= GIO_CUOI; h++) {
        int x = xTheoPhut(h * 60, x0, x1);
        setcolor(h % 2 == 0 ? MAU_VIEN : COLOR(233, 236, 239));
        setlinestyle(h % 2 == 0 ? SOLID_LINE : DOTTED_LINE, 0, 1);
        line(x, y0, x, yCuoi);
        if (h % 2 == 0 || x1 - x0 > 1200) {
            std::sprintf(buf, "%02d:00", h);
            chuGiua(x, yTruc, buf, MAU_CHU_PHU, 14);
        }
    }
    setlinestyle(SOLID_LINE, 0, 1);

    if (tt.soSan == 0) {
        chuGiua((x0 + x1) / 2, y0 + 20, "Chua nap san.csv", MAU_LOI, 18, COLOR(255, 255, 255));
        return;
    }

    // hang san
    for (int s = 0; s < tt.soSan; s++) {
        int ya = y0 + s * caoHang, yb = ya + caoHang;
        if (s > 0) { setcolor(MAU_VIEN); line(LE_TRAI, ya, x1, ya); }
        chu(LE_TRAI + 8, ya + caoHang / 2 - 17, tt.dsSan[s].ma, MAU_CHU, 18);
        chuVua(LE_TRAI + 8, ya + caoHang / 2 + 3, RONG_NHAN - 14, tt.dsSan[s].ten, "", MAU_CHU_PHU, 13, MAU_NEN);

        // phieu vua bi bo (HUY / hoan tac DAT): khung net dut o cho cu (ve truoc de khong de len chu cua phieu khac)
        const PhieuDat& c = tt.phieuVuaBo;
        if (tt.coPhieuVuaBo && c.ngay == ngayXem && c.maSan == tt.dsSan[s].ma) {
            setcolor(MAU_NOI_BAT);
            setlinestyle(DASHED_LINE, 0, 1);
            rectangle(xTheoPhut(c.batDau, x0, x1) + 1, ya + 3, xTheoPhut(c.ketThuc, x0, x1) - 1, yb - 3);
            setlinestyle(SOLID_LINE, 0, 1);
        }

        // cac phieu cua san s trong ngay dang xem
        for (int i = 0; i < tt.soPhieu; i++) {
            const PhieuDat& p = tt.dsPhieu[i];
            if (p.ngay != ngayXem || p.maSan != tt.dsSan[s].ma) continue;
            int xa = xTheoPhut(p.batDau, x0, x1) + 1, xb = xTheoPhut(p.ketThuc, x0, x1) - 1;
            int mau = mauTheoSdt(p.sdt);
            hop(xa, ya + 6, xb, yb - 6, mau, COLOR(55, 65, 81));
            int rong = xb - xa - 8;
            std::string duoi4 = p.sdt.size() > 4 ? p.sdt.substr(p.sdt.size() - 4) : p.sdt;
            char ngan[16];
            std::sprintf(ngan, "#%d", p.id);
            std::sprintf(buf, "#%d  ..%s", p.id, duoi4.c_str());
            chuVua(xa + 5, ya + 10, rong, buf, ngan, MAU_CHU, 14, mau);
            if (caoHang >= 50) {
                std::string gio = inGio(p.batDau) + "-" + inGio(p.ketThuc);
                chuVua(xa + 5, ya + 28, rong, gio, inGio(p.batDau), MAU_CHU, 13, mau);
            }
            if (p.id == tt.ketQua.idPhieu) vienNoiBat(xa, ya + 6, xb, yb - 6);   // phieu vua them
        }

        // TIM_TRONG: danh dau san con trong
        for (int i = 0; i < tt.soSanTrong; i++)
            if (tt.sanTrong[i] == tt.dsSan[s].ma) chu(LE_TRAI + 88, ya + caoHang / 2 - 17, "trong", MAU_OK, 15);
    }
    setcolor(MAU_VIEN);
    rectangle(LE_TRAI, y0, x1, yCuoi);
    line(x0, y0, x0, yCuoi);
    chu(LE_TRAI, yCuoi + 5, "Vien do: phieu vua them.   Net dut do: phieu vua bi bo.", MAU_NOI_BAT, 13);
}
