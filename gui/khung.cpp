// khung.cpp - Khung do hoa chung: cua so, thanh tab 1-5, thanh trang thai,
// ham ve tien ich. Phien C - Nam (tuan 5).
#include "do_hoa.h"

#include <graphics.h>
#include <cmath>
#include <cstdio>
#include <cstring>

int MAU_NEN, MAU_CHU, MAU_CHU_PHU, MAU_VIEN, MAU_NHAN, MAU_OK, MAU_CANH_BAO, MAU_LOI;
int MAU_NOI_BAT, MAU_NEN_NOI_BAT;

static int trangAn = 1;   // trang dang ve (double buffering)

static void khoiTaoMau() {
    MAU_NEN      = COLOR(246, 247, 251);
    MAU_CHU      = COLOR(33, 37, 41);
    MAU_CHU_PHU  = COLOR(110, 117, 128);
    MAU_VIEN     = COLOR(206, 212, 218);
    MAU_NHAN     = COLOR(37, 99, 235);
    MAU_OK       = COLOR(22, 163, 74);
    MAU_CANH_BAO = COLOR(217, 119, 6);
    MAU_LOI      = COLOR(220, 38, 38);
    MAU_NOI_BAT     = COLOR(225, 29, 72);
    MAU_NEN_NOI_BAT = COLOR(255, 228, 230);
}

void moCuaSo() {
    // dbflag = true: co 2 trang, ve len trang an roi moi hien -> khong nhap nhay
    initwindow(RONG_CUA_SO, CAO_CUA_SO, "Quan ly thue san - CTDL & GT", 40, 20, true, true);
    khoiTaoMau();
}

void dongCuaSo() { closegraph(); }

// ------------------------------------------------------------ chu
static int coDangDung = -1;

static void datCoChu(int co) {
    if (co == coDangDung) return;
    settextstyle(GOTHIC_FONT, HORIZ_DIR, 0);   // GOTHIC = Arial; charsize 0 -> dung ti le
    // Ban goc cao 32 px -> nhan ti le co/32. Chieu rong = 0 de Windows tu chon dung ti le chu.
    // (libbgi.a trong thu_vien/ da sua loi chia so nguyen o text.cxx, ban goc bi lam tron ve 0)
    // "co" la co chu danh nghia; nhan 1.3 vi chieu cao o chu cua Windows gom ca khoang trong tren.
    setusercharsize(0, 1, co * 13, 32 * 10);
    coDangDung = co;
}

