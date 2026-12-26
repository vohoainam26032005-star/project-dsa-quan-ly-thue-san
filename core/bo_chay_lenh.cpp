// bo_chay_lenh.cpp - Bo chay lenh: moi dong trong lenh.csv la mot thao tac tren cac cau truc du lieu.
// Phien B - Vu. Dung cac kieu du lieu trong ds/, khong dung STL container.
//
//   San             AVL<SanLich>              tim san theo ma O(log s)
//   Lich tung san   DynamicArray<OLich>       sap xep theo (ngay, gio bat dau), kiem tra trung O(log k)
//   Phieu dat       DList<PhieuDat>           go nut khi huy O(1)
//   Khach           HashTable<Khach>          tra SDT O(1) trung binh
//   Hang cho        Queue<PhieuDat>           den truoc duoc xet truoc
//   Hoan tac        Stack<BanGhi>             lam sau hoan tac truoc
//   Top k khach     MinHeap<KhachTop>         O(n log k)
#include "../include/bo_chay_lenh.h"
#include "../ds/AVL.h"
#include "../ds/DList.h"
#include "../ds/DynamicArray.h"
#include "../ds/HashTable.h"
#include "../ds/MinHeap.h"
#include "../ds/Queue.h"
#include "../ds/Stack.h"
#include "csv.h"
#include "giai_thuat.h"

using namespace std;

// ================================================================ Kieu dung rieng trong core/

typedef DList<PhieuDat>::Node NutPhieu;

// Mot o trong lich cua san: khoa (ngay, gio bat dau) va con tro toi phieu trong DSLK
struct OLich {
    int ngay, batDau;
    NutPhieu* nut;
    OLich(int ng = 0, int bd = 0, NutPhieu* p = NULL) : ngay(ng), batDau(bd), nut(p) {}
    bool operator<(const OLich& b) const {
        if (ngay != b.ngay) return ngay < b.ngay;
        return batDau < b.batDau;
    }
};

// San kem lich dat (ke thua San nen dung lai khoa() va toan tu <)
struct SanLich : public San {
    DynamicArray<OLich> lich;
};

// Mot ban ghi hoan tac
struct BanGhi {
    LoaiLenh loai;                  // LENH_DAT hoac LENH_HUY
    bool vaoCho;                    // DAT: phieu bi trung nen da vao hang cho
    PhieuDat phieu;                 // phieu vua dat / vua huy
    DynamicArray<PhieuDat> tuCho;   // HUY: cac phieu lay tu hang cho xep vao san
    BanGhi() : loai(LENH_DAT), vaoCho(false) {}
};

// Khach trong heap: nho hon = it luot hon; bang luot thi SDT lon hon coi la nho hon
struct KhachTop {
    string sdt, ten;
    int soLuot;
    KhachTop() : soLuot(0) {}
    bool operator<(const KhachTop& b) const {
        if (soLuot != b.soLuot) return soLuot < b.soLuot;
        return b.sdt < sdt;
    }
};

// Mot dong bao cao: san nhieu tien hon dung truoc
struct DongBaoCao {
    string ma, ten;
    int soPhieu, soPhut;
    double tien;
    DongBaoCao() : soPhieu(0), soPhut(0), tien(0) {}
    bool operator<(const DongBaoCao& b) const {
        if (tien != b.tien) return tien > b.tien;
        return ma < b.ma;
    }
};

static string chuoiSo(double x) {
    char buf[40];
    sprintf(buf, "%.0f", x);
    return buf;
}

static string moTaGio(const PhieuDat& p) {
    return p.maSan + " " + inNgay(p.ngay) + " " + inGio(p.batDau) + "-" + inGio(p.ketThuc);
}

static double tinhTien(const San& s, const PhieuDat& p) {
    return (double)s.giaGio * (p.ketThuc - p.batDau) / 60;
}

// ================================================================ Du lieu cua bo chay lenh

struct BoChayLenh::DuLieu {
    AVL<SanLich> caySan;
    BST<San> cayBST;                    // chen cung thu tu voi caySan, chi de ve so sanh
    HashTable<Khach>* bangKhach;
    DList<PhieuDat> dsPhieu;            // luon theo thu tu id tang dan
    Queue<PhieuDat> hangCho;            // luon theo thu tu id tang dan (id cap theo thu tu den)
    Stack<BanGhi> hoanTac;

