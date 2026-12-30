#include <iostream>
#include <string>
using namespace std;
class Date {
public:
    int d, m, y;
    Date() {
        d=1;
        m=1;
        y=1900;
    }
    Date(int day, int month, int year) {
        d=day;
        m=month;
        y=year;
    }
    friend ostream& operator << (ostream& xuat, const Date& p) {
        xuat<<p.d<<"/"<<p.m<<"/"<<p.y;
        return xuat;
    }
};
class Kho;
class HangHoa {
    friend class Kho;
public:
    string sMaHH;
    string sTenHH;
    Date dNgayNhap;
    int iGiatri;
private:
    HangHoa* pNext;
public:
    HangHoa() {
        sMaHH="";
        sTenHH="";
        iGiatri=0;
        pNext=NULL;
    }
    HangHoa(string ma, string ten, Date ngay, int giaTri) {
        sMaHH=ma;
        sTenHH=ten;
        dNgayNhap=ngay;
        iGiatri=giaTri;
        pNext=NULL;
    }
    friend ostream& operator<<(ostream& os, const HangHoa& h) {
        os<<"Ma HH: "<<h.sMaHH<<" | Ten: "<<h.sTenHH<<" | Gia tri: "<<h.iGiatri<<" | Ngay nhap: "<<h.dNgayNhap;
        return os;
    }
    void display() {
        cout<<*this<<endl;
    }
};
// Cach 2: Khong dung ham ban friend class va class Kho;
// class Hang Hoa {
//    public:
//        string sMaHH;
//        string sTenHH;
//        Date dNgayNhap;
//        int iGiatri;
//        HangHoa* pNext;
//        ... cac ham con lai binh thuong
// }
class Kho {
private:
    HangHoa* pHead;
    HangHoa* pTail;
    int iSize;
public:
    Kho();
    ~Kho();
    void addHead(HangHoa data);
    void addAfter(HangHoa* node, HangHoa data);
    void removeHead();
    void removeAfter(HangHoa* node);
    void display();
    void clear();
    HangHoa* themHH(HangHoa h);                  
    void LocHangHoaTinhThue(int iGiatriTinhThue); 
    HangHoa XuatKho(int n);
};
Kho::Kho() {
    pHead=pTail=NULL;
    iSize=0;
}
Kho::~Kho() {
    clear();
}
void Kho::addHead(HangHoa data) {
    HangHoa* pAdd=new HangHoa(data);
    pAdd->pNext=NULL;
    if (pHead==NULL) {
        pHead=pTail=pAdd;
    } else {
        pAdd->pNext=pHead;
        pHead=pAdd;
    }
    iSize++;
}
void Kho::addAfter(HangHoa* node, HangHoa data) {
    if (node!=NULL) {
        HangHoa* pAdd=new HangHoa(data);
        pAdd->pNext=node->pNext;
        node->pNext=pAdd;
        if (node==pTail) pTail=pAdd;
        iSize++;
    } else {
        addHead(data);
    }
}
void Kho::removeHead() {
    if (pHead!=NULL) {
        HangHoa* pTemp=pHead;
        pHead=pHead->pNext;
        delete pTemp;
        if (pHead==NULL) pTail=NULL;
        iSize--;
    }
}
void Kho::removeAfter(HangHoa* node) {
    HangHoa* pTemp;
    if (node!=NULL) {
        pTemp=node->pNext;
        if (pTemp!=NULL) {
            if (pTemp==pTail) pTail=node;
            node->pNext=pTemp->pNext;
            delete pTemp;
            iSize--;
        }
    } else { removeHead(); }
}
void Kho::display() {
    if (pHead==NULL) { return; }
    HangHoa* pWalker=pHead;
    while (pWalker!=NULL) {
        pWalker->display();
        pWalker=pWalker->pNext;
    }
}
void Kho::clear() {
    while (pHead !=NULL) { removeHead(); }
}
HangHoa* Kho::themHH(HangHoa h) {
    if (pHead==NULL || h.sMaHH<pHead->sMaHH) {
        addHead(h);
        return pHead;
    }
    HangHoa* p1=pHead;
    HangHoa* p2=pHead->pNext;
    while (p2!=NULL && p2->sMaHH<=h.sMaHH) {
        p1=p2;
        p2=p2->pNext;
    }
    addAfter(p1, h);
    return p1->pNext;
}
void Kho::LocHangHoaTinhThue(int iGiatriTinhThue) {
    HangHoa* p=pHead;
    bool bCoHang=false;
    while (p!=NULL) {
        if (p->iGiatri>iGiatriTinhThue) {
            bCoHang=true;
            p->display();
        }
        p=p->pNext;
    }
    if (!bCoHang) cout<<"khong co hang hoa nao co gia tri > "<<iGiatriTinhThue<<endl;
}
bool laNgaySomHon(const Date& d1, const Date& d2) {
    if (d1.y != d2.y) return d1.y < d2.y;
    if (d1.m != d2.m) return d1.m < d2.m;
    return d1.d < d2.d;
}
HangHoa Kho::XuatKho(int n) {
    HangHoa hhCuoi;
    if (n <= 0 || pHead == NULL) {
        cout << "  Khong co hang hoa nao duoc xuat kho." << endl;
        return hhCuoi;
    }

    int iDaXuat = 0;
    while (iDaXuat < n && pHead != NULL) {
        HangHoa* pMin = pHead;
        HangHoa* pPrevMin = NULL;

        HangHoa* pPrev = pHead;
        HangHoa* pCurr = pHead->pNext;
        while (pCurr != NULL) {
            if (laNgaySomHon(pCurr->dNgayNhap, pMin->dNgayNhap)) {
                pMin = pCurr;
                pPrevMin = pPrev;
            }
            pPrev = pCurr;
            pCurr = pCurr->pNext;
        }

        // Lưu bản sao và ngắt liên kết pNext để tránh con trỏ treo sau khi xóa nút
        hhCuoi = *pMin;
        hhCuoi.pNext = NULL;

        cout << (iDaXuat + 1) << ". " << hhCuoi.sTenHH
             << " (Ma: " << hhCuoi.sMaHH
             << ", Ngay nhap: " << hhCuoi.dNgayNhap << ")" << endl;

        if (pMin == pHead) {
            removeHead();
        } else {
            removeAfter(pPrevMin);
        }

        iDaXuat++;
    }

    return hhCuoi;
}
int main() {
    Kho k;
    k.themHH(HangHoa("HH03", "Nuoc ngot", Date(12, 12, 2026), 150000));
    k.themHH(HangHoa("HH01", "Sua tuoi", Date(15, 12, 2026), 200000));
    k.themHH(HangHoa("HH05", "Ca phe", Date(10, 12, 2026), 350000));
    k.themHH(HangHoa("HH02", "Banh mi", Date(10, 12, 2026), 120000));
    HangHoa* pMoi = k.themHH(HangHoa("HH04", "Gao ST25", Date(8, 12, 2026), 500000));
    if (pMoi != NULL) pMoi->display();
    k.display();
    k.LocHangHoaTinhThue(200000);
    HangHoa hhCuoi = k.XuatKho(3);
    if (hhCuoi.sMaHH != "") hhCuoi.display();
    k.display();
    k.XuatKho(5);
    k.display();
    return 0;
}
