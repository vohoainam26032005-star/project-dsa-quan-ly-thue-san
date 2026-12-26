// Stack.h - Ngan xep, vao sau ra truoc - LIFO (chuong 6).
//
// 1) ADT: chi thao tac o dinh. push, pop (lay ra va xoa), getTop, isEmpty
// 2) Cai dat: bang con tro (linked stack), top la nut dau danh sach -> push, pop O(1), khong bi day.
//      Stack rong ma pop thi nem ngoai le (chuong 2), khong tra ve so INF nhu ban int trong slide.
// 3) Ung dung: hoan tac (UNDO). Moi lenh DAT/HUY thanh cong push 1 ban ghi; UNDO pop ra va lam nguoc lai.
#ifndef STACK_H
#define STACK_H

#include <cstddef>

template <class T>
class Stack {
    struct Node {
        T data;
        Node* link;
    };
    Node* top;
    int len;

    Stack(const Stack&);                // khong cho sao chep
    Stack& operator=(const Stack&);

public:
    Stack() { top = NULL; len = 0; }
    ~Stack() { clear(); }

    bool isEmpty() const { return top == NULL; }
    int getLen() const { return len; }

    void push(const T& x) {
        Node* temp = new Node();
        temp->data = x;
        temp->link = top;
        top = temp;
        len++;
    }
    T pop() {
        if (top == NULL) throw "Stack underflow";
        Node* temp = top;
        T data = temp->data;
        top = top->link;
        delete temp;
        len--;
        return data;
    }
    T& getTop() {
        if (top == NULL) throw "Stack is empty";
        return top->data;
    }
    void clear() { while (!isEmpty()) pop(); }

    // Chi de ve: chep toi da toiDa phan tu, ra[0] la top. Tra ve so phan tu da chep.
    int veLen(T ra[], int toiDa) const {
        int i = 0;
        for (Node* p = top; p != NULL && i < toiDa; p = p->link) ra[i++] = p->data;
        return i;
    }
};

#endif