    DynamicArray<Khach> khachBanDau;    // doc tu khach.csv, de nap lai khi bam R
    DynamicArray<Lenh> dsLenh;
    int viTri;                          // lenh ke tiep
    int idKe;                           // id cho phieu ke tiep

    // Phuc vu ve va to mau
    Lenh lenhCuoi;
    KetQuaLenh ketQua;
    int ngayGanNhat;
    bool coVuaBo;
    PhieuDat vuaBo;
    DynamicArray<string> sanTrong;
    LoaiLenh loaiGiaiThuat;
    string lenhGiaiThuat;
    DynamicArray<MucVe> heapVe, mucVe;
    DynamicArray<UngVienVe> ungVienVe;
    int soLuotChon;
    double tienChon;

    DuLieu() { bangKhach = NULL; xoaTrangThai(); }
    ~DuLieu() { delete bangKhach; }

    void xoaTrangThai() {
        delete bangKhach;
        bangKhach = new HashTable<Khach>(7);
        for (int i = 0; i < khachBanDau.getLen(); i++) bangKhach->insertItem(khachBanDau[i]);
        DynamicArray<SanLich*> ds;
        caySan.inorder(ds);
        for (int i = 0; i < ds.getLen(); i++) ds[i]->lich.clear();
        dsPhieu.clear();
        hangCho.clear();
        hoanTac.clear();
        viTri = 0;
        idKe = 1;
        lenhCuoi = Lenh();
        ketQua = KetQuaLenh();
        ngayGanNhat = 0;
        coVuaBo = false;
        sanTrong.clear();
        loaiGiaiThuat = LENH_KHONG_RO;
        lenhGiaiThuat = "";
        heapVe.clear(); mucVe.clear(); ungVienVe.clear();
        soLuotChon = 0;
        tienChon = 0;
    }

    SanLich* timSan(const string& ma) const {
        SanLich s;
        s.ma = ma;
        return caySan.find(s);
    }

    // ------------------------------------------------------------ lich cua mot san
    // Lich da sap xep nen chi can so voi phieu lien truoc va lien sau vi tri chen. O(log k)
    static bool trungLich(const SanLich& s, const PhieuDat& p) {
        int i = s.lich.viTriChen(OLich(p.ngay, p.batDau));
        if (i > 0 && trungGio(s.lich[i - 1].nut->data, p)) return true;
        if (i < s.lich.getLen() && trungGio(s.lich[i].nut->data, p)) return true;
        return false;
    }

    // Vi tri trong lich cua phieu bat dau dung (ngay, batDau), -1 neu khong co. O(log k)
    static int viTriPhieu(const SanLich& s, int ngay, int batDau) {
        OLich o(ngay, batDau);
        int i = s.lich.viTriChen(o);
        if (i == s.lich.getLen() || o < s.lich[i]) return -1;
        return i;
    }

    // Dua phieu vao DSLK va lich cua san (da kiem tra khong trung)
    void xepPhieu(SanLich& s, const PhieuDat& p) {
        // Di nguoc tu cuoi (prev) de giu DSLK theo thu tu id. Phieu moi co id lon nhat nen dung ngay, O(1)
        NutPhieu* truoc = dsPhieu.getTail();
        while (truoc != NULL && truoc->data.id > p.id) truoc = truoc->prev;
        NutPhieu* nut = truoc == NULL ? dsPhieu.addFirst(p) : dsPhieu.addItem(truoc, p);
        OLich o(p.ngay, p.batDau, nut);
        s.lich.addItem(s.lich.viTriChen(o), o);
        bangKhach->searchItem(p.sdt)->soLuot++;
    }

    // Go phieu thu i cua san ra khoi lich va DSLK, tra ve ban sao cua phieu
    PhieuDat goPhieu(SanLich& s, int i) {
        NutPhieu* nut = s.lich[i].nut;
        PhieuDat p = nut->data;
        s.lich.removeItem(i);
        dsPhieu.removeItem(nut);
        bangKhach->searchItem(p.sdt)->soLuot--;
        return p;
    }

