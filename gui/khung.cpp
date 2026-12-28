// khung.cpp - Khung chung: cua so, thanh tieu de co 5 tab, thanh trang thai, doc phim va chuot.
// Nam.
#include "do_hoa.h"

#include <graphics.h>
#include <windows.h>

static int trangAn = 1;   // trang dang ve. Ve len trang an roi moi hien ra nen khong nhap nhay.

// ------------------------------------------------------------ nut bam bang chuot
struct Nut { int x1, y1, x2, y2, phim; };       // bam vao nut = go phim tuong ung
static Nut dsNut[16];
static int soNut = 0;

static void themNut(int x1, int y1, int x2, int y2, int phim) {
    if (soNut == 16) return;
    Nut n = {T(x1), T(y1), T(x2), T(y2), phim};
    dsNut[soNut++] = n;
}

// ------------------------------------------------------------ cua so
void moCuaSo(double tiLeEp) {
    // Bao cho Windows biet chuong trinh tu lo ti le man hinh. Khong goi ham nay thi Windows
    // phong to ca cua so nhu mot tam anh (man hinh 125%, 150%) lam chu bi nhoe.
    typedef BOOL (WINAPI *HamDPI)();
    HamDPI ham = (HamDPI)GetProcAddress(GetModuleHandleA("user32.dll"), "SetProcessDPIAware");
    if (ham != NULL) ham();

    double t = tiLeEp;
    int xCuaSo = 0;
    if (t == 0) {
        RECT v;                                                 // vung lam viec, khong tinh thanh taskbar
        SystemParametersInfoA(SPI_GETWORKAREA, 0, &v, 0);
        double tx = (v.right - v.left - 20) / (double)RONG, ty = (v.bottom - v.top - 45) / (double)CAO;
        t = tx < ty ? tx : ty;
        if (t > 1.6) t = 1.6;
        xCuaSo = (int)(v.right - v.left - RONG * t) / 2 - 3;
    }
    datTiLe(t);
    initwindow(T(RONG), T(CAO), "San cau long VND - CTDL & GT", xCuaSo, 0, true, true);
    khoiTaoMau();
}

void dongCuaSo() { closegraph(); }

// ------------------------------------------------------------ thanh tieu de
static const char* TEN_MAN_HINH[SO_MAN_HINH] = {"Sân", "Cây AVL", "Bảng băm", "Queue, Stack", "Giải thuật"};

static void veTieuDe(int soManHinh) {
    hop(0, 0, RONG, 60, CHINH);
    veCau(LE + 14, 28, 32, TRANG);
    chu(LE + 44, 13, "SÂN CẦU LÔNG VND", TRANG, 34, true);

    int x = RONG - LE;                                          // xep cac tab tu phai sang trai
    for (int i = SO_MAN_HINH - 1; i >= 0; i--) {
        bool chon = i + 1 == soManHinh;
        std::string ten = so(i + 1) + "  " + TEN_MAN_HINH[i];
        int w = rongChu(ten, 23, chon) + 32;
        x -= w;
        if (chon) hopBo(x, 11, x + w, 49, 19, TRANG);
        chu(x + 16, 18, ten, chon ? CHINH : COLOR(205, 228, 216), 23, chon);
        themNut(x, 8, x + w, 52, '1' + i);
        x -= 6;
    }
}

// ------------------------------------------------------------ thanh trang thai
// Ve 1 phim bam kieu ban phim, canh phai tai x, tra ve mep trai
static int vePhim(int x, int y, const char* phim, const char* viec, int maPhim) {
    int wViec = rongChu(viec, 19), wPhim = rongChu(phim, 18, true) + 18;
    int xa = x - wViec - 8 - wPhim;
    hopBo(xa, y, xa + wPhim, y + 28, 6, TRANG, VIEN, 1);
    chu(xa + 9, y + 5, phim, CHU, 18, true);
    chu(xa + wPhim + 8, y + 5, viec, CHU_PHU, 19);
    themNut(xa, y - 4, x, y + 32, maPhim);
    return xa - 20;
}

