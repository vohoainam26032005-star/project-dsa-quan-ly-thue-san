// BST.h - Cay nhi phan tim kiem (chuong 7, 8).
//
// 1) ADT: moi nut X: moi gia tri cay con trai < X < moi gia tri cay con phai.
//      find, findMin, findMax, insert, remove, inorder, height, isEmpty
// 2) Cai dat: BinaryNode { element; left; right; }, cac ham de quy nhu slide chuong 8.
//      T can co toan tu <. Tim, chen, xoa O(h), h la chieu cao cay.
//      Chen khoa tang dan (S01, S02...) thi cay suy bien, h = n - 1 -> can AVL (AVL.h).
// 3) Ung dung: danh sach san theo ma san; duyet inorder cho ma san tang dan (tree sort).
#ifndef BST_H
#define BST_H

#include "DynamicArray.h"
#include "../include/du_lieu_ve.h"

template <class T>
class BST {
protected:
    struct BinaryNode {
        T element;
        BinaryNode* left;
        BinaryNode* right;
        int cao;                                // chieu cao cua cay con, chi AVL dung
        BinaryNode(const T& x, BinaryNode* lt, BinaryNode* rt) : element(x), left(lt), right(rt), cao(0) {}
    };
    BinaryNode* root;
    int len;

    // BST thuong khong lam gi. AVL ghi de (da hinh, chuong 3) de xoay cay sau moi lan chen, xoa.
    virtual void canBang(BinaryNode*&) {}

private:
    BST(const BST&);                            // khong cho sao chep
    BST& operator=(const BST&);

    BinaryNode* find(const T& x, BinaryNode* t) const {
        if (t == NULL) return NULL;
        else if (x < t->element) return find(x, t->left);
        else if (t->element < x) return find(x, t->right);
        else return t;                          // Match
    }
    BinaryNode* findMin(BinaryNode* t) const {
        if (t == NULL) return NULL;
        if (t->left == NULL) return t;
        return findMin(t->left);
    }
    BinaryNode* findMax(BinaryNode* t) const {
        if (t != NULL)
            while (t->right != NULL) t = t->right;
        return t;
    }

    void insert(const T& x, BinaryNode*& t) {
        if (t == NULL) { t = new BinaryNode(x, NULL, NULL); len++; }
        else if (x < t->element) insert(x, t->left);
        else if (t->element < x) insert(x, t->right);
        else return;                            // Duplicate; do nothing
        canBang(t);
    }

    void remove(const T& x, BinaryNode*& t) {
        if (t == NULL) return;                  // Item not found; do nothing
        if (x < t->element) remove(x, t->left);
        else if (t->element < x) remove(x, t->right);
        else if (t->left != NULL && t->right != NULL) {     // TH3: hai con -> thay bang nut nho nhat ben phai
            t->element = findMin(t->right)->element;
            T thayThe = t->element;
            remove(thayThe, t->right);
        }
        else {                                  // TH1: la, TH2: mot con -> noi con len thay cha
            BinaryNode* oldNode = t;
            t = (t->left != NULL) ? t->left : t->right;
            delete oldNode;
            len--;
        }
        canBang(t);
    }

    void inorder(BinaryNode* t, DynamicArray<T*>& ds) const {       // Left - Root - Right
        if (t != NULL) {
            inorder(t->left, ds);
            ds.addLast(&t->element);
            inorder(t->right, ds);
        }
    }
    int height(BinaryNode* t) const {           // cay rong cao -1, cay mot nut cao 0
        if (t == NULL) return -1;
        int hl = height(t->left), hr = height(t->right);
        return 1 + (hl > hr ? hl : hr);
    }
    void xoaCay(BinaryNode*& t) {               // postorder: xoa hai con truoc roi xoa nut
        if (t != NULL) {
            xoaCay(t->left);
            xoaCay(t->right);
            delete t;
            t = NULL;
        }
    }
    // Do cay ra mang NutVe theo thu tu inorder, tra ve chi so cua t trong mang (-1 neu khong ghi)
    int veLen(BinaryNode* t, int tang, NutVe ra[], int toiDa, int& dem) const {
        if (t == NULL) return -1;
        int l = veLen(t->left, tang + 1, ra, toiDa, dem);
        if (dem >= toiDa) return -1;
        int i = dem++;
        ra[i].khoa = t->element.khoa();
        ra[i].thuTu = i;
        ra[i].tang = tang;
        ra[i].cha = -1;
        ra[i].canBang = height(t->left) - height(t->right);
        int r = veLen(t->right, tang + 1, ra, toiDa, dem);
        if (l >= 0) ra[l].cha = i;
        if (r >= 0) ra[r].cha = i;
        return i;
    }

public:
    BST() { root = NULL; len = 0; }
    virtual ~BST() { clear(); }

    bool isEmpty() const { return root == NULL; }
    int getLen() const { return len; }
    int height() const { return height(root); }
    void clear() { xoaCay(root); len = 0; }

    // Tra ve con tro toi phan tu bang x, NULL neu khong co. O(h)
    T* find(const T& x) const {
        BinaryNode* t = find(x, root);
        return t == NULL ? NULL : &t->element;
    }
    T* findMin() const { return root == NULL ? NULL : &findMin(root)->element; }
    T* findMax() const { return root == NULL ? NULL : &findMax(root)->element; }

    // Tra ve false neu da co x (khong thay doi cay). O(h)
    bool insert(const T& x) {
        int truoc = len;
        insert(x, root);
        return len > truoc;
    }
    // Tra ve false neu khong co x. O(h)
    bool remove(const T& x) {
        int truoc = len;
        remove(x, root);
        return len < truoc;
    }

    // Duyet inorder, dua dia chi tung phan tu vao mang theo thu tu tang dan (y tuong tree sort). O(n)
    void inorder(DynamicArray<T*>& ds) const { ds.clear(); inorder(root, ds); }

    // Xuat vi tri cac nut cho gui/ ve (T can co ham khoa()). Tra ve so nut da ghi.
    int veLen(NutVe ra[], int toiDa) const {
        int dem = 0;
        veLen(root, 0, ra, toiDa, dem);
        return dem;
    }
};

#endif
