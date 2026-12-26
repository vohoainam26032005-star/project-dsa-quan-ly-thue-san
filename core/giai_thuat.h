// giai_thuat.h - Cac giai thuat sap xep (chuong 11), tham lam va quy hoach dong (chuong 9). Phien B - Vu.
//
// Sap xep viet bang function template (chuong 3), T can co toan tu <.
#ifndef GIAI_THUAT_H
#define GIAI_THUAT_H

template <class T>
void Swap(T& x, T& y) { T temp = x; x = y; y = temp; }

// ---------------------------------------------------------------- Insertion sort
// O(n^2), tot nhat O(n) khi mang da co thu tu
template <class T>
void insertionSort(T arr[], int n) {
    for (int i = 1; i < n; i++) {
        T key = arr[i];
        int j = i - 1;
        while (j >= 0 && key < arr[j]) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

// ---------------------------------------------------------------- Merge sort
// O(n log n) moi truong hop, ton them mang phu. Giu nguyen thu tu cac phan tu bang nhau.
template <class T>
void merge(T arr[], int l, int m, int r) {
    int n1 = m - l + 1, n2 = r - m;
    T* L = new T[n1];                       // cap phat dong vi n lon khong dat duoc tren stack
    T* R = new T[n2];
    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];
    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (R[j] < L[i]) arr[k++] = R[j++];
        else arr[k++] = L[i++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
    delete[] L;
    delete[] R;
}

template <class T>
void mergeSort(T arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

// ---------------------------------------------------------------- Quick sort
// Trung binh O(n log n). Chot la phan tu cuoi nen mang da co thu tu la truong hop xau nhat O(n^2).
template <class T>
int partition(T arr[], int low, int high) {
    T pivot = arr[high];
    int i = low;
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            Swap(arr[i], arr[j]);
            i++;
        }
    }
    Swap(arr[i], arr[high]);
    return i;
}

template <class T>
void quickSort(T arr[], int l, int h) {
    if (l < h) {
        int pi = partition(arr, l, h);
        quickSort(arr, l, pi - 1);
        quickSort(arr, pi + 1, h);
    }
}

// ---------------------------------------------------------------- Goi y lich cho 1 san trong 1 ngay
// Cho n yeu cau [batDau, ketThuc) co the chong nhau, chon mot tap khong chong nhau.
struct UngVien {
    int id;
    int batDau, ketThuc;
    double tien;
    bool chon;                              // ket qua: co duoc chon khong
    UngVien() : id(0), batDau(0), ketThuc(0), tien(0), chon(false) {}
    // sap xep theo gio ket thuc
    bool operator<(const UngVien& b) const {
        if (ketThuc != b.ketThuc) return ketThuc < b.ketThuc;
        return batDau < b.batDau;
    }
};

// THAM LAM - nhieu luot nhat. Mang a da sap xep theo gio ket thuc. Tra ve so luot chon duoc.
//   Tap ung vien : cac yeu cau trong a
//   Ham chon     : yeu cau ket thuc som nhat trong so con lai (de danh nhieu gio nhat cho cac yeu cau sau)
//   Kha thi      : bat dau tu luc yeu cau vua chon ket thuc tro di
//   Muc tieu     : so yeu cau duoc chon
//   Loi giai     : khi da xet het a
// O(n), cong O(n log n) sap xep.
inline int thamLam(UngVien a[], int n) {
    int dem = 0, ketThucTruoc = 0;
    for (int i = 0; i < n; i++) {
        a[i].chon = a[i].batDau >= ketThucTruoc;
        if (a[i].chon) {
            ketThucTruoc = a[i].ketThuc;
            dem++;
        }
    }
    return dem;
}

// Tim nhi phan: so yeu cau trong a[first .. first+size) va truoc do co ketThuc <= batDau
inline int demKetThucTruoc(const UngVien a[], int batDau, int first, int size) {
    if (size == 0) return first;
    int middle = first + size / 2;
    if (a[middle].ketThuc <= batDau) return demKetThucTruoc(a, batDau, middle + 1, (size - 1) / 2);
    return demKetThucTruoc(a, batDau, first, size / 2);
}

// QUY HOACH DONG - nhieu tien nhat. Mang a da sap xep theo gio ket thuc.
//   OPT(j) = so tien lon nhat khi chi xet j yeu cau dau tien
//   OPT(0) = 0
//   OPT(j) = max( OPT(j-1),              khong chon yeu cau j
//                 tien(j) + OPT(p(j)) )  chon yeu cau j; p(j) = so yeu cau ket thuc truoc hoac dung luc j bat dau
// Tinh tu duoi len (bottom up) va luu vao mang opt[0..n], p[0..n]. O(n log n).
// Tra ve OPT(n) va danh dau a[i].chon.
inline double quyHoachDong(UngVien a[], int n, double opt[], int p[]) {
    opt[0] = 0;
    p[0] = 0;
    for (int j = 1; j <= n; j++) {
        p[j] = demKetThucTruoc(a, a[j - 1].batDau, 0, n);
        double chon = a[j - 1].tien + opt[p[j]];
        opt[j] = chon > opt[j - 1] ? chon : opt[j - 1];
        a[j - 1].chon = false;
    }
    // Lan nguoc tu OPT(n) de biet da chon nhung yeu cau nao
    int j = n;
    while (j > 0) {
        if (opt[j] > opt[j - 1]) {
            a[j - 1].chon = true;
            j = p[j];
        }
        else j--;
    }
    return opt[n];
}

#endif
