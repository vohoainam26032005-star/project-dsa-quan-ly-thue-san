// bo_chay_lenh_tam.cpp - BAN GIA LAP bo chay lenh, CHI DE TEST GIAO DIEN.
//
// Viec that (doc CSV + bo chay lenh) la cua Vu trong core/. File nay chi giup
// Nam lam man hinh tuan 6 ma khong phai cho. build.bat tu dong:
//   - dung core/bo_chay_lenh.cpp neu file do da co,
//   - neu chua co thi dung file nay.
// Tuan 8 khi ghep A + B + C: XOA file nay.
//
// Dung STL tam (vector, deque) theo dung giao dien include/bo_chay_lenh.h.
#include "../include/bo_chay_lenh.h"

#include <fstream>
#include <vector>
#include <deque>
#include <string>

namespace {

std::string catKhoangTrang(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) a++;
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n')) b--;
    return s.substr(a, b - a);
}

std::vector<std::string> tachDauPhay(const std::string& dong) {
    std::vector<std::string> cot;
    std::string o;
    for (size_t i = 0; i < dong.size(); i++) {
        if (dong[i] == ',' || dong[i] == ';') { cot.push_back(catKhoangTrang(o)); o.clear(); }
        else o += dong[i];
    }
    cot.push_back(catKhoangTrang(o));
    return cot;
}

void boBOM(std::string& s) {
    if (s.size() >= 3 && (unsigned char)s[0] == 0xEF && (unsigned char)s[1] == 0xBB &&
        (unsigned char)s[2] == 0xBF)
        s.erase(0, 3);
}

std::string moTaPhieu(const char* lenh, const PhieuDat& p) {
    return std::string(lenh) + " " + p.maSan + " " + inNgay(p.ngay) + " " +
           inGio(p.batDau) + "-" + inGio(p.ketThuc);
}

} // namespace

// Mot ban ghi hoan tac: 1 lenh DAT/HUY = 1 phan tu stack.
struct BanGhiHoanTac {
    LoaiLenh loai;                 // LENH_DAT hoac LENH_HUY
    PhieuDat phieu;                // phieu vua dat / vua huy
    std::vector<PhieuDat> tuCho;   // HUY: cac phieu tu hang cho duoc xep vao
};

struct BoChayLenh::DuLieu {
    std::vector<San> dsSan;
    std::vector<Lenh> dsLenh;
    size_t viTri;
    int idKe;
    std::vector<PhieuDat> dsPhieu;
    std::deque<PhieuDat> hangCho;          // front = dau deque
    std::vector<BanGhiHoanTac> hoanTac;    // top = cuoi vector
    std::string lenhVuaChay;
    KetQuaLenh ketQua;
    int ngayGanNhat;

    DuLieu() : viTri(0), idKe(1), ngayGanNhat(0) {}

    bool coTrung(const PhieuDat& p) const {
        for (size_t i = 0; i < dsPhieu.size(); i++)
            if (trungGio(dsPhieu[i], p)) return true;
        return false;
    }
    int timPhieu(const std::string& san, int ngay, int batDau) const {
        for (size_t i = 0; i < dsPhieu.size(); i++)
            if (dsPhieu[i].maSan == san && dsPhieu[i].ngay == ngay && dsPhieu[i].batDau == batDau)
                return (int)i;
        return -1;
    }
    void xoaPhieuId(int id) {
        for (size_t i = 0; i < dsPhieu.size(); i++)
            if (dsPhieu[i].id == id) { dsPhieu.erase(dsPhieu.begin() + i); return; }
    }
    bool coSan(const std::string& ma) const {
        for (size_t i = 0; i < dsSan.size(); i++) if (dsSan[i].ma == ma) return true;
        return false;
    }
};

BoChayLenh::BoChayLenh() : d(new DuLieu) {}
BoChayLenh::~BoChayLenh() { delete d; }

bool BoChayLenh::napSan(const char* tenFile) {
    std::ifstream f(tenFile);
    if (!f) return false;
    d->dsSan.clear();
    std::string dong;
    bool dau = true;
    while (std::getline(f, dong)) {
        if (dau) { boBOM(dong); dau = false; continue; }   // bo dong tieu de
        if (catKhoangTrang(dong).empty()) continue;
        std::vector<std::string> c = tachDauPhay(dong);
        San s;
        s.ma = c[0];
        if (c.size() > 1) s.ten = c[1];
        if (c.size() > 2) s.giaGio = std::atoi(c[2].c_str());
        d->dsSan.push_back(s);
    }
    return true;
}

