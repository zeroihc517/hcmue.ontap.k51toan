#include <iostream>
using namespace std;
template <class DataType>
class LinkedList;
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
    _data = data;
    _pNext = NULL;
}
template <class DataType>
void Node<DataType>::display() {
    cout << _data;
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
    void addHead(DataType data);
    void addTail(DataType data);
    void addAfter(Node<DataType>* node, DataType data);
    void removeHead();
    void removeAfter(Node<DataType>* node);
    void remove(DataType data);
    Node<DataType>* search(DataType data);
    void display();
    void clear();
};
template <class DataType>
LinkedList<DataType>::LinkedList() {
    _pHead = NULL;
    _pTail = NULL;
    _iSize = 0;
}
template <class DataType>
LinkedList<DataType>::~LinkedList() {
    clear();
}
template <class DataType>
void LinkedList<DataType>::display() {
    if (_pHead == NULL) {
        cout << "EMPTY" << endl;
        return;
    }
    Node<DataType>* pWalker = _pHead;
    while (pWalker != NULL) {
        pWalker->display();
        if (pWalker->_pNext != NULL) cout << " ";
        pWalker = pWalker->_pNext;
    }
    cout << endl;
}
template <class DataType>
void LinkedList<DataType>::addHead(DataType data) {
    Node<DataType>* pAdd = new Node<DataType>(data);
    if (_pHead == NULL) {
        _pHead = _pTail = pAdd;
    } else {
        pAdd->_pNext = _pHead;
        _pHead = pAdd;
    }
    _iSize++;
}
template <class DataType>
void LinkedList<DataType>::addTail(DataType data) {
    Node<DataType>* pAdd = new Node<DataType>(data);
    if (_pHead == NULL) {
        _pHead = _pTail = pAdd;
    } else {
        _pTail->_pNext = pAdd;
        _pTail = pAdd;
    }
    _iSize++;
}
template <class DataType>
void LinkedList<DataType>::addAfter(Node<DataType>* node, DataType data) {
    if (node != NULL) {
        Node<DataType>* pAdd = new Node<DataType>(data);
        pAdd->_pNext = node->_pNext;
        node->_pNext = pAdd;
        if (node == _pTail) {
            _pTail = pAdd;
        }
        _iSize++;
    } else {
        addHead(data);
    }
}
template <class DataType>
void LinkedList<DataType>::removeHead() {
    if (_pHead != NULL) {
        Node<DataType>* pTemp = _pHead;
        _pHead = _pHead->_pNext;
        delete pTemp;
        if (_pHead == NULL) {
            _pTail = NULL;
        }
        _iSize--;
    }
}
template <class DataType>
void LinkedList<DataType>::removeAfter(Node<DataType>* node) {
    if (node != NULL) {
        Node<DataType>* pTemp = node->_pNext;
        if (pTemp != NULL) {
            if (pTemp == _pTail) {
                _pTail = node;
            }
            node->_pNext = pTemp->_pNext;
            delete pTemp;
            _iSize--;
        }
    } else {
        removeHead();
    }
}
template <class DataType>
void LinkedList<DataType>::remove(DataType data) {
    Node<DataType>* pWalker = _pHead;
    Node<DataType>* pTemp = NULL;
    while (pWalker != NULL && pWalker->_data != data) {
        pTemp = pWalker;
        pWalker = pWalker->_pNext;
    }
    if (pWalker == NULL) return;
    if (pTemp != NULL) {
        if (pWalker == _pTail) {
            _pTail = pTemp;
            _pTail->_pNext = NULL;
        }
        pTemp->_pNext = pWalker->_pNext;
        delete pWalker;
        _iSize--;
    } else {
        removeHead();
    }
}
template <class DataType>
Node<DataType>* LinkedList<DataType>::search(DataType data) {
    Node<DataType>* p = _pHead;
    while (p != NULL && p->_data != data) {
        p = p->_pNext;
    }
    return p;
}
template <class DataType>
void LinkedList<DataType>::clear() {
    while (_pHead != NULL) {
        removeHead();
    }
}
int main() {
    int n, q;
    cin >> n >> q;
    LinkedList<int> ds;
    for (int i = 0; i < n; i++) {
        int val;
        cin >> val;
        ds.addTail(val);
    }
    for (int i = 0; i < q; i++) {
        int k, x, y;
        cin >> k;
        if (k == 1) {
            cin >> x >> y;
            Node<int>* a = ds.search(x);
            if (a != NULL) {
                ds.addAfter(a, y);
            }
        } else if (k == 2) {
            cin >> x;
            ds.remove(x);
        }
    }
    ds.display();
    return 0;
}