    void ghiVuaBo(const PhieuDat& p) { coVuaBo = true; vuaBo = p; }

    // ------------------------------------------------------------ DAT
    KetQuaLenh dat(const Lenh& l) {
        SanLich* s = timSan(l.maSan);
        if (s == NULL) throw string("khong co san '" + l.maSan + "'");
        if (l.ngay < 0) throw string("ngay sai");
        if (l.batDau < 0 || l.ketThuc < 0) throw string("gio sai");
        if (l.ketThuc <= l.batDau) throw string("gio ket thuc phai sau gio bat dau");
        if (l.sdt == "") throw string("thieu so dien thoai");

        PhieuDat p;
        p.id = idKe++;
        p.maSan = l.maSan; p.ngay = l.ngay; p.batDau = l.batDau; p.ketThuc = l.ketThuc; p.sdt = l.sdt;

        int bucketCu = bangKhach->soBucket();
        Khach k;
        k.sdt = l.sdt;
        bool khachMoi = bangKhach->insertItem(k);       // da co thi khong lam gi

        BanGhi b;
        b.loai = LENH_DAT;
        b.phieu = p;
        KetQuaLenh kq;
        kq.idPhieu = p.id;
        if (trungLich(*s, p)) {
            hangCho.enqueue(p);
            b.vaoCho = true;
            kq.ma = KQ_VAO_HANG_CHO;
            kq.thongBao = "Trung lich -> phieu #" + chuoiSo(p.id) + " vao hang cho (vi tri " +
                          chuoiSo(hangCho.getLen()) + ")";
        }
        else {
            xepPhieu(*s, p);
            kq.ma = KQ_THANH_CONG;
            kq.thongBao = "Dat thanh cong phieu #" + chuoiSo(p.id);
        }
        hoanTac.push(b);
        if (khachMoi) kq.thongBao += ", khach moi";
        if (bangKhach->soBucket() != bucketCu)
            kq.thongBao += " -> REHASH " + chuoiSo(bucketCu) + " thanh " + chuoiSo(bangKhach->soBucket()) + " bucket";
        return kq;
    }

    // ------------------------------------------------------------ HUY
    KetQuaLenh huy(const Lenh& l) {
        SanLich* s = timSan(l.maSan);
        if (s == NULL) throw string("khong co san '" + l.maSan + "'");
        if (l.ngay < 0 || l.batDau < 0) throw string("ngay hoac gio sai");
        KetQuaLenh kq;
        int i = viTriPhieu(*s, l.ngay, l.batDau);
        if (i < 0) {
            kq.ma = KQ_KHONG_TIM_THAY;
            kq.thongBao = "Khong co phieu nao o " + l.maSan + " " + inNgay(l.ngay) + " luc " + inGio(l.batDau);
            return kq;
        }
        BanGhi b;
        b.loai = LENH_HUY;
        b.phieu = goPhieu(*s, i);
        ghiVuaBo(b.phieu);

        // Xet lan luot hang cho tu front: ai xep duoc thi xep, ai chua duoc thi quay lai cuoi hang.
        // Quay du mot vong nen thu tu nhung nguoi con cho khong doi.
        int n = hangCho.getLen();
        for (int j = 0; j < n; j++) {
            PhieuDat p = hangCho.dequeue();
            SanLich* sp = timSan(p.maSan);
            if (trungLich(*sp, p)) hangCho.enqueue(p);
            else {
                xepPhieu(*sp, p);
                b.tuCho.addLast(p);
            }
        }
        hoanTac.push(b);
        kq.ma = KQ_THANH_CONG;
        kq.thongBao = "Da huy phieu #" + chuoiSo(b.phieu.id);
        if (!b.tuCho.isEmpty()) {
            kq.idPhieu = b.tuCho[0].id;
            kq.thongBao += ", xep tu hang cho vao:";
            for (int j = 0; j < b.tuCho.getLen(); j++) kq.thongBao += " #" + chuoiSo(b.tuCho[j].id);
        }
        return kq;
    }

