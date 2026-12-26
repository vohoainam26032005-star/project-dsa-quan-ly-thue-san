// test_core.cpp - Unit test cac giai thuat trong core/ (sap xep, tham lam, quy hoach dong, doc CSV).
#include "kiem_tra.h"
#include "../core/csv.h"
#include "../core/giai_thuat.h"
#include <cstdlib>
#include <fstream>

struct PhanTu {
    int khoa, thuTu;                    // thuTu: vi tri ban dau, de kiem tra tinh on dinh
    bool operator<(const PhanTu& b) const { return khoa < b.khoa; }
};

static bool tangDan(const PhanTu a[], int n) {
    for (int i = 1; i < n; i++) if (a[i] < a[i - 1]) return false;
    return true;
}
static bool onDinh(const PhanTu a[], int n) {
    for (int i = 1; i < n; i++) if (a[i].khoa == a[i - 1].khoa && a[i].thuTu < a[i - 1].thuTu) return false;
    return true;
}

static void testSapXep() {
    const int MAX = 300;
    PhanTu goc[MAX], a[MAX], b[MAX], c[MAX];
    bool dung = true, od = true;
    for (int lan = 0; lan < 300; lan++) {
        int n = lan % MAX;              // co ca n = 0 va n = 1
        for (int i = 0; i < n; i++) {
            goc[i].khoa = lan % 3 == 0 ? i : (lan % 3 == 1 ? n - i : std::rand() % 50);     // tang, giam, ngau nhien
            goc[i].thuTu = i;
            a[i] = b[i] = c[i] = goc[i];
        }
        insertionSort(a, n);
        mergeSort(b, 0, n - 1);
        quickSort(c, 0, n - 1);
        if (!tangDan(a, n) || !tangDan(b, n) || !tangDan(c, n)) dung = false;
        for (int i = 0; i < n; i++) if (a[i].khoa != b[i].khoa || b[i].khoa != c[i].khoa) dung = false;
        if (!onDinh(a, n) || !onDinh(b, n)) od = false;
    }
    KT(dung);
    KT(od);
}

// Vet can 2^n tap con de lay dap an dung
static void vetCan(const UngVien a[], int n, int& nhieuLuot, double& nhieuTien) {
    nhieuLuot = 0;
    nhieuTien = 0;
    for (int mat = 0; mat < (1 << n); mat++) {
        int luot = 0;
        double tien = 0;
        bool ok = true;
        for (int i = 0; i < n && ok; i++) {
            if (!(mat >> i & 1)) continue;
            luot++;
            tien += a[i].tien;
            for (int j = 0; j < i; j++)
                if ((mat >> j & 1) && a[i].batDau < a[j].ketThuc && a[j].batDau < a[i].ketThuc) ok = false;
        }
        if (ok && luot > nhieuLuot) nhieuLuot = luot;
        if (ok && tien > nhieuTien) nhieuTien = tien;
    }
}

// Tap duoc chon khong chong nhau, tra ve so luot va tong tien
static bool tapHopLe(const UngVien a[], int n, int& luot, double& tien) {
    luot = 0;
    tien = 0;
    int truoc = 0;
    for (int i = 0; i < n; i++) {
        if (!a[i].chon) continue;
        if (a[i].batDau < truoc) return false;
        truoc = a[i].ketThuc;
        luot++;
        tien += a[i].tien;
    }
    return true;
}

static void testGoiY() {
    bool dungTL = true, dungQHD = true;
    for (int lan = 0; lan < 2000; lan++) {
        const int n = lan % 11;
        UngVien a[11];
        for (int i = 0; i < n; i++) {
            a[i].id = i;
            a[i].batDau = std::rand() % 20 * 30;
            a[i].ketThuc = a[i].batDau + (1 + std::rand() % 8) * 30;
            a[i].tien = (1 + std::rand() % 20) * 10;
        }
        int nhieuLuot, luot;
        double nhieuTien, tien, opt[12];
        int p[12];
        vetCan(a, n, nhieuLuot, nhieuTien);
        mergeSort(a, 0, n - 1);
        if (thamLam(a, n) != nhieuLuot || !tapHopLe(a, n, luot, tien) || luot != nhieuLuot) dungTL = false;
        if (quyHoachDong(a, n, opt, p) != nhieuTien || !tapHopLe(a, n, luot, tien) || tien != nhieuTien) dungQHD = false;
    }
    KT(dungTL);
    KT(dungQHD);
}

static void testCSV() {
    std::string cot[4];
    tachCot(" DAT , S01,, 05/12 ,thua", cot, 4);
    KT(cot[0] == "DAT" && cot[1] == "S01" && cot[2] == "" && cot[3] == "05/12");
    tachCot("a;b", cot, 4);
    KT(cot[0] == "a" && cot[1] == "b" && cot[2] == "" && cot[3] == "");
    {
        std::ofstream f("tests/tam.csv", std::ios::binary);
        f << "\xEF\xBB\xBFTieu,De\r\n\r\n,,,\r\n  x,1\r\ny,2";       // BOM, dong trong, dong chi co phay, CRLF
    }
    std::ifstream f("tests/tam.csv");
    std::string d;
    int so = 0;
    KT(docDong(f, d, so) && d == "Tieu,De" && so == 1);
    KT(docDong(f, d, so) && d == "x,1" && so == 4);
    KT(docDong(f, d, so) && d == "y,2" && so == 5);
    KT(!docDong(f, d, so));
    f.close();
    std::remove("tests/tam.csv");
}

int main() {
    std::srand(7);
    testSapXep(); testGoiY(); testCSV();
    return tongKet("core/ - sap xep, tham lam, quy hoach dong, CSV");
}
