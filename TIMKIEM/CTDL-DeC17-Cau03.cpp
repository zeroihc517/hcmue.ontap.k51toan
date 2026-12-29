#include <iostream>
#include <string>
using namespace std;
class GioBay {
public:
    int iGio, iPhut;
    GioBay(int gio = 0, int phut = 0) {
        iGio = gio;
        iPhut = phut;
    }
    friend ostream& operator << (ostream& xuat, const GioBay& g) {
        if (g.iGio < 10) xuat << "0";
        xuat << g.iGio << ":";
        if (g.iPhut < 10) xuat << "0";
        xuat << g.iPhut;
        return xuat;
    }
};
class ChuyenBay {
public:
    string sMaCB;
    string sNoiDen;
    GioBay gKhoiHanh;
    int iSoGheTrong;
    int iTrangThai;
    ChuyenBay* pNext;
    ChuyenBay() {
        sMaCB = "";
        sNoiDen = "";
        iSoGheTrong = 0;
        iTrangThai = 0;
        pNext = NULL;
    }
    ChuyenBay(string maCB, string noiDen, GioBay khoiHanh, int soGheTrong, int trangThai) {
        sMaCB = maCB;
        sNoiDen = noiDen;
        gKhoiHanh = khoiHanh;
        iSoGheTrong = soGheTrong;
        iTrangThai = trangThai;
        pNext = NULL;
    }
    friend ostream& operator << (ostream& xuat, const ChuyenBay& p) {
        string sTT = "Khac";
        if (p.iTrangThai == 0) sTT = "Da huy";
        else if (p.iTrangThai == 1) sTT = "Con ve";
        else if (p.iTrangThai == 2) sTT = "Het ve";
        else if (p.iTrangThai == 3) sTT = "Da khoi hanh";
        xuat << p.sMaCB << " | Den: " << p.sNoiDen
             << " | Gio bay: " << p.gKhoiHanh
             << " | Ghe trong: " << p.iSoGheTrong
             << " | Trang thai: " << p.iTrangThai << " (" << sTT << ")";
        return xuat;
    }
    void display() {
        cout << *this << endl;
    }
};
class ListChuyenBay {
private:
    ChuyenBay* pHead;
    ChuyenBay* pTail;
    int iSize;
public:
    ListChuyenBay();
    ~ListChuyenBay();
    void addHead(ChuyenBay data);
    void addTail(ChuyenBay data);
    void addAfter(ChuyenBay* node, ChuyenBay data);
    ChuyenBay* search(string sMaCB);
    void removeHead();
    void removeAfter(ChuyenBay* node);
    void display();
    void clear();
    bool ThemChuyenBay(ChuyenBay cb);
    bool DatVe(string sMaCB, int iSoVe);
    int XoaChuyenBayKhongHoatDong();
    ListChuyenBay LocChuyenBayConVe(string sNoiDen);
};
ListChuyenBay::ListChuyenBay() {
    pHead = pTail = NULL;
    iSize = 0;
}
ListChuyenBay::~ListChuyenBay() {
    clear();
}
void ListChuyenBay::addHead(ChuyenBay data) {
    ChuyenBay* pAdd = new ChuyenBay(data);
    pAdd->pNext = NULL;
    if (pHead == NULL) {
        pHead = pTail = pAdd;
    } else {
        pAdd->pNext = pHead;
        pHead = pAdd;
    }
    iSize++;
}
void ListChuyenBay::addTail(ChuyenBay data) {
    ChuyenBay* pAdd = new ChuyenBay(data);
    pAdd->pNext = NULL;
    if (pHead == NULL) {
        pHead = pTail = pAdd;
    } else {
        pTail->pNext = pAdd;
        pTail = pAdd;
    }
    iSize++;
}
void ListChuyenBay::addAfter(ChuyenBay* node, ChuyenBay data) {
    if (node != NULL) {
        ChuyenBay* pAdd = new ChuyenBay(data);
        pAdd->pNext = node->pNext;
        node->pNext = pAdd;
        if (node == pTail) {
            pTail = pAdd;
        }
        iSize++;
    } else {
        addHead(data);
    }
}
ChuyenBay* ListChuyenBay::search(string sMaCB) {
    ChuyenBay* pWalker = pHead;
    while (pWalker != NULL && pWalker->sMaCB != sMaCB) {
        pWalker = pWalker->pNext;
    }
    return pWalker;
}
void ListChuyenBay::removeHead() {
    if (pHead != NULL) {
        ChuyenBay* pTemp = pHead;
        pHead = pHead->pNext;
        delete pTemp;
        if (pHead == NULL) { pTail = NULL; }
        iSize--;
    }
}
void ListChuyenBay::removeAfter(ChuyenBay* node) {
    if (node != NULL) {
        ChuyenBay* pTemp = node->pNext;
        if (pTemp != NULL) {
            if (pTemp == pTail) {
                pTail = node;
            }
            node->pNext = pTemp->pNext;
            delete pTemp;
            iSize--;
        }
    } else {
        removeHead();
    }
}
void ListChuyenBay::display() {
    if (pHead == NULL) {
        return;
    }
    ChuyenBay* pWalker = pHead;
    while (pWalker != NULL) {
        pWalker->display();
        pWalker = pWalker->pNext;
    }
}
void ListChuyenBay::clear() {
    while (pHead != NULL) { removeHead(); }
}
bool laGioSomHon(const GioBay& g1, const GioBay& g2) {
    if (g1.iGio != g2.iGio) {
        return g1.iGio < g2.iGio;
    }
    return g1.iPhut < g2.iPhut;
}
bool ListChuyenBay::ThemChuyenBay(ChuyenBay cb) {
    if (search(cb.sMaCB) != NULL) {
        return false;
    }
    if (pHead == NULL || laGioSomHon(cb.gKhoiHanh, pHead->gKhoiHanh)) {
        addHead(cb);
        return true;
    }
    ChuyenBay* pPrev = pHead;
    while (pPrev->pNext != NULL && !laGioSomHon(cb.gKhoiHanh, pPrev->pNext->gKhoiHanh)) {
        pPrev = pPrev->pNext;
    }
    addAfter(pPrev, cb);
    return true;
}
bool ListChuyenBay::DatVe(string sMaCB, int iSoVe) {
    ChuyenBay* p = search(sMaCB);
    if (p == NULL || p->iTrangThai != 1 || iSoVe <= 0 || iSoVe > p->iSoGheTrong) {
        return false;
    }
    p->iSoGheTrong -= iSoVe;
    if (p->iSoGheTrong == 0) {
        p->iTrangThai = 2;
    }
    return true;
}
int ListChuyenBay::XoaChuyenBayKhongHoatDong() {
    int iDem = 0;
    while (pHead != NULL && (pHead->iTrangThai == 0 || pHead->iTrangThai == 3)) {
        removeHead();
        iDem++;
    }
    ChuyenBay* pWalker = pHead;
    while (pWalker != NULL && pWalker->pNext != NULL) {
        if (pWalker->pNext->iTrangThai == 0 || pWalker->pNext->iTrangThai == 3) {
            removeAfter(pWalker);
            iDem++;
        } else {
            pWalker = pWalker->pNext;
        }
    }
    return iDem;
}
ListChuyenBay ListChuyenBay::LocChuyenBayConVe(string sNoiDen) {
    ListChuyenBay dsKetQua;
    for (ChuyenBay* p = pHead; p != NULL; p = p->pNext) {
        if (p->sNoiDen == sNoiDen && p->iTrangThai == 1) {
            dsKetQua.addTail(*p);
        }
    }
    return dsKetQua;
}
int main() {
    ListChuyenBay ds;
    cout << "--- Cau a: Them chuyen bay ---\n";
    ds.ThemChuyenBay(ChuyenBay("CB03", "HAN", GioBay(10, 30), 5, 1));
    ds.ThemChuyenBay(ChuyenBay("CB01", "HAN", GioBay(8, 15), 2, 1));
    ds.ThemChuyenBay(ChuyenBay("CB04", "DAD", GioBay(6, 45), 0, 0));
    ds.ThemChuyenBay(ChuyenBay("CB02", "SGN", GioBay(8, 15), 10, 1));
    ds.ThemChuyenBay(ChuyenBay("CB05", "HAN", GioBay(7, 0), 0, 3)); 
    ds.ThemChuyenBay(ChuyenBay("CB08", "HAN", GioBay(9, 10), 4, 1));
    ds.ThemChuyenBay(ChuyenBay("CB06", "HAN", GioBay(12, 0), 0, 2));
    ds.ThemChuyenBay(ChuyenBay("CB07", "PQC", GioBay(15, 20), 0, 3));
    bool bThemTrung = ds.ThemChuyenBay(ChuyenBay("CB01", "DAD", GioBay(9, 0), 5, 1));
    cout << "Them lai CB01 (trung ma): " << (bThemTrung ? "Thanh cong" : "Tu choi") << endl;
    cout << "\nDanh sach ban dau (tang dan theo gio khoi hanh):\n";
    ds.display();
    cout << "\n--- Cau b: Dat ve ---\n";
    cout << "Dat 2 ve CB01 (vua het): " << (ds.DatVe("CB01", 2) ? "Thanh cong" : "That bai") << endl;
    cout << "Dat them 1 ve CB01: " << (ds.DatVe("CB01", 1) ? "Thanh cong" : "That bai") << endl;
    cout << "Dat 6 ve CB03 (vuot ghe): " << (ds.DatVe("CB03", 6) ? "Thanh cong" : "That bai") << endl;
    cout << "Dat 0 ve CB03: " << (ds.DatVe("CB03", 0) ? "Thanh cong" : "That bai") << endl;
    cout << "Dat 1 ve CB04 (da huy): " << (ds.DatVe("CB04", 1) ? "Thanh cong" : "That bai") << endl;
    cout << "Dat 1 ve CB99 (khong co): " << (ds.DatVe("CB99", 1) ? "Thanh cong" : "That bai") << endl;
    cout << "Dat 3 ve CB03: " << (ds.DatVe("CB03", 3) ? "Thanh cong" : "That bai") << endl;
    cout << "\nDanh sach sau khi dat ve:\n";
    ds.display();
    cout << "\n--- Cau c: Xoa chuyen bay khong hoat dong (TT 0 hoac 3) ---\n";
    int iDaXoa = ds.XoaChuyenBayKhongHoatDong();
    cout << "So chuyen bay da xoa: " << iDaXoa << endl;
    cout << "Danh sach con lai:\n";
    ds.display();
    cout << "\n--- Cau d: Loc chuyen bay den HAN con ve ---\n";
    ListChuyenBay dsLoc = ds.LocChuyenBayConVe("HAN");
    dsLoc.display();
    cout << "\nKiem tra doc lap (dat 2 ve CB08 tren dsLoc):\n";
    dsLoc.DatVe("CB08", 2);
    cout << "dsLoc:\n";
    dsLoc.display();
    cout << "ds goc (phai giu nguyen CB08 con 4 ghe):\n";
    ds.display();
    cout << "\nLoc chuyen bay den HUI con ve:\n";
    ListChuyenBay dsRong = ds.LocChuyenBayConVe("HUI");
    dsRong.display();
    return 0;
}
