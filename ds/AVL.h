// AVL.h - Cay AVL = cay BST tu can bang (chuong 7: Balanced tree, Adelson-Velsky va Landis).
//
// 1) ADT: nhu BST, them dieu kien |cao(trai) - cao(phai)| <= 1 tai moi nut.
// 2) Cai dat: ke thua BST (chuong 3), dung lai find, insert, remove, inorder.
//      Chi ghi de canBang(): sau khi chen/xoa, tren duong di ve goc nut nao lech qua 1 thi xoay.
//        lech trai  - trai : xoayPhai            lech phai - phai : xoayTrai
//        lech trai  - phai : xoayTrai + xoayPhai  lech phai - trai : xoayPhai + xoayTrai
//      Chieu cao luon O(log n) nen tim, chen, xoa O(log n) ca trong truong hop xau nhat.
// 3) Ung dung: danh sach san cua chuong trinh. Ma san nhap theo thu tu S01, S02... nen BST thuong bi lech.
#ifndef AVL_H
#define AVL_H

#include "BST.h"

template <class T>
class AVL : public BST<T> {
    typedef typename BST<T>::BinaryNode Node;

    static int cao(Node* t) { return t == NULL ? -1 : t->cao; }
    static void tinhCao(Node* t) {
        int hl = cao(t->left), hr = cao(t->right);
        t->cao = 1 + (hl > hr ? hl : hr);
    }

    //         t                l
    //       /   |            /   |
    //      l    C    ==>    A    t       con trai l len lam goc,
    //    /   |                 /   |     cay B chuyen tu ben phai l sang ben trai t
    //   A    B                B    C
    static void xoayPhai(Node*& t) {
        Node* l = t->left;
        t->left = l->right;
        l->right = t;
        tinhCao(t);
        tinhCao(l);
        t = l;
    }
    static void xoayTrai(Node*& t) {            // doi xung voi xoayPhai
        Node* r = t->right;
        t->right = r->left;
        r->left = t;
        tinhCao(t);
        tinhCao(r);
        t = r;
    }

protected:
    void canBang(Node*& t) {
        if (t == NULL) return;
        if (cao(t->left) - cao(t->right) > 1) {
            if (cao(t->left->left) < cao(t->left->right)) xoayTrai(t->left);
            xoayPhai(t);
        }
        else if (cao(t->right) - cao(t->left) > 1) {
            if (cao(t->right->right) < cao(t->right->left)) xoayPhai(t->right);
            xoayTrai(t);
        }
        else tinhCao(t);
    }
};

#endif
