// ve_co_ban.cpp - Cac ham ve co ban: chu, hop bo goc, hinh tron, mui ten. Nam.
//
// Moi ham nhan toa do thiet ke (khung 1440 x 840) roi doi ra pixel bang T().
#include "do_hoa.h"

#include <graphics.h>
#include <cmath>
#include <cstdio>
#include <cstring>

int NEN, TRANG, CHU, CHU_PHU, VIEN, CHINH, CHINH_NHAT, SAN_TRONG, SAN_BAN, NHAN, NHAN_NHAT, LOI, CHO, CHO_NHAT;

void khoiTaoMau() {
    NEN        = COLOR(245, 247, 244);
    TRANG      = COLOR(254, 254, 254);
    CHU        = COLOR(28, 38, 34);
    CHU_PHU    = COLOR(98, 110, 104);
    VIEN       = COLOR(208, 215, 210);
    CHINH      = COLOR(15, 81, 60);         // xanh la dam: thanh tieu de
    CHINH_NHAT = COLOR(220, 238, 228);
    SAN_TRONG  = COLOR(47, 143, 98);        // mat san khi trong
    SAN_BAN    = COLOR(58, 94, 128);        // mat san khi co khach
    NHAN       = COLOR(234, 138, 0);        // cam: phan tu vua thao tac
    NHAN_NHAT  = COLOR(255, 236, 200);
    LOI        = COLOR(200, 40, 40);
    CHO        = COLOR(180, 83, 9);         // hang cho
    CHO_NHAT   = COLOR(255, 243, 224);
}

// ------------------------------------------------------------ ti le
static double tiLe = 1;
void datTiLe(double t) { tiLe = t; }
int T(int v) { return (int)std::floor(v * tiLe + 0.5); }