static void veTrangThai(int soManHinh, const TrangThaiVe& tt) {
    int y = CUOI_VUNG;
    hop(0, y, RONG, CAO, COLOR(234, 239, 235));
    hop(0, y, RONG, y + 5, VIEN);                               // tien do: da chay bao nhieu lenh
    if (tt.tongSoLenh > 0) hop(0, y, RONG * tt.lenhDaChay / tt.tongSoLenh, y + 5, NHAN);

    // ---- cac phim dung duoc o man hinh nay
    int x = RONG - LE, yp = y + 32;
    x = vePhim(x, yp, "Esc", "Thoát", 27);
    x = vePhim(x, yp, "R", "Lại từ đầu", 'r');
    if (soManHinh == 2) x = vePhim(x, yp, "B", tt.xemBST ? "Xem AVL" : "Xem BST", 'b');
    if (soManHinh == 1) {
        x = vePhim(x, yp, "↑ ↓", "Giờ", 1000 + KEY_DOWN);
        x = vePhim(x, yp, "← →", "Ngày", 1000 + KEY_RIGHT);
    }
    x = vePhim(x, yp, "Space", "Chạy tiếp", ' ');

    // ---- ket qua lenh vua chay
    if (tt.lenhDaChay == 0) {
        chu(LE, y + 32, "Bấm Space để chạy lệnh đầu tiên", CHU, 26, true);
        return;
    }
    bool ok = tt.ketQua.ma == KQ_THANH_CONG, loi = tt.ketQua.ma == KQ_LOI;
    int mau = ok ? SAN_TRONG : (loi ? LOI : CHO);
    tron(LE + 18, y + 45, 18, mau);
    if (ok) { doan(LE + 10, y + 45, LE + 16, y + 52, TRANG, 3); doan(LE + 16, y + 52, LE + 27, y + 38, TRANG, 3); }
    else chuGiua(LE + 18, y + 32, loi ? "×" : "!", TRANG, 27, true);

    int co = 25, rong = x - LE - 60;                            // cau dai thi giam co chu cho vua
    while (co > 14 && rongChu(tt.ketQua.thongBao, co, true) > rong) co--;
    chu(LE + 50, y + 17 + (25 - co) / 2, tt.ketQua.thongBao, CHU, co, true);
    chu(LE + 50, y + 51, "Lệnh " + so(tt.lenhDaChay) + "/" + so(tt.tongSoLenh) + ":  " + tt.lenhVuaChay, CHU_PHU, 20);
}

// ------------------------------------------------------------ ve ca man hinh
void veManHinh(int soManHinh, const TrangThaiVe& tt, int ngayXem, int gioXem) {
    setactivepage(trangAn);
    soNut = 0;
    hop(0, 0, RONG + 1, CAO + 1, NEN);
    switch (soManHinh) {
        case 1: veManHinhSan(tt, ngayXem, gioXem); break;
        case 2: veManHinhCay(tt); break;
        case 3: veManHinhBangBam(tt); break;
        case 4: veManHinhQueueStack(tt); break;
        case 5: veManHinhGiaiThuat(tt); break;
    }
    veTieuDe(soManHinh);
    veTrangThai(soManHinh, tt);
    setvisualpage(trangAn);
    trangAn = 1 - trangAn;
}

void chupManHinh(const char* tenFile) {
    setactivepage(1 - trangAn);                                 // trang vua hien ra
    writeimagefile(tenFile, 0, 0, T(RONG) - 1, T(CAO) - 1);
    setactivepage(trangAn);
}

// Cho toi khi co phim hoac bam chuot trung mot nut
int docPhim() {
    while (true) {
        if (kbhit()) {
            int c = getch();
            return c == 0 ? 1000 + getch() : c;                 // phim dac biet: 0 roi toi ma phim
        }
        if (ismouseclick(WM_LBUTTONDOWN)) {
            int x, y;
            getmouseclick(WM_LBUTTONDOWN, x, y);
            for (int i = 0; i < soNut; i++)
                if (x >= dsNut[i].x1 && x <= dsNut[i].x2 && y >= dsNut[i].y1 && y <= dsNut[i].y2) return dsNut[i].phim;
        }
        delay(15);
    }
}
