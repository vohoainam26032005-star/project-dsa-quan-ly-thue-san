// man_hinh_queue_stack.cpp - Man hinh 4: hang cho (Queue) va hoan tac (Stack).
// Phien C - Nam (tuan 6).
//
// Queue: cac o nam ngang, mui ten tu front -> rear (FIFO).
//        DAT bi trung lich -> enqueue o rear; HUY giai phong gio -> dequeue o front.
// Stack: cac o chong len nhau, top o tren cung (LIFO).
//        Moi lenh DAT, HUY -> push; UNDO -> pop.
#include "do_hoa.h"

#include <graphics.h>
#include <cstdio>


static void veNhanMui(int x, int yNhan, int yMui, const char* nhan, int mau) {
    chuGiua(x, yNhan, nhan, mau, 15);
    muiTen(x, yNhan + 18, x, yMui, mau);
}

static void veQueue(const TrangThaiVe& tt, int top, int bottom) {
    int trang = COLOR(255, 255, 255);
    chu(40, top + 14, "Hang cho (Queue) - vao o REAR, ra o FRONT", MAU_CHU, 22);
    chu(40, top + 42, "DAT bi trung lich -> enqueue.  HUY lam trong gio -> xet lan luot tu front, ai xep duoc thi xep (dequeue).",
        MAU_CHU_PHU, 15);

    int yHop = top + 110, caoHop = 78, rongHop = 150, khe = 34;
    int x = 40;
    if (tt.soCho == 0) {
        hop(40, yHop, 40 + 360, yHop + caoHop, trang, MAU_VIEN);
        chuGiua(40 + 180, yHop + 28, "Hang cho rong", MAU_CHU_PHU, 18, trang);
        return;
    }
    int toiDa = (RONG_CUA_SO - 80 + khe) / (rongHop + khe);
    int soVe = tt.soCho;
    if (soVe > VE_MAX_CHO) soVe = VE_MAX_CHO;
    bool cat = soVe > toiDa;
    if (cat) soVe = toiDa - 1;       // chua cho o "+N"

    char buf[64];
    for (int i = 0; i < soVe; i++) {
        const PhieuDat& p = tt.hangCho[i];
        int nen = COLOR(255, 247, 237);
        hop(x, yHop, x + rongHop, yHop + caoHop, nen, MAU_CANH_BAO);
        std::sprintf(buf, "#%d  %s  %s", p.id, p.maSan.c_str(), inNgay(p.ngay).c_str());
        chu(x + 8, yHop + 8, buf, MAU_CHU, 15, nen);
        chu(x + 8, yHop + 30, inGio(p.batDau) + " - " + inGio(p.ketThuc), MAU_CHU, 15, nen);
        chu(x + 8, yHop + 52, p.sdt, MAU_CHU_PHU, 14, nen);
        // vua enqueue: phan tu cuoi hang duoc to vien
        if (tt.ketQua.ma == KQ_VAO_HANG_CHO && p.id == tt.ketQua.idPhieu)
            vienNoiBat(x, yHop, x + rongHop, yHop + caoHop);
        if (i + 1 < soVe || cat) muiTen(x + rongHop + 3, yHop + caoHop / 2, x + rongHop + khe - 3, yHop + caoHop / 2, MAU_CHU_PHU);
        x += rongHop + khe;
    }
    if (cat) {
        hop(x, yHop, x + rongHop, yHop + caoHop, trang, MAU_VIEN);
        std::sprintf(buf, "+%d phan tu", tt.soCho - soVe);
        chuGiua(x + rongHop / 2, yHop + 28, buf, MAU_CHU_PHU, 16, trang);
    }

    int xFront = 40 + rongHop / 2;
    int xRear = 40 + (soVe - 1) * (rongHop + khe) + rongHop / 2;
    if (cat) xRear = x + rongHop / 2;
    veNhanMui(xFront, yHop - 44, yHop - 2, "FRONT", MAU_NHAN);
    if (xRear != xFront) veNhanMui(xRear, yHop - 44, yHop - 2, "REAR", MAU_CANH_BAO);
    else chu(xFront + 30, yHop - 44, "= REAR", MAU_CANH_BAO, 15);

    std::sprintf(buf, "So phan tu: %d", tt.soCho);
    chu(40, yHop + caoHop + 12, buf, MAU_CHU_PHU, 15);
}