bool BoChayLenh::napLenh(const char* tenFile) {
    std::ifstream f(tenFile);
    if (!f) return false;
    d->dsLenh.clear();
    std::string dong;
    int soDong = 0;
    while (std::getline(f, dong)) {
        soDong++;
        if (soDong == 1) { boBOM(dong); continue; }         // bo dong tieu de
        std::string gon = catKhoangTrang(dong);
        if (gon.empty()) continue;
        std::vector<std::string> c = tachDauPhay(gon);
        c.resize(7);
        Lenh l;
        l.loai = docLoaiLenh(c[0]);
        l.maSan = c[1];
        l.ngay = c[2].empty() ? 0 : docNgay(c[2]);
        l.batDau = c[3].empty() ? 0 : docGio(c[3]);
        l.ketThuc = c[4].empty() ? 0 : docGio(c[4]);
        l.sdt = c[5];
        l.k = std::atoi(c[6].c_str());
        l.dong = soDong;
        // bo cac dau phay thua o cuoi cho dep khi hien thi
        while (!gon.empty() && gon[gon.size() - 1] == ',') gon.erase(gon.size() - 1);
        l.goc = gon;
        d->dsLenh.push_back(l);
    }
    d->viTri = 0;
    return true;
}

bool BoChayLenh::conLenh() const { return d->viTri < d->dsLenh.size(); }

void BoChayLenh::datLai() {
    d->viTri = 0;
    d->idKe = 1;
    d->dsPhieu.clear();
    d->hangCho.clear();
    d->hoanTac.clear();
    d->lenhVuaChay.clear();
    d->ketQua = KetQuaLenh();
    d->ngayGanNhat = 0;
}