    // ------------------------------------------------------------ UNDO: dua du lieu ve dung truoc lenh DAT/HUY cuoi
    // (rieng khach moi van o lai bang bam voi 0 luot, vi van la khach da biet)
    KetQuaLenh undo() {
        KetQuaLenh kq;
        if (hoanTac.isEmpty()) {
            kq.ma = KQ_KHONG_TIM_THAY;
            kq.thongBao = "Stack rong, khong con gi de hoan tac";
            return kq;
        }
        BanGhi b = hoanTac.pop();
        SanLich* s = timSan(b.phieu.maSan);
        kq.ma = KQ_THANH_CONG;
        kq.idPhieu = b.phieu.id;
        ngayGanNhat = b.phieu.ngay;
        if (b.loai == LENH_DAT && b.vaoCho) {
            // phieu do dang o cuoi hang cho: quay n-1 phan tu roi bo phan tu con lai
            int n = hangCho.getLen();
            for (int j = 0; j < n - 1; j++) hangCho.enqueue(hangCho.dequeue());
            hangCho.dequeue();
            kq.thongBao = "Hoan tac DAT: bo phieu #" + chuoiSo(b.phieu.id) + " khoi hang cho";
        }
        else if (b.loai == LENH_DAT) {
            goPhieu(*s, viTriPhieu(*s, b.phieu.ngay, b.phieu.batDau));
            ghiVuaBo(b.phieu);
            kq.thongBao = "Hoan tac DAT: bo phieu #" + chuoiSo(b.phieu.id);
        }
        else {
            for (int j = 0; j < b.tuCho.getLen(); j++) {
                const PhieuDat& p = b.tuCho[j];
                SanLich* sp = timSan(p.maSan);
                goPhieu(*sp, viTriPhieu(*sp, p.ngay, p.batDau));
            }
            traVeHangCho(b.tuCho);
            xepPhieu(*s, b.phieu);
            kq.thongBao = "Hoan tac HUY: khoi phuc phieu #" + chuoiSo(b.phieu.id);
            if (!b.tuCho.isEmpty())
                kq.thongBao += ", tra " + chuoiSo(b.tuCho.getLen()) + " phieu ve hang cho";
        }
        return kq;
    }

    // Tron ds (tang dan theo id) vao hang cho (cung tang dan theo id), nhu buoc merge cua merge sort
    void traVeHangCho(const DynamicArray<PhieuDat>& ds) {
        int n = hangCho.getLen(), i = 0;
        for (int j = 0; j < n; j++) {
            while (i < ds.getLen() && ds[i].id < hangCho.getFront().id) hangCho.enqueue(ds[i++]);
            hangCho.enqueue(hangCho.dequeue());
        }
        while (i < ds.getLen()) hangCho.enqueue(ds[i++]);
    }

    // ------------------------------------------------------------ TIM khach theo SDT
    KetQuaLenh tim(const Lenh& l) {
        if (l.sdt == "") throw string("thieu so dien thoai");
        KetQuaLenh kq;
        Khach* k = bangKhach->searchItem(l.sdt);
        if (k == NULL) {
            kq.ma = KQ_KHONG_TIM_THAY;
            kq.thongBao = "Khong co khach " + l.sdt + " trong bang bam";
            return kq;
        }
        kq.ma = KQ_THANH_CONG;
        kq.thongBao = "Tim thay " + l.sdt + (k->ten == "" ? "" : " - " + k->ten) + " o bucket " +
                      chuoiSo(bangKhach->hashFunction(l.sdt)) + ", " + chuoiSo(k->soLuot) + " phieu dang hieu luc";
        return kq;
    }