static void veStack(const TrangThaiVe& tt, int top, int bottom) {
    int trang = COLOR(255, 255, 255);
    chu(40, top + 10, "Hoan tac (Stack) - push / pop o TOP", MAU_CHU, 22);
    chu(40, top + 38, "Moi lenh DAT, HUY -> push.  UNDO -> pop phan tu tren cung va lam nguoc lai.",
        MAU_CHU_PHU, 15);

    int caoO = 30, rongO = 430, xO = 150;
    int yDay = bottom - 14;                       // day cua "coc"
    int yDinhVung = top + 70;
    int soToiDa = (yDay - yDinhVung) / caoO;
    int soVe = tt.soHoanTac;
    if (soVe > VE_MAX_STACK) soVe = VE_MAX_STACK;
    bool cat = soVe > soToiDa;
    if (cat) soVe = soToiDa - 1;

    // thanh coc (mo o tren)
    setcolor(MAU_CHU_PHU);
    setlinestyle(SOLID_LINE, 0, 3);
    int yMieng = yDay - caoO * (soVe + (cat ? 1 : 0)) - 18;
    if (yMieng > yDay - caoO - 18) yMieng = yDay - caoO - 18;
    line(xO - 6, yMieng, xO - 6, yDay + 4);
    line(xO - 6, yDay + 4, xO + rongO + 6, yDay + 4);
    line(xO + rongO + 6, yDay + 4, xO + rongO + 6, yMieng);
    setlinestyle(SOLID_LINE, 0, 1);

    if (tt.soHoanTac == 0) {
        chuGiua(xO + rongO / 2, yDay - caoO + 6, "Stack rong", MAU_CHU_PHU, 16);
        return;
    }
    // DAT duoc xep, DAT vao hang cho va HUY deu push 1 ban ghi
    bool vuaPush = (tt.loaiVuaChay == LENH_DAT || tt.loaiVuaChay == LENH_HUY) &&
                   (tt.ketQua.ma == KQ_THANH_CONG || tt.ketQua.ma == KQ_VAO_HANG_CHO);
    // hoanTac[0] la top -> ve tu duoi len: phan tu duoi cung la hoanTac[soVe-1]
    char buf[48];
    int y = yDay;
    if (cat) {
        y -= caoO;
        hop(xO, y + 2, xO + rongO, y + caoO - 2, trang, MAU_VIEN);
        std::sprintf(buf, "... con %d phan tu ben duoi", tt.soHoanTac - soVe);
        chuGiua(xO + rongO / 2, y + 8, buf, MAU_CHU_PHU, 14, trang);
    }
    for (int i = soVe - 1; i >= 0; i--) {
        y -= caoO;
        bool laTop = (i == 0);
        int nen = laTop ? COLOR(219, 234, 254) : trang;
        hop(xO, y + 2, xO + rongO, y + caoO - 2, nen, laTop ? MAU_NHAN : MAU_VIEN);
        chu(xO + 10, y + 5, tt.hoanTac[i].moTa, MAU_CHU, 15, nen);
        if (laTop && vuaPush)
            vienNoiBat(xO, y + 2, xO + rongO, y + caoO - 2);
        if (laTop) {
            chu(xO - 110, y + 6, "TOP", MAU_NHAN, 17);
            muiTen(xO - 66, y + caoO / 2, xO - 10, y + caoO / 2, MAU_NHAN);
        }
    }
    if (vuaPush) chu(xO + rongO + 30, yDay - 50, "Vua PUSH 1 phan tu", MAU_NOI_BAT, 16);
    else if (tt.loaiVuaChay == LENH_UNDO && tt.ketQua.ma == KQ_THANH_CONG)
        chu(xO + rongO + 30, yDay - 50, "Vua POP 1 phan tu (UNDO)", MAU_NOI_BAT, 16);
    std::sprintf(buf, "So phan tu: %d", tt.soHoanTac);
    chu(xO + rongO + 30, yDay - 20, buf, MAU_CHU_PHU, 15);
}

void veManHinhQueueStack(const TrangThaiVe& tt, int top, int bottom) {
    int giua = top + 250;
    veQueue(tt, top, giua);
    setcolor(MAU_VIEN);
    line(40, giua, RONG_CUA_SO - 40, giua);
    veStack(tt, giua + 6, bottom);
}