// outtextxy cua WinBGIm nhan char* (khong const) nen phai chep ra bo dem; chuoi qua dai thi cat bot
static char* cstr(const std::string& s) {
    static char buf[256];
    std::strncpy(buf, s.c_str(), sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';
    return buf;
}

void chu(int x, int y, const std::string& s, int mau, int coChu, int nen) {
    datCoChu(coChu);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    setbkcolor(nen < 0 ? MAU_NEN : nen);
    setcolor(mau);
    outtextxy(x, y, cstr(s));
    setbkcolor(MAU_NEN);
}

void chuGiua(int x, int y, const std::string& s, int mau, int coChu, int nen) {
    chu(x - rongChu(s, coChu) / 2, y, s, mau, coChu, nen);
}

int rongChu(const std::string& s, int coChu) {
    datCoChu(coChu);
    return textwidth(cstr(s));
}

// ------------------------------------------------------------ hinh
void hop(int x1, int y1, int x2, int y2, int mauNen, int mauVien) {
    setfillstyle(SOLID_FILL, mauNen);
    bar(x1, y1, x2, y2);
    setcolor(mauVien);
    setlinestyle(SOLID_LINE, 0, 1);
    rectangle(x1, y1, x2, y2);
}

void vienNoiBat(int x1, int y1, int x2, int y2) {
    setcolor(MAU_NOI_BAT);
    setlinestyle(SOLID_LINE, 0, 3);
    rectangle(x1, y1, x2, y2);
    setlinestyle(SOLID_LINE, 0, 1);
}

void muiTen(int x1, int y1, int x2, int y2, int mau) {
    setcolor(mau);
    setlinestyle(SOLID_LINE, 0, 2);
    line(x1, y1, x2, y2);
    double goc = std::atan2((double)(y2 - y1), (double)(x2 - x1));
    const double L = 10, MO = 0.45;
    int ax = (int)(x2 - L * std::cos(goc - MO)), ay = (int)(y2 - L * std::sin(goc - MO));
    int bx = (int)(x2 - L * std::cos(goc + MO)), by = (int)(y2 - L * std::sin(goc + MO));
    int dinh[8] = {x2, y2, ax, ay, bx, by, x2, y2};
    setfillstyle(SOLID_FILL, mau);
    setlinestyle(SOLID_LINE, 0, 1);
    fillpoly(4, dinh);
}

// Moi khach mot mau (cung SDT -> cung mau) de nhin luoi lich de phan biet
int mauTheoSdt(const std::string& sdt) {
    static const int bang[8][3] = {
        {96, 165, 250}, {52, 211, 153}, {251, 191, 36}, {244, 114, 182},
        {167, 139, 250}, {45, 212, 191}, {251, 146, 60}, {163, 230, 53}};
    unsigned h = 0;
    for (size_t i = 0; i < sdt.size(); i++) h = h * 31 + (unsigned char)sdt[i];
    const int* c = bang[h % 8];
    return COLOR(c[0], c[1], c[2]);
}

std::string inTien(double x) {
    char so[40];
    std::sprintf(so, "%.0f", x);
    std::string s = so;
    for (int i = (int)s.length() - 3; i > 0; i -= 3) s.insert(i, ".");
    return s;
}

// ------------------------------------------------------------ thanh tab + trang thai
static const char* TEN_MAN_HINH[SO_MAN_HINH] = {
    "1  Lich san", "2  Cay AVL/BST", "3  Bang bam", "4  Queue / Stack", "5  DSLK, giai thuat"};

static void veThanhTab(int soManHinh) {
    hop(0, 0, RONG_CUA_SO - 1, CAO_TIEU_DE - 1, COLOR(255, 255, 255), MAU_VIEN);
    chu(20, 10, "QUAN LY THUE SAN", MAU_NHAN, 20, COLOR(255, 255, 255));
    chu(20, 36, "Truc quan hoa cau truc du lieu", MAU_CHU_PHU, 14, COLOR(255, 255, 255));

    int x = 300;
    for (int i = 0; i < SO_MAN_HINH; i++) {
        int w = 162;
        bool chon = (i + 1 == soManHinh);
        int nen = chon ? MAU_NHAN : COLOR(241, 243, 247);
        hop(x, 14, x + w, 50, nen, chon ? MAU_NHAN : MAU_VIEN);
        chuGiua(x + w / 2, 23, TEN_MAN_HINH[i], chon ? COLOR(255, 255, 255) : MAU_CHU, 16, nen);
        x += w + 10;
    }
}

static void veThanhTrangThai(const TrangThaiVe& tt) {
    int y0 = CAO_CUA_SO - CAO_TRANG_THAI;
    int nen = COLOR(255, 255, 255);
    hop(0, y0, RONG_CUA_SO - 1, CAO_CUA_SO - 1, nen, MAU_VIEN);

    char buf[64];
    std::sprintf(buf, "Lenh %d / %d", tt.lenhDaChay, tt.tongSoLenh);
    chu(20, y0 + 12, buf, MAU_CHU, 17, nen);

    // thanh tien do
    int px = 140, pw = 160;
    hop(px, y0 + 16, px + pw, y0 + 28, COLOR(233, 236, 239), MAU_VIEN);
    if (tt.tongSoLenh > 0 && tt.lenhDaChay > 0) {
        setfillstyle(SOLID_FILL, MAU_NHAN);
        bar(px + 1, y0 + 17, px + 1 + (pw - 2) * tt.lenhDaChay / tt.tongSoLenh, y0 + 28);
    }

    std::string lenh = tt.lenhVuaChay.empty() ? "(chua chay lenh nao - bam Space)" : tt.lenhVuaChay;
    chu(330, y0 + 12, "Lenh vua chay:", MAU_CHU_PHU, 16, nen);
    chu(330 + rongChu("Lenh vua chay:", 16) + 10, y0 + 11, lenh, MAU_CHU, 17, nen);

    if (tt.lenhDaChay > 0) {
        int mau = MAU_LOI;
        if (tt.ketQua.ma == KQ_THANH_CONG) mau = MAU_OK;
        else if (tt.ketQua.ma == KQ_VAO_HANG_CHO || tt.ketQua.ma == KQ_KHONG_TIM_THAY) mau = MAU_CANH_BAO;
        setfillstyle(SOLID_FILL, mau);
        fillellipse(336, y0 + 46, 5, 5);
        int co = 17;                                    // thong bao dai thi giam co chu cho vua
        while (co > 11 && rongChu(tt.ketQua.thongBao, co) > RONG_CUA_SO - 350 - 15) co--;
        chu(350, y0 + 37 + (17 - co) / 2, tt.ketQua.thongBao, mau, co, nen);
    }

    chu(20, y0 + 64,
        "[1-5] doi man hinh   [Space] chay lenh tiep theo   [<- ->] doi ngay   [B] doi cay AVL/BST   "
        "[R] chay lai tu dau   [P] chup anh   [Esc] thoat",
        MAU_CHU_PHU, 15, nen);
}

void veManHinh(int soManHinh, const TrangThaiVe& tt, int ngayXem) {
    setactivepage(trangAn);
    setbkcolor(MAU_NEN);
    cleardevice();

    int top = CAO_TIEU_DE, bottom = CAO_CUA_SO - CAO_TRANG_THAI;
    switch (soManHinh) {
        case 1: veManHinhLich(tt, ngayXem, top, bottom); break;
        case 2: veManHinhCay(tt, top, bottom); break;
        case 3: veManHinhBangBam(tt, top, bottom); break;
        case 4: veManHinhQueueStack(tt, top, bottom); break;
        case 5: veManHinhGiaiThuat(tt, top, bottom); break;
    }
    veThanhTab(soManHinh);
    veThanhTrangThai(tt);

    setvisualpage(trangAn);
    trangAn = 1 - trangAn;
}

void chupManHinh(const char* tenFile) {
    // trang vua hien la trang 1 - trangAn
    int dangHien = 1 - trangAn;
    setactivepage(dangHien);
    writeimagefile(tenFile, 0, 0, RONG_CUA_SO - 1, CAO_CUA_SO - 1);
    setactivepage(trangAn);
}

int docPhim() {
    int c = getch();
    if (c == 0) return 1000 + getch();   // phim dac biet: mui ten, F1...
    return c;
}