    // ------------------------------------------------------------ TIM_TRONG: duyet inorder cay san
    KetQuaLenh timTrong(const Lenh& l) {
        if (l.ngay < 0) throw string("ngay sai");
        if (l.batDau < 0 || l.ketThuc <= l.batDau) throw string("gio sai");
        DynamicArray<SanLich*> ds;
        caySan.inorder(ds);
        for (int i = 0; i < ds.getLen(); i++) {
            PhieuDat p;
            p.maSan = ds[i]->ma; p.ngay = l.ngay; p.batDau = l.batDau; p.ketThuc = l.ketThuc;
            if (!trungLich(*ds[i], p)) sanTrong.addLast(p.maSan);
        }
        KetQuaLenh kq;
        kq.ma = sanTrong.isEmpty() ? KQ_KHONG_TIM_THAY : KQ_THANH_CONG;
        kq.thongBao = sanTrong.isEmpty() ? "Khong con san trong" : chuoiSo(sanTrong.getLen()) + " san trong:";
        for (int i = 0; i < sanTrong.getLen() && i < 12; i++) kq.thongBao += " " + sanTrong[i];
        if (sanTrong.getLen() > 12) kq.thongBao += " ...";
        return kq;
    }

    // ------------------------------------------------------------ TOPK: k khach nhieu luot nhat
    KetQuaLenh topK(const Lenh& l) {
        if (l.k <= 0) throw string("K phai lon hon 0");
        MinHeap<KhachTop> heap;
        for (int i = 0; i < bangKhach->soBucket(); i++)
            for (DList<Khach>::Node* p = bangKhach->getBucket(i).getHead(); p != NULL; p = p->next) {
                KhachTop x;
                x.sdt = p->data.sdt; x.ten = p->data.ten; x.soLuot = p->data.soLuot;
                if (x.soLuot == 0) continue;
                if (heap.getLen() < l.k) heap.insert(x);
                else if (heap.getMin() < x) {           // hon nguoi kem nhat trong top
                    heap.removeMin();
                    heap.insert(x);
                }
            }
        batDauGiaiThuat(l);
        for (int i = 0; i < heap.getLen(); i++) themMuc(heapVe, heap[i].sdt, heap[i].soLuot);
        // lay tung phan tu nho nhat ra nen thu duoc thu tu tang dan -> chen vao dau de dao lai
        DynamicArray<KhachTop> kqTop;
        while (!heap.isEmpty()) kqTop.addFirst(heap.removeMin());
        KetQuaLenh kq;
        kq.ma = kqTop.isEmpty() ? KQ_KHONG_TIM_THAY : KQ_THANH_CONG;
        kq.thongBao = kqTop.isEmpty() ? "Chua co phieu nao" : "Top " + chuoiSo(l.k) + ":";
        for (int i = 0; i < kqTop.getLen(); i++) {
            const KhachTop& x = kqTop[i];
            themMuc(mucVe, x.sdt + (x.ten == "" ? "" : " " + x.ten), x.soLuot);
            if (i < 5) kq.thongBao += (i > 0 ? ", " : " ") + x.sdt + " (" + chuoiSo(x.soLuot) + " luot)";
        }
        return kq;
    }

    // ------------------------------------------------------------ THONG_KE: doanh thu tung san, sap xep giam dan
    KetQuaLenh thongKe(const Lenh& l) {
        DynamicArray<SanLich*> ds;
        caySan.inorder(ds);
        DynamicArray<DongBaoCao> bc;
        double tong = 0;
        for (int i = 0; i < ds.getLen(); i++) {
            DongBaoCao d;
            d.ma = ds[i]->ma;
            d.ten = ds[i]->ten;
            d.soPhieu = ds[i]->lich.getLen();
            for (int j = 0; j < d.soPhieu; j++) {
                const PhieuDat& p = ds[i]->lich[j].nut->data;
                d.soPhut += p.ketThuc - p.batDau;
                d.tien += tinhTien(*ds[i], p);
            }
            tong += d.tien;
            bc.addLast(d);
        }
        quickSort(bc.getArray(), 0, bc.getLen() - 1);

        batDauGiaiThuat(l);
        for (int i = 0; i < bc.getLen(); i++) themMuc(mucVe, bc[i].ma, bc[i].tien);
        KetQuaLenh kq;
        kq.ma = KQ_THANH_CONG;
        kq.thongBao = "Tong doanh thu " + chuoiSo(tong) + " d";
        if (!bc.isEmpty() && tong > 0) kq.thongBao += ", cao nhat " + bc[0].ma + " (" + chuoiSo(bc[0].tien) + " d)";
        kq.thongBao += ghiBaoCao(bc, tong) ? ", da ghi bao_cao.csv" : ", KHONG ghi duoc bao_cao.csv (dang mo trong Excel?)";
        return kq;
    }

