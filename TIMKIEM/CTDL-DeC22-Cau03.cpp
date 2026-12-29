#include <iostream>
#include <string>
using namespace std;
struct YeuCau {
    string sMaYC;
    string sPhongBan;
    int iMucUuTien;
    int iThoiGianXL;
    YeuCau* pNext;
    YeuCau() {
        sMaYC="";
        sPhongBan="";
        iMucUuTien=1;
        iThoiGianXL=0;
        pNext=NULL;
    }
    YeuCau(string maYC, string phongBan, int mucUuTien, int thoiGianXL) {
        sMaYC=maYC;
        sPhongBan=phongBan;
        iMucUuTien=mucUuTien;
        iThoiGianXL=thoiGianXL;
        pNext=NULL;
    }
    friend ostream& operator << (ostream& xuat, const YeuCau& p) {
        string sTenUT="Khac";
        if (p.iMucUuTien==1) sTenUT="Thap";
        else if (p.iMucUuTien==2) sTenUT="Trung binh";
        else if (p.iMucUuTien==3) sTenUT="Cao";
        xuat<<p.sMaYC<<" | PB: "<<p.sPhongBan<<" | Uu tien: "<<p.iMucUuTien<<" ("<<sTenUT<<")"<<" | TG: "<<p.iThoiGianXL<<" phut";
        return xuat;
    }
    void display() { cout<< *this<<endl; }
};
struct DSYeuCau {
    YeuCau* pHead;
    YeuCau* pTail;
    int iSize;
    DSYeuCau();
    ~DSYeuCau();
    void addHead(YeuCau data);
    void addAfter(YeuCau* node, YeuCau data);
    YeuCau* search(string maYC);
    void removeHead();
    void display();
    void clear();
    YeuCau* ThemYeuCau(YeuCau yc);
    double TrungBinhThoiGian(string phongBan, int mucUuTien); 
    void TronYeuCau(DSYeuCau& ds2);
};
DSYeuCau::DSYeuCau() {
    pHead=pTail=NULL;
    iSize=0;
}
DSYeuCau::~DSYeuCau() {
    clear();
}
void DSYeuCau::addHead(YeuCau data) {
    YeuCau* pAdd=new YeuCau(data);
    pAdd->pNext=NULL;
    if (pHead==NULL) {
        pHead=pTail=pAdd;
    } else {
        pAdd->pNext=pHead;
        pHead=pAdd;
    }
    iSize++;
}
void DSYeuCau::addAfter(YeuCau* node, YeuCau data) {
    if (node != NULL) {
        YeuCau* pAdd=new YeuCau(data);
        pAdd->pNext=node->pNext;
        node->pNext=pAdd;
        if (node==pTail) {
            pTail=pAdd;
        }
        iSize++;
    } else { addHead(data); }
}
YeuCau* DSYeuCau::search(string maYC) {
    YeuCau* pWalker=pHead;
    while (pWalker!=NULL && pWalker->sMaYC!=maYC) {
        pWalker=pWalker->pNext;
    }
    return pWalker;
}
void DSYeuCau::removeHead() {
    if (pHead != NULL) {
        YeuCau* pTemp=pHead;
        pHead=pHead->pNext;
        delete pTemp;
        if (pHead==NULL) { pTail=NULL; }
        iSize--;
    }
}
void DSYeuCau::display() {
    if (pHead==NULL) { return; }
    YeuCau* pWalker=pHead;
    while (pWalker!=NULL) {
        pWalker->display();
        pWalker=pWalker->pNext;
    }
}
void DSYeuCau::clear() {
    while (pHead!=NULL) { removeHead(); }
}
bool DungTruoc(const YeuCau& a, const YeuCau& b) {
    if (a.iMucUuTien!=b.iMucUuTien) { return a.iMucUuTien>b.iMucUuTien; }
    return a.sMaYC<b.sMaYC;
}
YeuCau* DSYeuCau::ThemYeuCau(YeuCau yc) {
    if (search(yc.sMaYC) != NULL) {
        return NULL;
    }
    if (pHead == NULL || DungTruoc(yc, *pHead)) {
        addHead(yc);
        return pHead;
    }
    YeuCau* p = pHead;
    while (p->pNext != NULL && DungTruoc(*(p->pNext), yc)) {
        p = p->pNext;
    }
    addAfter(p, yc);
    return p->pNext;
}
double DSYeuCau::TrungBinhThoiGian(string phongBan, int mucUuTien) {
    long long lTongThoiGian = 0;
    int iDem = 0;
    for (YeuCau* p = pHead; p != NULL; p = p->pNext) {
        if (p->sPhongBan == phongBan && p->iMucUuTien >= mucUuTien) {
            lTongThoiGian += p->iThoiGianXL;
            iDem++;
        }
    }
    if (iDem == 0) {
        return 0.0;
    }
    return (double)lTongThoiGian / iDem;
}
void DSYeuCau::TronYeuCau(DSYeuCau& ds2) {
    if (this == &ds2 || ds2.pHead == NULL) {
        return;
    }
    if (pHead == NULL) {
        pHead = ds2.pHead;
        pTail = ds2.pTail;
        iSize = ds2.iSize;
        ds2.pHead = ds2.pTail = NULL;
        ds2.iSize = 0;
        return;
    }
    YeuCau* p1 = pHead;
    YeuCau* p2 = ds2.pHead;
    YeuCau* pNewHead = NULL;
    YeuCau* pNewTail = NULL;
    if (DungTruoc(*p1, *p2)) {
        pNewHead = pNewTail = p1;
        p1 = p1->pNext;
    } else {
        pNewHead = pNewTail = p2;
        p2 = p2->pNext;
    }
    while (p1 != NULL && p2 != NULL) {
        if (DungTruoc(*p1, *p2)) {
            pNewTail->pNext = p1;
            pNewTail = p1;
            p1 = p1->pNext;
        } else {
            pNewTail->pNext = p2;
            pNewTail = p2;
            p2 = p2->pNext;
        }
    }
    if (p1 != NULL) {
        pNewTail->pNext = p1;
        pNewTail = pTail;
    } else if (p2 != NULL) {
        pNewTail->pNext = p2;
        pNewTail = ds2.pTail;
    }
    pHead = pNewHead;
    pTail = pNewTail;
    iSize += ds2.iSize;
    ds2.pHead = ds2.pTail = NULL;
    ds2.iSize = 0;
}
int main() {
    DSYeuCau ds1, ds2;
    cout << "--- Cau a: Them yeu cau vao ds1 ---\n";
    ds1.ThemYeuCau(YeuCau("YC05", "IT", 2, 40));
    ds1.ThemYeuCau(YeuCau("YC02", "KeToan", 3, 30));
    ds1.ThemYeuCau(YeuCau("YC04", "IT", 3, 60));
    ds1.ThemYeuCau(YeuCau("YC01", "NhanSu", 1, 20));
    YeuCau* pTrung = ds1.ThemYeuCau(YeuCau("YC02", "IT", 1, 15));
    cout << "Them lai YC02 (khac muc uu tien): " << (pTrung == NULL ? "Bi tu choi (trung ma)" : "Thanh cong") << endl;
    cout << "\nDanh sach ds1 sau khi them:\n";
    ds1.display();
    cout << "\n--- Cau b: Thoi gian xu ly trung binh ---\n";
    cout << "PB IT, uu tien >= 2: " << ds1.TrungBinhThoiGian("IT", 2) << " phut\n";
    cout << "PB NhanSu, uu tien >= 2: " << ds1.TrungBinhThoiGian("NhanSu", 2) << " phut\n";
    cout << "PB Marketing, uu tien >= 1: " << ds1.TrungBinhThoiGian("Marketing", 1) << " phut\n";
    ds2.ThemYeuCau(YeuCau("YC03", "IT", 3, 50));
    ds2.ThemYeuCau(YeuCau("YC06", "KeToan", 2, 25));
    ds2.ThemYeuCau(YeuCau("YC00", "NhanSu", 1, 10));
    cout << "\nDanh sach ds2 ban dau:\n";
    ds2.display();
    cout << "\n--- Cau c: Tron ds1 va ds2 ---\n";
    ds1.TronYeuCau(ds2);
    cout << "ds1 sau khi tron:\n";
    ds1.display();
    cout << "ds2 sau khi tron:\n";
    ds2.display();
    return 0;
}
