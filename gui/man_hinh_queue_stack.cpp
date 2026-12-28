// man_hinh_queue_stack.cpp - Man hinh 4: hang cho (Queue) va hoan tac (Stack). Nam.
//
// Queue: khach xep hang truoc san, nguoi dung dau (FRONT) duoc xet truoc.
//        DAT bi trung gio -> enqueue o REAR; HUY lam trong san -> dequeue o FRONT.
// Stack: chong the, the tren cung (TOP) duoc lay ra truoc. DAT, HUY -> push; UNDO -> pop.
#include "do_hoa.h"

#include <graphics.h>

static void veQueue(const TrangThaiVe& tt, int x1, int x2) {
    chu(x1, DAU_VUNG + 10, "Hàng chờ (Queue)", CHU, 36, true);
    chuPhai(x2, DAU_VUNG + 18, "vào trước ra trước", CHU_PHU, 24);

    int yChan = DAU_VUNG + 390;                                 // mat dat, cho nguoi dung
    int xs = x1, ws = 220;                                      // san o dau hang
    veSan(xs, yChan - 118, xs + ws, yChan - 10, SAN_BAN);
    if (tt.soCho == 0) {
        chu(xs + ws + 60, yChan - 82, "Không có ai chờ", CHU_PHU, 30);
        return;
    }
    chuGiua(xs + ws / 2, yChan + 6, tt.hangCho[0].maSan + " đang bận", CHU, 23, true);

    int o = 132, x0 = xs + ws + 44;
    int toiDa = (x2 - x0) / o;
    int soVe = tt.soCho < VE_MAX_CHO ? tt.soCho : VE_MAX_CHO;
    if (tt.soCho > toiDa) soVe = toiDa - 1;                     // chua cho cho "+N"
    for (int i = 0; i < soVe; i++) {
        const PhieuDat& p = tt.hangCho[i];
        int x = x0 + i * o + o / 2;
        bool vua = tt.ketQua.ma == KQ_VAO_HANG_CHO && p.id == tt.ketQua.idPhieu;
        veNguoi(x, yChan - 10, 108, mauKhach(p.sdt));
        chuGiua(x, yChan - 45, "#" + so(p.id), TRANG, 24, true);
        hopBo(x - o / 2 + 4, yChan + 4, x + o / 2 - 4, yChan + 88, 10, vua ? NHAN_NHAT : TRANG, vua ? NHAN : VIEN, vua ? 3 : 1);
        chuGiua(x, yChan + 10, tenNgan(tt, p.sdt), CHU, 23, true);
        chuGiua(x, yChan + 34, inKhoang(p), CHU, 19);
        chuGiua(x, yChan + 58, p.maSan + ", " + inNgay(p.ngay), CHU_PHU, 19);
        if (i > 0) muiTen(x - o / 2 + 14, yChan - 62, x - o / 2 - 14, yChan - 62, CHU_PHU);      // di ve phia san
    }
    if (tt.soCho > soVe) chuGiua(x0 + soVe * o + o / 2, yChan - 70, "+" + so(tt.soCho - soVe), CHU_PHU, 40, true);

    // hai dau hang
    int xF = x0 + o / 2, xR = x0 + (soVe - 1) * o + o / 2, yn = yChan - 178;
    chuGiua(xF, yn, soVe == 1 ? "FRONT = REAR" : "FRONT", CHINH, 24, true);
    muiTen(xF, yn + 26, xF, yn + 48, CHINH, 3);
    if (soVe > 1) {
        chuGiua(xR, yn, "REAR", CHO, 24, true);
        muiTen(xR, yn + 26, xR, yn + 48, CHO, 3);
    }
}

static void veStack(const TrangThaiVe& tt, int x1, int x2) {
    chu(x1, DAU_VUNG + 10, "Hoàn tác (Stack)", CHU, 36, true);
    chuPhai(x2, DAU_VUNG + 18, "vào sau ra trước", CHU_PHU, 24);

    int yDay = CUOI_VUNG - 26, o = 45, xa = x1 + 78, xb = x2 - 8;
    int toiDa = (yDay - DAU_VUNG - 90) / o;
    int soVe = tt.soHoanTac < VE_MAX_STACK ? tt.soHoanTac : VE_MAX_STACK;
    if (soVe > toiDa) soVe = toiDa;
    // hop dung mo o tren
    int yMieng = yDay - o * toiDa - 14;
    doan(xa - 8, yMieng, xa - 8, yDay + 6, CHINH, 4);
    doan(xb + 8, yMieng, xb + 8, yDay + 6, CHINH, 4);
    doan(xa - 8, yDay + 6, xb + 8, yDay + 6, CHINH, 4);
    if (tt.soHoanTac == 0) { chuGiua((xa + xb) / 2, yDay - 40, "Rỗng", CHU_PHU, 26); return; }

    bool vuaPush = (tt.loaiVuaChay == LENH_DAT || tt.loaiVuaChay == LENH_HUY) &&
                   (tt.ketQua.ma == KQ_THANH_CONG || tt.ketQua.ma == KQ_VAO_HANG_CHO);
    for (int i = 0; i < soVe; i++) {                            // hoanTac[0] la top, ve tren cung
        const MucHoanTac& m = tt.hoanTac[i];
        int y = yDay - o * (soVe - i);
        bool top = i == 0;
        hopBo(xa, y + 2, xb, y + o - 2, 8, top ? NHAN_NHAT : TRANG, top ? NHAN : VIEN, top ? 2 : 1);
        bool dat = m.loai == LENH_DAT;
        int w = 58;
        hopBo(xa + 7, y + 9, xa + 7 + w, y + o - 9, 6, dat ? SAN_TRONG : LOI);
        chuGiua(xa + 7 + w / 2, y + 12, dat ? "ĐẶT" : "HỦY", TRANG, 20, true);
        chu(xa + 76, y + 10, "#" + so(m.phieu.id) + "  " + m.phieu.maSan, CHU, 23, true);
        chu(xa + 182, y + 11, inKhoang(m.phieu), CHU, 21);
        if (m.vaoCho) chuPhai(xb - 12, y + 12, "vào chờ", CHO, 19);
        else if (m.soTuCho > 0) chuPhai(xb - 12, y + 12, "+" + so(m.soTuCho) + " từ chờ", CHO, 19);
    }
    int yt = yDay - o * soVe + o / 2;
    chu(x1, yt - 13, "TOP", CHO, 25, true);
    muiTen(x1 + 50, yt, xa - 12, yt, CHO, 3);
    if (vuaPush) chuGiua((xa + xb) / 2, yMieng - 24, "push", CHO, 24, true);
    else if (tt.loaiVuaChay == LENH_UNDO && tt.ketQua.ma == KQ_THANH_CONG)
        chuGiua((xa + xb) / 2, yMieng - 24, "pop", CHO, 24, true);
    if (tt.soHoanTac > soVe) chu(x1, yDay - 24, "+" + so(tt.soHoanTac - soVe), CHU_PHU, 22);
}

void veManHinhQueueStack(const TrangThaiVe& tt) {
    int giua = 892;
    veQueue(tt, LE, giua - 30);
    doan(giua, DAU_VUNG + 16, giua, CUOI_VUNG - 20, VIEN);
    veStack(tt, giua + 24, RONG - LE);
}