    static bool ghiBaoCao(const DynamicArray<DongBaoCao>& bc, double tong) {
        ofstream f("bao_cao.csv");
        if (!f) return false;
        f << "MaSan,TenSan,SoPhieu,SoGio,DoanhThu\n";
        for (int i = 0; i < bc.getLen(); i++)
            f << bc[i].ma << "," << bc[i].ten << "," << bc[i].soPhieu << "," << bc[i].soPhut / 60.0 << ","
              << chuoiSo(bc[i].tien) << "\n";
        f << "TONG,,,," << chuoiSo(tong) << "\n";
        f.close();
        return !f.fail();
    }

    // ------------------------------------------------------------ GOI_Y: xep lich tot nhat cho 1 san trong 1 ngay
    // Ung vien: cac phieu da dat va cac phieu dang cho cua san do trong ngay do.
    KetQuaLenh goiY(const Lenh& l) {
        SanLich* s = timSan(l.maSan);
        if (s == NULL) throw string("khong co san '" + l.maSan + "'");
        if (l.ngay < 0) throw string("ngay sai");
        DynamicArray<UngVien> uv;
        DynamicArray<PhieuDat> phieu;           // phieu[i] ung voi id, de ve lai sau khi sap xep
        int soDaDat = 0;
        for (int i = s->lich.viTriChen(OLich(l.ngay, 0)); i < s->lich.getLen() && s->lich[i].ngay == l.ngay; i++) {
            themUngVien(uv, phieu, *s, s->lich[i].nut->data);
            soDaDat++;
        }
        int n = hangCho.getLen();
        for (int j = 0; j < n; j++) {           // quay mot vong hang cho de xem het
            PhieuDat p = hangCho.dequeue();
            if (p.maSan == l.maSan && p.ngay == l.ngay) themUngVien(uv, phieu, *s, p);
            hangCho.enqueue(p);
        }

        batDauGiaiThuat(l);
        KetQuaLenh kq;
        n = uv.getLen();
        if (n == 0) {
            kq.ma = KQ_KHONG_TIM_THAY;
            kq.thongBao = "Khong co phieu nao cua " + l.maSan + " ngay " + inNgay(l.ngay);
            return kq;
        }
        mergeSort(uv.getArray(), 0, n - 1);     // theo gio ket thuc
        double* opt = new double[n + 1];
        int* p = new int[n + 1];
        for (int i = 0; i <= n; i++) { opt[i] = 0; p[i] = 0; }
        if (l.loai == LENH_GOI_Y_LUOT) thamLam(uv.getArray(), n);
        else quyHoachDong(uv.getArray(), n, opt, p);

        for (int i = 0; i < n; i++) {
            UngVienVe v;
            v.phieu = phieu[uv[i].id];
            v.dangCho = uv[i].id >= soDaDat;
            v.chon = uv[i].chon;
            v.tien = uv[i].tien;
            v.p = p[i + 1];
            v.opt = opt[i + 1];
            if (v.chon) { soLuotChon++; tienChon += v.tien; }
            ungVienVe.addLast(v);
        }
        delete[] opt;
        delete[] p;
        kq.ma = KQ_THANH_CONG;
        kq.thongBao = string(l.loai == LENH_GOI_Y_LUOT ? "Tham lam" : "Quy hoach dong") + ": chon " +
                      chuoiSo(soLuotChon) + "/" + chuoiSo(n) + " phieu, " + chuoiSo(tienChon) + " d:";
        for (int i = 0; i < n && i < VE_MAX_UNG_VIEN; i++)
            if (ungVienVe[i].chon) kq.thongBao += " #" + chuoiSo(ungVienVe[i].phieu.id);
        return kq;
    }

    static void themUngVien(DynamicArray<UngVien>& uv, DynamicArray<PhieuDat>& phieu, const San& s, const PhieuDat& p) {
        UngVien u;
        u.id = phieu.getLen();
        u.batDau = p.batDau;
        u.ketThuc = p.ketThuc;
        u.tien = tinhTien(s, p);
        uv.addLast(u);
        phieu.addLast(p);
    }

