// hinh_ve.cpp - Cac hinh theo chu de san cau long: mat san, nguoi choi, qua cau, mat troi, mat trang.
// Nam. Chi dung cac ham trong ve_co_ban.cpp.
#include "do_hoa.h"

#include <graphics.h>
#include <cmath>

// San that dai 13,40 m, rong 6,10 m. Cac vach duoi day dung kich thuoc that, tinh bang cm.
void veSan(int x1, int y1, int x2, int y2, int mauSan) {
    hopBo(x1, y1, x2, y2, 8, mauSan);
    int le = (y2 - y1) / 11 + 2;                    // phan san ngoai vach
    int xa = x1 + le, xb = x2 - le, ya = y1 + le, yb = y2 - le;
    int w = xb - xa, h = yb - ya, xg = (xa + xb) / 2, yg = (ya + yb) / 2;
    int bien = h * 46 / 610;                        // vach bien don cach bien doi 46 cm
    int cuoi = w * 76 / 1340;                       // vach giao cau xa danh doi cach vach cuoi san 76 cm
    int gan = w * 198 / 1340;                       // vach giao cau gan cach luoi 198 cm
    int v = COLOR(232, 240, 235);
    doan(xa, ya, xb, ya, v);  doan(xa, yb, xb, yb, v);
    doan(xa, ya, xa, yb, v);  doan(xb, ya, xb, yb, v);
    doan(xa, ya + bien, xb, ya + bien, v);  doan(xa, yb - bien, xb, yb - bien, v);
    doan(xa + cuoi, ya, xa + cuoi, yb, v);  doan(xb - cuoi, ya, xb - cuoi, yb, v);
    doan(xg - gan, ya, xg - gan, yb, v);    doan(xg + gan, ya, xg + gan, yb, v);
    doan(xa, yg, xg - gan, yg, v);          doan(xg + gan, yg, xb, yg, v);
    doan(xg, ya - 3, xg, yb + 3, TRANG, 3);         // luoi
}

void veNguoi(int x, int yChan, int cao, int mauAo) {
    int dau = cao * 17 / 100;                       // ban kinh dau
    int vai = cao * 24 / 100;                       // nua be rong vai
    int da = COLOR(250, 214, 178);
    int yVai = yChan - cao + 2 * dau + 1;
    hopBo(x - vai, yVai, x + vai, yChan, vai * 3 / 4, mauAo, TRANG, 1);
    tron(x, yChan - cao + dau, dau, da, TRANG, 1);
}

void veCau(int x, int y, int co, int mau) {
    int dinh[10] = {T(x - co / 2), T(y - co / 2), T(x + co / 2), T(y - co / 2),
                    T(x + co / 6), T(y + co / 4), T(x - co / 6), T(y + co / 4), T(x - co / 2), T(y - co / 2)};
    setcolor(mau);
    setfillstyle(SOLID_FILL, mau);
    setlinestyle(SOLID_LINE, 0, 1);
    fillpoly(5, dinh);
    for (int i = -1; i <= 1; i++) doan(x + i * co / 12, y + co / 5, x + i * co / 4, y - co / 2, CHINH);
    tron(x, y + co * 3 / 8, co / 5, NHAN);
}

void veMatTroi(int x, int y, int r) {
    int mau = COLOR(240, 160, 20);
    for (int i = 0; i < 8; i++) {
        double g = i * 3.14159265 / 4;
        doan((int)(x + (r + 3) * std::cos(g)), (int)(y + (r + 3) * std::sin(g)),
             (int)(x + (r + 6) * std::cos(g)), (int)(y + (r + 6) * std::sin(g)), mau, 2);
    }
    tron(x, y, r, mau);
}

void veMatTrang(int x, int y, int r, int mauNen) {
    tron(x, y, r, COLOR(84, 98, 170));
    tron(x + r / 2 + 1, y - r / 3, r * 4 / 5, mauNen);      // che bot mot phan cho thanh trang khuyet
}

void veKhach(int x, int y, int r, const std::string& sdt, const std::string& ten) {
    tron(x, y, r, mauKhach(sdt), TRANG, 2);
    // chu cai dau cua ten goi (mot ky tu UTF-8 co the dai nhieu byte), khach chua co ten thi 2 so cuoi
    std::string s;
    if (ten == "") s = sdt.length() > 2 ? sdt.substr(sdt.length() - 2) : sdt;
    else {
        std::string goi = tenNgan(ten, sdt);
        int n = 1;
        while (n < (int)goi.length() && ((unsigned char)goi[n] & 0xC0) == 0x80) n++;
        s = goi.substr(0, n);
    }
    int co = r * (ten == "" ? 11 : 13) / 10;
    chuGiua(x, y - co / 2 - 1, s, TRANG, co, true);
}

int veNhanHSSV(int x, int y, bool giua) {
    int w = rongChu("HSSV", 14, true) + 12;
    if (giua) x -= w / 2;
    hopBo(x, y, x + w, y + 18, 9, COLOR(84, 98, 170));
    chu(x + 6, y + 2, "HSSV", TRANG, 14, true);
    return w;
}
