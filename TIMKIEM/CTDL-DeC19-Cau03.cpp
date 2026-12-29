#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
class SuatChieu {
public:
    string sMaSuat;
    string sMaPhim;
    int iSoVe;
    int iSucChua;
    SuatChieu* pNext;
    SuatChieu() {
        sMaSuat="";
        sMaPhim="";
        iSoVe=0;
        iSucChua=0;
        pNext=NULL;
    }
    SuatChieu(string maSuat, string maPhim, int soVe, int sucChua) {
        sMaSuat=maSuat;
        sMaPhim=maPhim;
        iSoVe=soVe;
        iSucChua=sucChua;
        pNext=NULL;
    }
    friend ostream& operator << (ostream& xuat, const SuatChieu& p) {
        xuat<<p.sMaSuat<<" | Phim: "<<p.sMaPhim<<" | Ve: "<<p.iSoVe<<"/"<<p.iSucChua;
        return xuat;
    }
    void display() {
        cout<<*this<<endl;
    }
};
class DSSuatChieu {
private:
    SuatChieu* pHead;
    SuatChieu* pTail;
    int iSize;
public:
    DSSuatChieu();
    ~DSSuatChieu();
    void addTail(SuatChieu data);
    void removeHead();
    void removeAfter(SuatChieu* node);
    void display();
    void clear();
    bool XoaSuat(string ma);
    double TyLeLapDay(string maPhim);
    void Tron(DSSuatChieu& ds2);
};
DSSuatChieu::DSSuatChieu() {
    pHead=NULL;
    pTail=NULL;
    iSize=0;
}
DSSuatChieu::~DSSuatChieu() {
    clear();
}
void DSSuatChieu::addTail(SuatChieu data) {
    SuatChieu* pAdd=new SuatChieu(data);
    if (pHead==NULL) {
        pHead=pTail=pAdd;
    } else {
        pTail->pNext=pAdd;
        pTail=pAdd;
    }
    iSize++;
}
void DSSuatChieu::removeHead() {
    if (pHead!=NULL) {
        SuatChieu* pTemp=pHead;
        pHead=pHead->pNext;
        delete pTemp;
        if (pHead==NULL) pTail=NULL;
        iSize--;
    }
}
void DSSuatChieu::removeAfter(SuatChieu* node) {
    if (node!=NULL) {
        SuatChieu* pTemp=node->pNext;
        if (pTemp!=NULL) {
            if (pTemp==pTail) { pTail=node; }
            node->pNext=pTemp->pNext;
            delete pTemp;
            iSize--;
        }
    } else { removeHead(); }
}
void DSSuatChieu::clear() {
    while (pHead!=NULL) { removeHead(); }
}
void DSSuatChieu::display() {
    if (pHead==NULL) { return; }
    SuatChieu* pWalker=pHead;
    while (pWalker!=NULL) {
        pWalker->display();
        pWalker=pWalker->pNext;
    }
}
bool DSSuatChieu::XoaSuat(string ma) {
    if (pHead==NULL) {
        return false;
    }
    if (pHead->sMaSuat==ma) {
        removeHead();
        return true;
    }
    SuatChieu* p=pHead;
    while (p->pNext!=NULL && p->pNext->sMaSuat<ma) {
        p=p->pNext;
    }
    if (p->pNext==NULL || p->pNext->sMaSuat!=ma) {
        return false;
    }
    removeAfter(p);
    return true;
}
double DSSuatChieu::TyLeLapDay(string maPhim) {
    long long lTongVe=0;
    long long lTongSucChua=0;
    for (SuatChieu* p=pHead; p!=NULL; p=p->pNext) {
        if (p->sMaPhim==maPhim) {
            lTongVe+=p->iSoVe;
            lTongSucChua+=p->iSucChua;
        }
    }
    if (lTongSucChua==0) return 0.0;
    return (double)lTongVe/lTongSucChua;
}
void DSSuatChieu::Tron(DSSuatChieu& ds2) {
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

    SuatChieu* p1 = pHead;
    SuatChieu* p2 = ds2.pHead;
    SuatChieu* pNewHead = NULL;
    SuatChieu* pNewTail = NULL;

    // Chọn nút đầu nhỏ hơn làm pNewHead
    if (p1->sMaSuat < p2->sMaSuat) {
        pNewHead = pNewTail = p1;
        p1 = p1->pNext;
    } else {
        pNewHead = pNewTail = p2;
        p2 = p2->pNext;
    }

    // Nối lần lượt các nút còn lại theo thứ tự tăng dần
    while (p1 != NULL && p2 != NULL) {
        if (p1->sMaSuat < p2->sMaSuat) {
            pNewTail->pNext = p1;
            pNewTail = p1;
            p1 = p1->pNext;
        } else {
            pNewTail->pNext = p2;
            pNewTail = p2;
            p2 = p2->pNext;
        }
    }

    // Nối phần còn lại và cập nhật pNewTail
    if (p1 != NULL) {
        pNewTail->pNext = p1;
        pNewTail = pTail;
    } else if (p2 != NULL) {
        pNewTail->pNext = p2;
        pNewTail = ds2.pTail;
    }

    // Cập nhật cả hai danh sách
    pHead = pNewHead;
    pTail = pNewTail;
    iSize += ds2.iSize;

    ds2.pHead = ds2.pTail = NULL;
    ds2.iSize = 0;
}
int main() {
    DSSuatChieu ds1, ds2;
    ds1.addTail(SuatChieu("SC01", "P01", 80, 100));
    ds1.addTail(SuatChieu("SC03", "P02", 50, 100));
    ds1.addTail(SuatChieu("SC05", "P01", 70, 100));
    ds1.addTail(SuatChieu("SC07", "P03", 40, 80));
    ds2.addTail(SuatChieu("SC02", "P01", 60, 80));
    ds2.addTail(SuatChieu("SC04", "P03", 90, 120));
    ds2.addTail(SuatChieu("SC08", "P02", 30, 60));
    cout << "Danh sach ds1 ban dau:\n";
    ds1.display();
    cout << fixed << setprecision(2);
    cout << "\n--- Cau b: Ty le lap day ---\n";
    cout << "Phim P01: " << ds1.TyLeLapDay("P01") << endl;
    cout << "Phim P99 (khong co): " << ds1.TyLeLapDay("P99") << endl;
    cout << "\n--- Cau a: Xoa suat chieu ---\n";
    cout << "Xoa SC03: " << (ds1.XoaSuat("SC03") ? "Thanh cong" : "Khong tim thay") << endl;
    cout << "Xoa SC99: " << (ds1.XoaSuat("SC99") ? "Thanh cong" : "Khong tim thay") << endl;
    cout << "ds1 sau khi xoa:\n";
    ds1.display();
    cout << "\n--- Cau c: Tron ds1 va ds2 ---\n";
    ds1.Tron(ds2);
    cout << "ds1 sau khi tron:\n";
    ds1.display();
    cout << "ds2 sau khi tron:\n";
    ds2.display();
    return 0;
}