// ------------------------------------------------------------ chu
// outtextxy nhan char* (khong const) nen phai chep ra bo dem
static char* cstr(const std::string& s) {
    static char buf[512];
    std::strncpy(buf, s.c_str(), sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';
    return buf;
}

// TRIPLEX_FONT = Times New Roman, BOLD_FONT = Times New Roman dam (thu_vien/winbgim/src/text.cxx).
// Font goc cao 31 (thuong) va 32 (dam) pixel nen nhan voi ti le co / 31, co / 32.
static void datFont(int co, bool dam) {
    settextstyle(dam ? BOLD_FONT : TRIPLEX_FONT, HORIZ_DIR, 0);
    setusercharsize(0, 1, T(co), dam ? 32 : 31);
}

void chu(int x, int y, const std::string& s, int mau, int co, bool dam) {
    datFont(co, dam);
    settextjustify(LEFT_TEXT, TOP_TEXT);
    setcolor(mau);
    outtextxy(T(x), T(y), cstr(s));
}

int rongChu(const std::string& s, int co, bool dam) {
    datFont(co, dam);
    return (int)std::ceil(textwidth(cstr(s)) / tiLe);
}

void chuGiua(int x, int y, const std::string& s, int mau, int co, bool dam) {
    chu(x - rongChu(s, co, dam) / 2, y, s, mau, co, dam);
}

void chuPhai(int x, int y, const std::string& s, int mau, int co, bool dam) {
    chu(x - rongChu(s, co, dam), y, s, mau, co, dam);
}

// ------------------------------------------------------------ hinh
static void thanh(int x1, int y1, int x2, int y2) { if (x2 > x1 && y2 > y1) bar(x1, y1, x2, y2); }   // toa do pixel

void hop(int x1, int y1, int x2, int y2, int mau) {
    setfillstyle(SOLID_FILL, mau);
    thanh(T(x1), T(y1), T(x2), T(y2));
}

// Tron mau diem anh (x, y) voi mau moi theo ti le a, de vien cong khong bi rang cua
static void tronMau(int x, int y, int mau, double a) {
    int cu = getpixel(x, y);
    if (cu == -1) return;                                   // ngoai cua so
    int r = (int)(RED_VALUE(cu) * (1 - a) + RED_VALUE(mau) * a);
    int g = (int)(GREEN_VALUE(cu) * (1 - a) + GREEN_VALUE(mau) * a);
    int b = (int)(BLUE_VALUE(cu) * (1 - a) + BLUE_VALUE(mau) * a);
    putpixel(x, y, COLOR(r, g, b));
}

// Hop bo goc tinh bang pixel. Hinh tron la hop bo goc co r = nua canh.
// Tung dong ngang: phan ben trong to bang bar, hai diem o mep tron mau theo khoang cach toi cung tron.
static void hopBoPixel(int x1, int y1, int x2, int y2, int r, int mau) {
    int m = (x2 - x1 < y2 - y1 ? x2 - x1 : y2 - y1) / 2;
    if (r > m) r = m;
    setfillstyle(SOLID_FILL, mau);
    thanh(x1, y1 + r, x2, y2 - r);
    for (int i = 0; i < r; i++) {
        double dy = r - i - 0.5;
        int dac = r;                                        // cot dau tien nam han trong cung tron
        for (int j = r - 1; j >= 0; j--) {
            double dx = r - j - 0.5, a = r - std::sqrt(dx * dx + dy * dy) + 0.5;
            if (a >= 1) { dac = j; continue; }
            if (a <= 0) break;
            tronMau(x1 + j, y1 + i, mau, a);      tronMau(x2 - 1 - j, y1 + i, mau, a);
            tronMau(x1 + j, y2 - 1 - i, mau, a);  tronMau(x2 - 1 - j, y2 - 1 - i, mau, a);
        }
        thanh(x1 + dac, y1 + i, x2 - dac, y1 + i + 1);
        thanh(x1 + dac, y2 - 1 - i, x2 - dac, y2 - i);
    }
}

void hopBo(int x1, int y1, int x2, int y2, int r, int mau, int mauVien, int day) {
    int d = 0;
    if (mauVien != -1) {                                    // co vien: ve hop mau vien roi ve hop nho hon ben trong
        d = T(day) < 1 ? 1 : T(day);
        hopBoPixel(T(x1), T(y1), T(x2), T(y2), T(r), mauVien);
    }
    hopBoPixel(T(x1) + d, T(y1) + d, T(x2) - d, T(y2) - d, T(r) > d ? T(r) - d : 0, mau);
}

void tron(int x, int y, int r, int mau, int mauVien, int day) { hopBo(x - r, y - r, x + r, y + r, r, mau, mauVien, day); }

void doan(int x1, int y1, int x2, int y2, int mau, int day) {
    setcolor(mau);
    setlinestyle(SOLID_LINE, 0, T(day) < 1 ? 1 : T(day));
    line(T(x1), T(y1), T(x2), T(y2));
}

void khungDut(int x1, int y1, int x2, int y2, int mau) {
    setcolor(mau);
    setlinestyle(DASHED_LINE, 0, 2);
    rectangle(T(x1), T(y1), T(x2), T(y2));
    setlinestyle(SOLID_LINE, 0, 1);
}

static int lamTron(double v) { return (int)std::floor(v + 0.5); }

void muiTen(int x1, int y1, int x2, int y2, int mau, int day) {
    double goc = std::atan2((double)(y2 - y1), (double)(x2 - x1));
    const double L = 11, MO = 0.42;
    int xc = lamTron(x2 - 8 * std::cos(goc)), yc = lamTron(y2 - 8 * std::sin(goc));     // than dung truoc dau mui ten
    doan(x1, y1, xc, yc, mau, day);
    int dinh[8] = {T(x2), T(y2),
                   T(lamTron(x2 - L * std::cos(goc - MO))), T(lamTron(y2 - L * std::sin(goc - MO))),
                   T(lamTron(x2 - L * std::cos(goc + MO))), T(lamTron(y2 - L * std::sin(goc + MO))), T(x2), T(y2)};
    setfillstyle(SOLID_FILL, mau);
    setlinestyle(SOLID_LINE, 0, 1);
    fillpoly(4, dinh);
}

// ------------------------------------------------------------ tien ich
std::string so(int x) {
    char buf[16];
    std::sprintf(buf, "%d", x);
    return buf;
}

std::string inTien(double x) {
    char buf[40];
    std::sprintf(buf, "%.0f", x);
    std::string s = buf;
    for (int i = (int)s.length() - 3; i > 0; i -= 3) s.insert(i, ".");
    return s + "đ";
}

std::string inKhoang(const PhieuDat& p) { return inGio(p.batDau) + " - " + inGio(p.ketThuc); }

// Cung SDT thi cung mau: bam SDT ra mot trong 10 mau
int mauKhach(const std::string& sdt) {
    static const int bang[10][3] = {
        {37, 99, 235}, {204, 51, 51}, {202, 118, 8}, {124, 58, 200}, {14, 131, 154},
        {200, 48, 120}, {92, 130, 20}, {84, 84, 200}, {150, 84, 40}, {70, 90, 110}};
    unsigned h = 0;
    for (int i = 0; i < (int)sdt.length(); i++) h = h * 6 + (unsigned char)sdt[i];
    const int* c = bang[h % 10];
    return COLOR(c[0], c[1], c[2]);
}

const KhachVe* timKhach(const TrangThaiVe& tt, const std::string& sdt) {
    for (int i = 0; i < tt.soKhachVe; i++) if (tt.khach[i].sdt == sdt) return &tt.khach[i];
    return NULL;
}

// Ten goi la tu cuoi cung: "Nguyen Van An" -> "An"
std::string tenNgan(const std::string& ten, const std::string& sdt) {
    if (ten != "") return ten.substr(ten.find_last_of(' ') + 1);        // khong co dau cach: npos + 1 = 0
    return sdt.length() > 4 ? ".." + sdt.substr(sdt.length() - 4) : sdt;
}

std::string tenNgan(const TrangThaiVe& tt, const std::string& sdt) {
    const KhachVe* k = timKhach(tt, sdt);
    return tenNgan(k == NULL ? "" : k->ten, sdt);
}