    // ------------------------------------------------------------ luu ket qua giai thuat cho man hinh 5
    void batDauGiaiThuat(const Lenh& l) {
        loaiGiaiThuat = l.loai;
        lenhGiaiThuat = l.goc;
        heapVe.clear(); mucVe.clear(); ungVienVe.clear();
        soLuotChon = 0;
        tienChon = 0;
    }
    static void themMuc(DynamicArray<MucVe>& ds, const string& ten, double giaTri) {
        MucVe m;
        m.ten = ten;
        m.giaTri = giaTri;
        ds.addLast(m);
    }

    KetQuaLenh chay(const Lenh& l) {
        switch (l.loai) {
            case LENH_DAT:        return dat(l);
            case LENH_HUY:        return huy(l);
            case LENH_UNDO:       return undo();
            case LENH_TIM:        return tim(l);
            case LENH_TIM_TRONG:  return timTrong(l);
            case LENH_TOPK:       return topK(l);
            case LENH_THONG_KE:   return thongKe(l);
            case LENH_GOI_Y_LUOT:
            case LENH_GOI_Y_TIEN: return goiY(l);
            default: throw string("khong hieu lenh");
        }
    }
};

// ================================================================ Ham public

BoChayLenh::BoChayLenh() { d = new DuLieu(); }
BoChayLenh::~BoChayLenh() { delete d; }

bool BoChayLenh::napSan(const char* tenFile) {
    ifstream f(tenFile);
    if (!f) return false;
    string dong, cot[3];
    int soDong = 0;
    docDong(f, dong, soDong);                   // bo dong tieu de
    while (docDong(f, dong, soDong)) {
        tachCot(dong, cot, 3);
        SanLich s;
        s.ma = cot[0];
        s.ten = cot[1];
        s.giaGio = atoi(cot[2].c_str());
        if (s.ma == "") continue;
        d->caySan.insert(s);                    // trung ma thi giu san dau tien
        d->cayBST.insert(s);
    }
    return true;
}

bool BoChayLenh::napKhach(const char* tenFile) {
    ifstream f(tenFile);
    if (!f) return false;
    string dong, cot[2];
    int soDong = 0;
    docDong(f, dong, soDong);
    while (docDong(f, dong, soDong)) {
        tachCot(dong, cot, 2);
        Khach k;
        k.sdt = cot[0];
        k.ten = cot[1];
        if (k.sdt == "") continue;
        d->khachBanDau.addLast(k);
        d->bangKhach->insertItem(k);
    }
    return true;
}

bool BoChayLenh::napLenh(const char* tenFile) {
    ifstream f(tenFile);
    if (!f) return false;
    d->dsLenh.clear();
    d->viTri = 0;
    string dong, cot[7];
    int soDong = 0;
    docDong(f, dong, soDong);
    while (docDong(f, dong, soDong)) {
        tachCot(dong, cot, 7);
        Lenh l;
        l.loai = docLoaiLenh(cot[0]);
        l.maSan = cot[1];
        l.ngay = docNgay(cot[2]);
        l.batDau = docGio(cot[3]);
        l.ketThuc = docGio(cot[4]);
        l.sdt = cot[5];
        l.k = atoi(cot[6].c_str());
        l.dong = soDong;
        l.goc = dong.substr(0, dong.find_last_not_of(",;") + 1);    // bo dau phay thua khi hien thi
        d->dsLenh.addLast(l);
    }
    return true;
}

bool BoChayLenh::conLenh() const { return d->viTri < d->dsLenh.getLen(); }

void BoChayLenh::datLai() { d->xoaTrangThai(); }

KetQuaLenh BoChayLenh::chayLenhTiepTheo() {
    KetQuaLenh kq;
    if (!conLenh()) { kq.thongBao = "Het lenh trong file CSV"; return kq; }
    const Lenh& l = d->dsLenh[d->viTri++];
    d->lenhCuoi = l;
    d->coVuaBo = false;
    d->sanTrong.clear();
    if (l.ngay > 0) d->ngayGanNhat = l.ngay;
    try {
        kq = d->chay(l);
    }
    catch (string loi) {                        // dong CSV sai: bao loi, khong thay doi du lieu
        kq.ma = KQ_LOI;
        kq.thongBao = "Dong " + chuoiSo(l.dong) + ": " + loi;
    }
    d->ketQua = kq;
    return kq;
}

