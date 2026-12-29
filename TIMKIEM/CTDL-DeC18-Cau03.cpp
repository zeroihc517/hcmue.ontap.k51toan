#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
struct TaiLieu {
    string sMaTL;
    string sLoai;
    int iLuotTai;
    int iDungLuong;
    TaiLieu* pNext;
    TaiLieu() {
        sMaTL = "";
        sLoai = "";
        iLuotTai = 0;
        iDungLuong = 0;
        pNext = NULL;
    }
    TaiLieu(string maTL, string loai, int luotTai, int dungLuong) {
        sMaTL = maTL;
        sLoai = loai;
        iLuotTai = luotTai;
        iDungLuong = dungLuong;
        pNext = NULL;
    }
    friend ostream& operator << (ostream& xuat, const TaiLieu& p) {
        xuat << p.sMaTL << " | Loai: " << p.sLoai
             << " | Luot tai: " << p.iLuotTai
             << " | Dung luong: " << p.iDungLuong << " MB";
        return xuat;
    }
    void display() {
        cout << *this << endl;
    }
};
struct DSHocLieu {
    TaiLieu* pHead;
    TaiLieu* pTail;
    int iSize;
    DSHocLieu();
    ~DSHocLieu();
    void addHead(TaiLieu data);
    void addAfter(TaiLieu* node, TaiLieu data);
    void removeHead();
    void display();
    void clear();
    TaiLieu* ThemTaiLieu(TaiLieu t);
    double TrungBinhLuotTai(string loai);
    void TachTaiLieuLon(int m, DSHocLieu& dsLon);
};
DSHocLieu::DSHocLieu() {
    pHead = pTail = NULL;
    iSize = 0;
}
DSHocLieu::~DSHocLieu() {
    clear();
}
void DSHocLieu::addHead(TaiLieu data) {
    TaiLieu* pAdd = new TaiLieu(data);
    pAdd->pNext = NULL;
    if (pHead == NULL) {
        pHead = pTail = pAdd;
    } else {
        pAdd->pNext = pHead;
        pHead = pAdd;
    }
    iSize++;
}
void DSHocLieu::addAfter(TaiLieu* node, TaiLieu data) {
    if (node != NULL) {
        TaiLieu* pAdd = new TaiLieu(data);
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
void DSHocLieu::removeHead() {
    if (pHead != NULL) {
        TaiLieu* pTemp = pHead;
        pHead = pHead->pNext;
        delete pTemp;
        if (pHead == NULL) {
            pTail = NULL;
        }
        iSize--;
    }
}
void DSHocLieu::display() {
    if (pHead == NULL) { return; }
    TaiLieu* pWalker = pHead;
    while (pWalker != NULL) {
        pWalker->display();
        pWalker = pWalker->pNext;
    }
}
void DSHocLieu::clear() {
    while (pHead != NULL) { removeHead(); }
}
bool DungTruoc(const TaiLieu& a, const TaiLieu& b) {
    if (a.iLuotTai != b.iLuotTai) {
        return a.iLuotTai > b.iLuotTai;
    }
    return a.sMaTL < b.sMaTL;
}
TaiLieu* DSHocLieu::ThemTaiLieu(TaiLieu t) {
    if (pHead == NULL || DungTruoc(t, *pHead)) {
        addHead(t);
        return pHead;
    }
    TaiLieu* p = pHead;
    while (p->pNext != NULL && DungTruoc(*(p->pNext), t)) {
        p = p->pNext;
    }
    addAfter(p, t);
    return p->pNext;
}
double DSHocLieu::TrungBinhLuotTai(string loai) {
    long long lTongLuotTai = 0;
    int iDem = 0;
    for (TaiLieu* p = pHead; p != NULL; p = p->pNext) {
        if (p->sLoai == loai) {
            lTongLuotTai += p->iLuotTai;
            iDem++;
        }
    }
    if (iDem == 0) { return 0.0; }
    return (double)lTongLuotTai / iDem;
}
void DSHocLieu::TachTaiLieuLon(int m, DSHocLieu& dsLon) {
    if (this == &dsLon || pHead == NULL) { return; }
    TaiLieu* pHeadGiu = NULL;
    TaiLieu* pTailGiu = NULL;
    int iSizeGiu = 0;
    TaiLieu* pHeadLon = NULL;
    TaiLieu* pTailLon = NULL;
    int iSizeLon = 0;
    TaiLieu* pWalker = pHead;
    while (pWalker != NULL) {
        TaiLieu* pNextNode = pWalker->pNext;
        pWalker->pNext = NULL;
        if (pWalker->iDungLuong > m) {
            if (pHeadLon == NULL) {
                pHeadLon = pTailLon = pWalker;
            } else {
                pTailLon->pNext = pWalker;
                pTailLon = pWalker;
            }
            iSizeLon++;
        } else {
            if (pHeadGiu == NULL) {
                pHeadGiu = pTailGiu = pWalker;
            } else {
                pTailGiu->pNext = pWalker;
                pTailGiu = pWalker;
            }
            iSizeGiu++;
        }
        pWalker = pNextNode;
    }
    pHead = pHeadGiu;
    pTail = pTailGiu;
    iSize = iSizeGiu;
    dsLon.pHead = pHeadLon;
    dsLon.pTail = pTailLon;
    dsLon.iSize = iSizeLon;
}
int main() {
    DSHocLieu ds, dsLon;
    cout << "--- Cau a: Them tai lieu vao ds ---\n";
    ds.ThemTaiLieu(TaiLieu("TL03", "PDF", 500, 15));
    ds.ThemTaiLieu(TaiLieu("TL01", "VIDEO", 800, 40));
    ds.ThemTaiLieu(TaiLieu("TL05", "PDF", 500, 50));
    ds.ThemTaiLieu(TaiLieu("TL02", "VIDEO", 1200, 200));
    ds.ThemTaiLieu(TaiLieu("TL04", "SLIDE", 300, 90));
    ds.ThemTaiLieu(TaiLieu("TL00", "PDF", 500, 80));
    TaiLieu* pMoi = ds.ThemTaiLieu(TaiLieu("TL06", "PDF", 200, 10));
    cout << "Tai lieu vua them:\n";
    if (pMoi != NULL) pMoi->display();
    cout << "\nDanh sach ds ban dau (giam dan luot tai, bang nhau tang dan ma):\n";
    ds.display();
    cout << fixed << setprecision(2);
    cout << "\n--- Cau b: So luot tai trung binh ---\n";
    cout << "Loai PDF: " << ds.TrungBinhLuotTai("PDF") << endl;
    cout << "Loai VIDEO: " << ds.TrungBinhLuotTai("VIDEO") << endl;
    cout << "Loai DOCX (khong co): " << ds.TrungBinhLuotTai("DOCX") << endl;
    cout << "\n--- Cau c: Tach tai lieu co dung luong > 50 MB ---\n";
    ds.TachTaiLieuLon(50, dsLon);
    cout << "ds con lai (<= 50 MB):\n";
    ds.display();
    cout << "dsLon (> 50 MB):\n";
    dsLon.display();
    return 0;
}