KetQuaLenh BoChayLenh::chayLenhTiepTheo() {
    KetQuaLenh kq;
    if (!conLenh()) { kq.thongBao = "Het lenh trong file CSV"; return kq; }
    const Lenh& l = d->dsLenh[d->viTri++];
    d->lenhVuaChay = l.goc;
    if (l.ngay > 0) d->ngayGanNhat = l.ngay;
    char buf[160];

    switch (l.loai) {
    case LENH_DAT: {
        if (!d->coSan(l.maSan) || l.ngay <= 0 || l.batDau < 0 || l.ketThuc <= l.batDau) {
            std::sprintf(buf, "Dong %d: lenh DAT sai du lieu", l.dong);
            kq.thongBao = buf;
            break;
        }
        PhieuDat p;
        p.maSan = l.maSan; p.ngay = l.ngay; p.batDau = l.batDau; p.ketThuc = l.ketThuc; p.sdt = l.sdt;
        p.id = d->idKe++;
        if (d->coTrung(p)) {
            d->hangCho.push_back(p);                      // enqueue
            kq.ma = KQ_VAO_HANG_CHO;
            kq.idPhieu = p.id;
            std::sprintf(buf, "Trung lich -> dua vao hang cho (vi tri %d)", (int)d->hangCho.size());
        } else {
            d->dsPhieu.push_back(p);
            BanGhiHoanTac b; b.loai = LENH_DAT; b.phieu = p;
            d->hoanTac.push_back(b);                      // push
            kq.ma = KQ_THANH_CONG;
            kq.idPhieu = p.id;
            std::sprintf(buf, "Dat thanh cong phieu #%d", p.id);
        }
        kq.thongBao = buf;
        break;
    }
    case LENH_HUY: {
        int i = d->timPhieu(l.maSan, l.ngay, l.batDau);
        if (i < 0) {
            kq.ma = KQ_KHONG_TIM_THAY;
            std::sprintf(buf, "Khong tim thay phieu %s %s %s", l.maSan.c_str(),
                         inNgay(l.ngay).c_str(), inGio(l.batDau).c_str());
            kq.thongBao = buf;
            break;
        }
        BanGhiHoanTac b; b.loai = LENH_HUY; b.phieu = d->dsPhieu[i];
        d->dsPhieu.erase(d->dsPhieu.begin() + i);
        // Nguoi dau hang cho duoc xep vao neu khong con trung
        while (!d->hangCho.empty() && !d->coTrung(d->hangCho.front())) {
            PhieuDat p = d->hangCho.front();
            d->hangCho.pop_front();                       // dequeue
            d->dsPhieu.push_back(p);
            b.tuCho.push_back(p);
        }
        d->hoanTac.push_back(b);
        kq.ma = KQ_THANH_CONG;
        kq.idPhieu = b.tuCho.empty() ? -1 : b.tuCho.back().id;
        if (b.tuCho.empty())
            std::sprintf(buf, "Da huy phieu #%d", b.phieu.id);
        else
            std::sprintf(buf, "Da huy phieu #%d, xep %d phieu tu hang cho", b.phieu.id,
                         (int)b.tuCho.size());
        kq.thongBao = buf;
        break;
    }
    case LENH_UNDO: {
        if (d->hoanTac.empty()) { kq.thongBao = "Stack rong, khong co gi de hoan tac"; break; }
        BanGhiHoanTac b = d->hoanTac.back();
        d->hoanTac.pop_back();                            // pop
        if (b.loai == LENH_DAT) {
            d->xoaPhieuId(b.phieu.id);
            std::sprintf(buf, "Hoan tac: bo phieu #%d vua dat", b.phieu.id);
        } else {
            // tra cac phieu tu hang cho ve dau hang (theo thu tu cu)
            for (int j = (int)b.tuCho.size() - 1; j >= 0; j--) {
                d->xoaPhieuId(b.tuCho[j].id);
                d->hangCho.push_front(b.tuCho[j]);
            }
            d->dsPhieu.push_back(b.phieu);
            std::sprintf(buf, "Hoan tac: khoi phuc phieu #%d da huy", b.phieu.id);
        }
        kq.ma = KQ_THANH_CONG;
        kq.idPhieu = b.phieu.id;
        kq.thongBao = buf;
        break;
    }
    case LENH_TIM: {
        int dem = 0;
        for (size_t i = 0; i < d->dsPhieu.size(); i++) if (d->dsPhieu[i].sdt == l.sdt) dem++;
        kq.ma = dem ? KQ_THANH_CONG : KQ_KHONG_TIM_THAY;
        std::sprintf(buf, "Khach %s co %d phieu dang hieu luc", l.sdt.c_str(), dem);
        kq.thongBao = buf;
        break;
    }
    case LENH_TIM_TRONG:
    case LENH_TOPK:
    case LENH_THONG_KE:
        std::sprintf(buf, "Lenh %s: ban gia lap chua ho tro (tuan 7)", tenLenh(l.loai));
        kq.thongBao = buf;
        break;
    default:
        std::sprintf(buf, "Dong %d: lenh khong hop le", l.dong);
        kq.thongBao = buf;
    }
    d->ketQua = kq;
    return kq;
}

void BoChayLenh::layTrangThaiVe(TrangThaiVe& tt) const {
    tt.soSan = 0;
    for (size_t i = 0; i < d->dsSan.size() && tt.soSan < VE_MAX_SAN; i++) tt.dsSan[tt.soSan++] = d->dsSan[i];
    tt.soPhieu = 0;
    for (size_t i = 0; i < d->dsPhieu.size() && tt.soPhieu < VE_MAX_PHIEU; i++)
        tt.dsPhieu[tt.soPhieu++] = d->dsPhieu[i];

    tt.soCho = (int)d->hangCho.size();
    for (int i = 0; i < tt.soCho && i < VE_MAX_CHO; i++) tt.hangCho[i] = d->hangCho[i];

    tt.soHoanTac = (int)d->hoanTac.size();
    for (int i = 0; i < tt.soHoanTac && i < VE_MAX_STACK; i++) {
        const BanGhiHoanTac& b = d->hoanTac[d->hoanTac.size() - 1 - i];   // [0] = top
        tt.hoanTac[i].moTa = moTaPhieu(b.loai == LENH_DAT ? "DAT" : "HUY", b.phieu);
        if (!b.tuCho.empty()) {
            char them[24];
            std::sprintf(them, " (+%d tu cho)", (int)b.tuCho.size());
            tt.hoanTac[i].moTa += them;
        }
    }

    tt.lenhDaChay = (int)d->viTri;
    tt.tongSoLenh = (int)d->dsLenh.size();
    tt.lenhVuaChay = d->lenhVuaChay;
    tt.ketQua = d->ketQua;
    tt.ngayGanNhat = d->ngayGanNhat;
}