void BoChayLenh::layTrangThaiVe(TrangThaiVe& tt) const {
    // Man hinh 1
    DynamicArray<SanLich*> ds;
    d->caySan.inorder(ds);
    tt.soSan = 0;
    for (int i = 0; i < ds.getLen() && i < VE_MAX_SAN; i++) tt.dsSan[tt.soSan++] = *ds[i];
    tt.soPhieu = 0;
    for (NutPhieu* p = d->dsPhieu.getHead(); p != NULL && tt.soPhieu < VE_MAX_PHIEU; p = p->next)
        tt.dsPhieu[tt.soPhieu++] = p->data;
    tt.tongSoPhieu = d->dsPhieu.getLen();

    // Man hinh 2
    tt.soNut = d->caySan.veLen(tt.nut, VE_MAX_NUT);
    tt.soNutBST = d->cayBST.veLen(tt.nutBST, VE_MAX_NUT);

    // Man hinh 3
    tt.soBucket = d->bangKhach->soBucket();
    tt.soKhach = d->bangKhach->getLen();
    tt.soKhachVe = d->bangKhach->veLen(tt.khach, VE_MAX_KHACH);

    // Man hinh 4
    tt.soCho = d->hangCho.getLen();
    d->hangCho.veLen(tt.hangCho, VE_MAX_CHO);
    tt.soHoanTac = d->hoanTac.getLen();
    BanGhi b[VE_MAX_STACK];
    int n = d->hoanTac.veLen(b, VE_MAX_STACK);
    for (int i = 0; i < n; i++) {
        tt.hoanTac[i].moTa = string(tenLenh(b[i].loai)) + " #" + chuoiSo(b[i].phieu.id) + " " + moTaGio(b[i].phieu);
        if (b[i].vaoCho) tt.hoanTac[i].moTa += " (vao hang cho)";
        if (!b[i].tuCho.isEmpty()) tt.hoanTac[i].moTa += " (+" + chuoiSo(b[i].tuCho.getLen()) + " tu hang cho)";
    }

    // Man hinh 5
    tt.loaiGiaiThuat = d->loaiGiaiThuat;
    tt.lenhGiaiThuat = d->lenhGiaiThuat;
    tt.soHeap = 0;
    for (int i = 0; i < d->heapVe.getLen() && i < VE_MAX_MUC; i++) tt.heap[tt.soHeap++] = d->heapVe[i];
    tt.soMuc = 0;
    for (int i = 0; i < d->mucVe.getLen() && i < VE_MAX_MUC; i++) tt.muc[tt.soMuc++] = d->mucVe[i];
    tt.soUngVien = 0;
    for (int i = 0; i < d->ungVienVe.getLen() && i < VE_MAX_UNG_VIEN; i++)
        tt.ungVien[tt.soUngVien++] = d->ungVienVe[i];
    tt.soLuotChon = d->soLuotChon;
    tt.tienChon = d->tienChon;

    // To mau
    tt.loaiVuaChay = d->lenhCuoi.loai;
    tt.sanVuaDung = d->lenhCuoi.maSan;
    tt.sdtVuaDung = d->lenhCuoi.sdt;
    tt.coPhieuVuaBo = d->coVuaBo;
    tt.phieuVuaBo = d->vuaBo;
    if (d->coVuaBo) { tt.sanVuaDung = d->vuaBo.maSan; tt.sdtVuaDung = d->vuaBo.sdt; }
    tt.soSanTrong = 0;
    for (int i = 0; i < d->sanTrong.getLen() && i < VE_MAX_SAN; i++) tt.sanTrong[tt.soSanTrong++] = d->sanTrong[i];

    // Thanh trang thai
    tt.lenhDaChay = d->viTri;
    tt.tongSoLenh = d->dsLenh.getLen();
    tt.lenhVuaChay = d->lenhCuoi.goc;
    tt.ketQua = d->ketQua;
    tt.ngayGanNhat = d->ngayGanNhat;
}
