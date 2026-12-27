#include <iostream>
#include <string>
using namespace std;
class Date {
public:
    int d, m, y;
    Date(int day = 1, int month = 1, int year = 2026) {
        d = day;
        m = month;
        y = year;
    }
    friend ostream& operator<<(ostream& os, const Date& dt) {
        os << dt.d << "/" << dt.m << "/" << dt.y;
        return os;
    }
};
// Kiểm tra ngày d1 có sớm hơn ngày d2 hay không
bool laNgaySomHon(const Date& d1, const Date& d2) {
    if (d1.y != d2.y) return d1.y < d2.y;
    if (d1.m != d2.m) return d1.m < d2.m;
    return d1.d < d2.d;
}
class TrungTamSuaChua;
class PhieuSuaChua {
    friend class TrungTamSuaChua;
public:
    string sMaPhieu;
    string sTenKhach;
    int iChiPhi;
    Date dNgayNhan;
    PhieuSuaChua* pNext;
    PhieuSuaChua() {
        sMaPhieu = "";
        sTenKhach = "";
        iChiPhi = 0;
        pNext = NULL;
    }
    PhieuSuaChua(string ma, string ten, int chiPhi, Date ngay) {
        sMaPhieu = ma;
        sTenKhach = ten;
        iChiPhi = chiPhi;
        dNgayNhan = ngay;
        pNext = NULL;
    }
    friend ostream& operator<<(ostream& os, const PhieuSuaChua& p) {
        os << p.sMaPhieu << " | " << p.sTenKhach
           << " | " << p.iChiPhi << "k | " << p.dNgayNhan;
        return os;
    }
    void display() {
        cout << *this << endl;
    }
};
class TrungTamSuaChua {
public:
    PhieuSuaChua* pHead;
    PhieuSuaChua* pTail;
    TrungTamSuaChua();
    ~TrungTamSuaChua();
    void addHead(PhieuSuaChua data);
    void addAfter(PhieuSuaChua* node, PhieuSuaChua data);
    void removeHead();
    void removeAfter(PhieuSuaChua* node);
    void display();
    void clear();
    PhieuSuaChua* ThemPhieu(PhieuSuaChua p);
    void LietKeChiPhiCao(int iNguongChiPhi);
    void XuLyPhieu(int n);
};
TrungTamSuaChua::TrungTamSuaChua() {
    pHead = NULL;
    pTail = NULL;
}
TrungTamSuaChua::~TrungTamSuaChua() {
    clear();
}
void TrungTamSuaChua::addHead(PhieuSuaChua data) {
    PhieuSuaChua* pAdd = new PhieuSuaChua(data);
    pAdd->pNext = NULL;
    if (pHead == NULL) {
        pHead = pTail = pAdd;
    } else {
        pAdd->pNext = pHead;
        pHead = pAdd;
    }
}
void TrungTamSuaChua::addAfter(PhieuSuaChua* node, PhieuSuaChua data) {
    if (node != NULL) {
        PhieuSuaChua* pAdd = new PhieuSuaChua(data);
        pAdd->pNext = node->pNext;
        node->pNext = pAdd;
        if (pAdd->pNext == NULL) {
            pTail = pAdd;
        }
    } else {
        addHead(data);
    }
}
void TrungTamSuaChua::removeHead() {
    if (pHead != NULL) {
        PhieuSuaChua* pTemp = pHead;
        pHead = pHead->pNext;
        delete pTemp;
        if (pHead == NULL) {
            pTail = NULL;
        }
    }
}
void TrungTamSuaChua::removeAfter(PhieuSuaChua* node) {
    if (node != NULL) {
        PhieuSuaChua* pTemp = node->pNext;
        if (pTemp != NULL) {
            if (pTemp->pNext == NULL) {
                pTail = node;
            }
            node->pNext = pTemp->pNext;
            delete pTemp;
        }
    } else {
        removeHead();
    }
}
void TrungTamSuaChua::display() {
    if (pHead == NULL) {
        cout << "(Danh sach rong)" << endl;
        return;
    }
    for (PhieuSuaChua* p = pHead; p != NULL; p = p->pNext) {
        p->display();
    }
}
void TrungTamSuaChua::clear() {
    while (pHead != NULL) {
        removeHead();
    }
}
// a) Thêm phiếu giữ thứ tự tăng dần theo sMaPhieu
PhieuSuaChua* TrungTamSuaChua::ThemPhieu(PhieuSuaChua p) {
    if (pHead == NULL || p.sMaPhieu < pHead->sMaPhieu) {
        addHead(p);
        return pHead;
    }
    PhieuSuaChua* pPrev = pHead;
    while (pPrev->pNext != NULL && pPrev->pNext->sMaPhieu <= p.sMaPhieu) {
        pPrev = pPrev->pNext;
    }
    addAfter(pPrev, p);
    return pPrev->pNext;
}
// b) Liệt kê các phiếu có chi phí dự kiến lớn hơn iNguongChiPhi
void TrungTamSuaChua::LietKeChiPhiCao(int iNguongChiPhi) {
    bool bCoPhieu = false;
    for (PhieuSuaChua* p = pHead; p != NULL; p = p->pNext) {
        if (p->iChiPhi > iNguongChiPhi) {
            bCoPhieu = true;
            p->display();
        }
    }
    if (!bCoPhieu) {
        cout << "Khong co phieu nao co chi phi > " << iNguongChiPhi << "k." << endl;
    }
}
// c) Lấy ra và xóa n phiếu có ngày tiếp nhận sớm nhất theo thứ tự FIFO
void TrungTamSuaChua::XuLyPhieu(int n) {
    if (n <= 0 || pHead == NULL) {
        return;
    }
    int iDaXuLy = 0;
    while (iDaXuLy < n && pHead != NULL) {
        PhieuSuaChua* pMin = pHead;
        PhieuSuaChua* pPrevMin = NULL;
        PhieuSuaChua* pPrev = pHead;
        PhieuSuaChua* pCurr = pHead->pNext;
        while (pCurr != NULL) {
            if (laNgaySomHon(pCurr->dNgayNhan, pMin->dNgayNhan)) {
                pMin = pCurr;
                pPrevMin = pPrev;
            }
            pPrev = pCurr;
            pCurr = pCurr->pNext;
        }
        cout << "Xu ly " << (iDaXuLy + 1) << ": ";
        pMin->display();
        if (pMin == pHead) {
            removeHead();
        } else {
            removeAfter(pPrevMin);
        }
        iDaXuLy++;
    }
}
int main() {
    TrungTamSuaChua ds;
    ds.ThemPhieu(PhieuSuaChua("P03", "Nguyen Van A", 500, Date(15, 12, 2026)));
    ds.ThemPhieu(PhieuSuaChua("P01", "Tran Thi B", 250, Date(10, 12, 2026)));
    ds.ThemPhieu(PhieuSuaChua("P05", "Le Van C", 800, Date(10, 12, 2026)));
    ds.ThemPhieu(PhieuSuaChua("P02", "Pham Thi D", 400, Date(12, 12, 2026)));
    PhieuSuaChua* pMoi = ds.ThemPhieu(PhieuSuaChua("P04", "Hoang Van E", 1200, Date(8, 12, 2026)));
    cout << "Phieu vua them: ";
    if (pMoi != NULL) pMoi->display();
    cout << "\nDanh sach ban dau:\n";
    ds.display();
    cout << "\n--- Cau b (> 450k) ---\n";
    ds.LietKeChiPhiCao(450);
    cout << "\n--- Cau c (xu ly 3 phieu) ---\n";
    ds.XuLyPhieu(3);
    cout << "Danh sach con lai:\n";
    ds.display();
    cout << "\n--- Test bien (xu ly 5 phieu) ---\n";
    ds.XuLyPhieu(5);
    cout << "Danh sach con lai:\n";
    ds.display();
    return 0;
}
