#include <iostream>
#include <string>
using namespace std;
template <class DataType>
class LinkedList;
class BenhNhan {
public:
    string sCCCD;
    string sTenBN;
    int iMaTinh;
    string sMaBenh;
    int iSoLanDieuTri;
    bool bThongBaoBS;
};
template <class DataType>
class Node {
    friend class LinkedList<DataType>;
private:
    DataType _data;
    Node* _pNext;
public:
    Node(DataType data);
    void display();
};
template <class DataType>
Node<DataType>::Node(DataType data) {
    _data=data;
    _pNext=NULL;
}
template <>
void Node<BenhNhan>::display() {
    cout<<"CCCD: "<<_data.sCCCD
        <<" | Ten: "<<_data.sTenBN
        <<" | Ma tinh: "<<_data.iMaTinh
        <<" | Ma benh: "<<_data.sMaBenh
        <<" | So Lan DT: "<<_data.iSoLanDieuTri
        <<" | Thong bao BS: "<<(_data.bThongBaoBS ? "True" : "false")<<endl;
}
template <class DataType>
class LinkedList {
private:
    Node<DataType>* _pHead;
    Node<DataType>* _pTail;
    int _iSize;
public:
    LinkedList();
    ~LinkedList();
    void addTail(DataType data);
    void removeHead();
    void removeAfter(Node<DataType>* node);
    void display();
    void clear();
    void themBenhNhan(string sCCCD, string sTenBN, string sMaBenh);
    void xoaVinhLong();
    void tangLanDieuTri(string sCCCD, string sMaBenh);
    void thongBaoBacSi();
};
template <class DataType>
LinkedList<DataType>::LinkedList() {
    _pHead=NULL;
    _pTail=NULL;
    _iSize=0;
}
template <class DataType>
LinkedList<DataType>::~LinkedList() {
    clear();
}
template <class DataType>
void LinkedList<DataType>::addTail(DataType data) {
    Node<DataType>* pAdd = new Node<DataType>(data);
    if (_pHead == NULL)
        _pHead = _pTail = pAdd;
    else {
        _pTail->_pNext = pAdd;
        _pTail = pAdd;
    }
    _iSize++;
}

template <class DataType>
void LinkedList<DataType>::removeHead() {
    if (_pHead != NULL) {
        Node<DataType>* pTemp = _pHead;
        _pHead = _pHead->_pNext;
        delete pTemp;
        if (_pHead == NULL) { _pTail = NULL; }
        _iSize--;
    }
}

template <class DataType>
void LinkedList<DataType>::removeAfter(Node<DataType>* node) {
    Node<DataType>* pTemp;
    if (node != NULL) {
        pTemp = node->_pNext;
        if (pTemp != NULL) {
            if (pTemp == _pTail) { _pTail = node; }
            node->_pNext = pTemp->_pNext;
            delete pTemp;
            _iSize--;
        }
    } else {
        removeHead();
    }
}
template <class DataType>
void LinkedList<DataType>::display() {
    Node<DataType>* pWalker = _pHead;
    while (pWalker != NULL) {
        pWalker->display();
        pWalker = pWalker->_pNext;
    }
    cout << endl;
}
template <class DataType>
void LinkedList<DataType>::clear() {
    while (_pHead != NULL) { removeHead(); }
}
template <class DataType>
void LinkedList<DataType>::themBenhNhan(string sCCCD, string sTenBN, string sMaBenh) {
    BenhNhan bn;
    bn.sCCCD = sCCCD;
    bn.sTenBN = sTenBN;
    bn.iMaTinh = stoi(sCCCD.substr(0, 3));
    bn.sMaBenh = sMaBenh;
    bn.iSoLanDieuTri = 1;
    bn.bThongBaoBS = false;
    addTail(bn);
}
template <class DataType>
void LinkedList<DataType>::xoaVinhLong() {
    while (_pHead!=NULL && _pHead->_data.iMaTinh==86) {
        removeHead();
    }
    Node<DataType>* p=_pHead;
    while (p!=NULL && p->_pNext!=NULL) {
        if (p->_pNext->_data.iMaTinh==86) {
            removeAfter(p);
        }
        else {
            p=p->_pNext;
        }
    }
}
template <class DataType>
void LinkedList<DataType>::tangLanDieuTri(string sCCCD, string sMaBenh) {
    Node<DataType>* p=_pHead;
    while (p!=NULL) {
        if (p->_data.sCCCD==sCCCD && p->_data.sMaBenh==sMaBenh) {
            p->_data.iSoLanDieuTri++;
            return;
        }
        p=p->_pNext;
    }
}
template <class DataType>
void LinkedList<DataType>::thongBaoBacSi() {
    Node<DataType>* p=_pHead;
    while (p!=NULL) {
        if (p->_data.iSoLanDieuTri>3) {
            p->_data.bThongBaoBS=true;
            p->display();
        }
        p=p->_pNext;
    }
}
int main() {
    LinkedList<BenhNhan> ds;
    // Cau a
    ds.themBenhNhan("086205001111", "Nguyen Van A", "RHM");
    ds.themBenhNhan("095204002222", "Tran Thi B", "TMH");
    ds.themBenhNhan("086203003333", "Le Van C", "CXK");
    ds.themBenhNhan("083205004444", "Pham Thi D", "RHM");
    // Cau b
    cout << "Danh sach benh nhan:\n";
    ds.display();
    // Cau c
    ds.xoaVinhLong();
    cout << "Sau khi xoa benh nhan Vinh Long:\n";
    ds.display();
    // Cau d
    ds.tangLanDieuTri("095204002222", "TMH");
    ds.tangLanDieuTri("095204002222", "TMH");
    ds.tangLanDieuTri("095204002222", "TMH");
    // Cau e
    cout << "Benh nhan can thong bao Bac si:\n";
    ds.thongBaoBacSi();
    return 0;
}
