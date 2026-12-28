#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
class DonHang {
public:
    string sMaDH;
    string sKhuVuc;
    int iGiaTri;
    int iTrangThai;
    DonHang* pNext;
    DonHang() {
        sMaDH="";
        sKhuVuc="";
        iGiaTri=0;
        iTrangThai=0;
        pNext=NULL;
    }
    DonHang(string maDH, string khuVuc, int giaTri, int trangThai) {
        sMaDH=maDH;
        sKhuVuc=khuVuc;
        iGiaTri=giaTri;
        iTrangThai=trangThai;
        pNext=NULL;
    }
    friend ostream& operator << (ostream& xuat, const DonHang& p) {
        string sTT="Khac";
        if (p.iTrangThai==0) sTT="Da huy";
        else if (p.iTrangThai==1) sTT="Cho giao";
        else if (p.iTrangThai==2) sTT="Da giao";
        xuat<<p.sMaDH<<" | KV: "<<p.sKhuVuc<<" | Gia tri: "<<p.iGiaTri<<" k | Trang thai: "<<p.iTrangThai<<" ("<<sTT<<")";
        return xuat;
    }
    void display() {
        cout<<*this<<endl;
    }
};
class DSDonHang {
private:
    DonHang* pHead;
    DonHang* pTail;
    int iSize;
public:
    DSDonHang();
    ~DSDonHang();
    void addTail(DonHang data);
    void removeHead();
    void removeAfter(DonHang* node);
    void display();
    void clear();
    int XoaDonDaHuy();
    double TyLeGiaoThanhCong(string khuVuc);
    void DuaDonGiaCaoLenDau(int nguong);
};
DSDonHang::DSDonHang() {
    pHead=pTail=NULL;
    iSize=0;
}
DSDonHang::~DSDonHang() {
    clear();
}
void DSDonHang::addTail(DonHang data) {
    DonHang* pAdd=new DonHang(data);
    pAdd->pNext=NULL;
    if (pHead==NULL) {
        pHead=pTail=pAdd;
    } else {
        pTail->pNext=pAdd;
        pTail=pAdd;
    }
    iSize++;
}
void DSDonHang::removeHead() {
    if (pHead!=NULL) {
        DonHang* pTemp=pHead;
        pHead=pHead->pNext;
        delete pTemp;
        if (pHead==NULL) pTail=NULL;
        iSize--;
    }
}
void DSDonHang::removeAfter(DonHang* node) {
    if (node!=NULL) {
        DonHang* pTemp=node->pNext;
        if (pTemp!=NULL) {
            if (pTemp==pTail) { pTail=node; }
            node->pNext=pTemp->pNext;
            delete pTemp;
            iSize--;
        }
    } else { removeHead(); }
}
void DSDonHang::clear() {
    while (pHead!=NULL) removeHead();
}
void DSDonHang::display() {
    DonHang* pWalker=pHead;
    while (pWalker!=NULL) {
        pWalker->display();
        pWalker=pWalker->pNext;
    }
}
int DSDonHang::XoaDonDaHuy() {
    int iDem=0;
    while (pHead!=NULL && pHead->iTrangThai==0) {
        removeHead();
        iDem++;
    }
    DonHang* pWalker=pHead;
    while (pWalker!=NULL && pWalker->pNext!=NULL) {
        if (pWalker->pNext->iTrangThai==0) {
            removeAfter(pWalker);
            iDem++;
        } else {
            pWalker=pWalker->pNext;
        }
    }
    return iDem;
}
double DSDonHang::TyLeGiaoThanhCong(string khuVuc) {
    int iTongDon=0;
    int iThanhCong=0;
    for (DonHang* p=pHead; p!=NULL; p=p->pNext) {
        if (p->sKhuVuc==khuVuc) {
            iTongDon++;
            if (p->iTrangThai==2) iThanhCong++;
        }
    }
    if (iTongDon==0) return 0.0;
    return (double)iThanhCong/iTongDon;
}
void DSDonHang::DuaDonGiaCaoLenDau(int nguong) {
    if (pHead==NULL || pHead==pTail) return;
    DonHang* pHeadCao=NULL;
    DonHang* pTailCao=NULL;
    DonHang* pHeadThap=NULL;
    DonHang* pTailThap=NULL;
    DonHang* p=pHead;
    while (p!=NULL) {
        DonHang* pNextNode=p->pNext;
        p->pNext=NULL;
        if (p->iGiaTri>=nguong) {
            if (pHeadCao==NULL) { pHeadCao=pTailCao=p; }
            else {
                pTailCao->pNext=p;
                pTailCao=p;
            }
        } else {
            if (pHeadThap==NULL) { pHeadThap=pTailThap=p; }
            else {
                pTailThap->pNext=p;
                pTailThap=p;
            }
        }
        p=pNextNode;
    }
    if (pHeadCao==NULL) {
        pHead=pHeadThap;
        pTail=pTailThap;
    } else if (pHeadThap==NULL) {
        pHead=pHeadCao;
        pTail=pTailCao;
    } else {
        pTailCao->pNext=pHeadThap;
        pHead=pHeadCao;
        pTail=pTailThap;
    }
}
int main() {
    DSDonHang ds;
    ds.addTail(DonHang("DH01", "Q1", 300, 0));
    ds.addTail(DonHang("DH02", "Q1", 350, 2));
    ds.addTail(DonHang("DH03", "Q2", 250, 0));
    ds.addTail(DonHang("DH04", "Q1", 500, 1));
    ds.addTail(DonHang("DH05", "Q3", 450, 2));
    ds.addTail(DonHang("DH06", "Q1", 800, 2));
    ds.addTail(DonHang("DH07", "Q2", 200, 0));
    cout << "Danh sach ban dau:\n";
    ds.display();
    cout << fixed << setprecision(2);
    cout << "\n--- Cau b: Ty le giao thanh cong ---\n";
    cout << "Khu vuc Q1: " << ds.TyLeGiaoThanhCong("Q1") << endl;
    cout << "Khu vuc Q9 (khong co): " << ds.TyLeGiaoThanhCong("Q9") << endl;
    cout << "\n--- Cau a: Xoa don da huy ---\n";
    int iDaXoa = ds.XoaDonDaHuy();
    cout << "So don da xoa: " << iDaXoa << endl;
    cout << "Danh sach sau khi xoa:\n";
    ds.display();
    cout << "\n--- Cau c: Dua don gia tri >= 500 len dau ---\n";
    ds.DuaDonGiaCaoLenDau(500);
    ds.display();
    return 0;
}
