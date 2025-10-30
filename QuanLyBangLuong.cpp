#include <iostream>
#include <cstring>
#include "Date.cpp"
#include <fstream>
#include <iomanip>

// Chuc vu (quan ly bang queue)

struct Chucvu
{
    char maCV[30], tenCV[30];
    float hsCV;
};

Chucvu nhapCV()
{
    std::cin.ignore();
    Chucvu cv;
    std::cout << "Nhap ma chuc vu:";
    std::cin.getline(cv.maCV, 30);
    std::cout << "Nhap ten chuc vu:";
    std::cin.getline(cv.tenCV, 30);
    std::cout << "Nhap he so chuc vu cua chuc vu do:";
    std::cin >> cv.hsCV;
    return cv;
}

void hienCV(Chucvu cv)
{
    std::cout << std::left
              << std::setw(30) << "Ma chuc vu:" << cv.maCV << "\n"
              << std::setw(30) << "Ten chuc vu:" << cv.tenCV << "\n"
              << std::setw(30) << "He so CV:" << cv.hsCV << "\n"
              << std::string(30, '-') << "\n";
}

struct NodeCV
{
    Chucvu data;
    NodeCV *next;
};

NodeCV *makeNodeCV(Chucvu cv)
{
    NodeCV *tmp = new NodeCV();
    tmp->data = cv;
    tmp->next = nullptr;
    return tmp;
}

struct Queue
{
    NodeCV *head;
    NodeCV *tail;
};

void createQueueCV(Queue &q)
{
    q.head = nullptr;
    q.tail = nullptr;
}

bool Enqueue(Queue &q, NodeCV *cv)
{
    if (cv != nullptr)
    {
        if (q.head == nullptr)
        {
            q.head = cv;
            q.tail = cv;
        }
        else
        {
            q.tail->next = cv;
            q.tail = cv;
        }
        return true;
    }
    return false;
}

bool Dequeue(Queue &q, Chucvu &cv)
{
    if (q.head != nullptr)
    {
        NodeCV *tmp = q.head;
        cv = tmp->data;
        q.head = tmp->next;
        delete tmp;
        if (q.head == nullptr)
        {
            q.tail = nullptr;
        }
        return true;
    }
    return false;
}

bool xoaCVcuoi(Queue &q, Chucvu &cv)
{
    if (q.tail != nullptr)
    {
        NodeCV *tmp = q.head;
        NodeCV *tam = q.tail;
        while (tmp->next != q.tail)
        {
            tmp = tmp->next;
        }
        q.tail = tmp;
        q.tail->next = nullptr;
        cv = tam->data;
        delete tam;
        if (q.tail == nullptr)
        {
            q.head = nullptr;
        }
        return true;
    }
    return false;
}

Chucvu *Front(Queue q)
{
    if (q.head != nullptr)
    {
        return &(q.head->data);
    }
    return nullptr;
}

void printQueue(Queue q)
{
    if (q.head != nullptr)
    {
        NodeCV *tmp = q.head;
        while (tmp != nullptr)
        {
            hienCV(tmp->data);
            tmp = tmp->next;
        }
    }
}

NodeCV *timCV(Queue q, char maCV[30])
{
    NodeCV *p = q.head;
    while (p != nullptr)
    {
        if (std::strcmp(p->data.maCV, maCV) == 0)
        {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void inCVvoiMa(NodeCV *cv)
{
    if (cv != nullptr)
    {
        std::cout << "Tim thay thong tin chuc vu voi ma " << cv->data.maCV << "\n";
        hienCV(cv->data);
    }
    else
    {
        std::cout << "Khong tim thay thong tin chuc vu...\n";
    }
}

bool xoaCVvoiMa(Queue &q, char maCV[30], Chucvu &cv)
{
    NodeCV *p = timCV(q, maCV);
    if (p != nullptr)
    {
        if (p == q.head)
        {
            return Dequeue(q, cv);
        }
        if (p == q.tail)
        {
            return xoaCVcuoi(q, cv);
        }
        NodeCV *tmp = q.head;
        while (tmp->next != p)
        {
            tmp = tmp->next;
        }
        tmp->next = p->next;
        cv = p->data;
        delete p;
        if (q.head == nullptr)
        {
            q.tail = nullptr;
        }
        return true;
    }
    return false;
}

bool chensauCV(Queue &q, char maCV[30])
{
    NodeCV *p = timCV(q, maCV);
    if (p != nullptr)
    {
        NodeCV *cv = makeNodeCV(nhapCV());
        cv->next = p->next;
        p->next = cv;
        return true;
    }
    return false;
}

void sapXepCVtheoHS(Queue &q)
{
    if (q.head != nullptr)
    {
        NodeCV *p = q.head;
        for (NodeCV *tmp = p; tmp != q.tail; tmp = tmp->next)
        {
            bool check = false;
            for (NodeCV *tmp1 = tmp->next; tmp1 != nullptr; tmp1 = tmp1->next)
            {
                if (tmp->data.hsCV > tmp1->data.hsCV)
                {
                    Chucvu cv = tmp->data;
                    tmp->data = tmp1->data;
                    tmp1->data = cv;
                    check = true;
                }
            }
            if (!check)
            {
                break;
            }
        }
    }
}

NodeCV *chucVuHesoMax(Queue &q)
{
    NodeCV *p = q.head;
    NodeCV *tam = p;
    float maxHs = p->data.hsCV;
    while (p != nullptr)
    {
        if (p->data.hsCV > maxHs)
        {
            maxHs = p->data.hsCV;
            tam = p;
        }
        p = p->next;
    }
    return tam;
}

void ghiFileCV(Queue &q, std::string filename)
{
    std::fstream ofs;
    ofs.open(filename, std::ios::out | std::ios::binary);
    if (!ofs.is_open())
    {
        std::cout << "Mo file that bai\n";
        return;
    }
    NodeCV *tmp = q.head;
    while (tmp != nullptr)
    {
        ofs.write((char *)&tmp->data, sizeof(Chucvu));
        tmp = tmp->next;
    }
    ofs.close();
    std::cout << "Ghi file thanh cong \n";
}

void docFileCV(Queue &q, std::string filename)
{
    std::fstream ifs;
    ifs.open(filename, std::ios::in | std::ios::binary);
    if (!ifs.is_open())
    {
        std::cout << "Mo file that bai\n";
        return;
    }
    Chucvu cv;
    while (ifs.read((char *)&cv, sizeof(Chucvu)))
    {
        Enqueue(q, makeNodeCV(cv));
    }
    ifs.close();
    std::cout << "Doc file thanh cong \n";
}

// Nhan vien dung double linked list

struct Nhanvien
{
    char maNV[30], tenNV[30], diaChiNV[30], maKhoa[30], sdt[30];
    bool gioiTinh;
    Date ngaySinh;
    Chucvu chucvu;
    float Hsl;
};

struct NodeNV
{
    Nhanvien data;
    NodeNV *next;
    NodeNV *prev;
};

struct ListNV
{
    NodeNV *head;
    NodeNV *tail;
};

void createListNV(ListNV &list)
{
    list.head = nullptr;
    list.tail = nullptr;
}

Nhanvien *nhapNV(Queue q)
{
    std::cin.ignore();
    Nhanvien *nv = new Nhanvien();
    std::cout << "Nhap ma nhan vien:";
    std::cin.getline(nv->maNV, 30);
    std::cout << "Nhap ten nhan vien:";
    std::cin.getline(nv->tenNV, 30);
    std::cout << "Nhap dia chi nhan vien:";
    std::cin.getline(nv->diaChiNV, 30);
    std::cout << "Nhap so dien thoai cua nhan vien:";
    std::cin.getline(nv->sdt, 30);
    std::cout << "Nhap gioi tinh cua nhan vien(Chon 1-Nam | 2-Nu)";
    short int choice;
    std::cin >> choice;
    if (choice == 1)
    {
        nv->gioiTinh = true; // Nam
    }
    else
    {
        nv->gioiTinh = false;
    }
    std::cout << "Nhap ngay thang nam sinh cua nhan vien:\n";
    nv->ngaySinh = nhapDate();
    std::cin.ignore();
    std::cout << "Nhap ma khoa cua nhan vien:";
    std::cin.getline(nv->maKhoa, 30);
    char maCV[30];
    std::cout << "Nhap ma chuc vu de nhap thong tin chuc vu cho nhan vien:";
    std::cin.getline(maCV, 30);
    NodeCV *cv = timCV(q, maCV);
    if (cv != nullptr)
    {
        nv->chucvu = cv->data;
    }
    else
    {
        return nullptr;
    }
    std::cout << "Nhap he so luong cua nhan vien:";
    std::cin >> nv->Hsl;
    return nv;
}

void hienNV(Nhanvien nv)
{
    std::cout << std::left
              << std::setw(25) << "Ma nhan vien:" << nv.maNV << "\n"
              << std::setw(25) << "Ten nhan vien:" << nv.tenNV << "\n"
              << std::setw(25) << "Dia chi:" << nv.diaChiNV << "\n"
              << std::setw(25) << "Gioi tinh:" << (nv.gioiTinh ? "Nam" : "Nu") << "\n"
              << std::setw(25) << "So dien thoai:" << nv.sdt << "\n"
              << std::setw(25) << "Ngay sinh:";
    hienDate(nv.ngaySinh);
    std::cout << std::setw(25) << "Ma khoa:" << nv.maKhoa << "\n"
              << std::setw(25) << "Ma chuc vu:" << nv.chucvu.maCV << "\n"
              << std::setw(25) << "He so luong:" << nv.Hsl << "\n"
              << std::string(50, '-') << "\n";
}

NodeNV *makeNodeNV(Nhanvien nv)
{
    NodeNV *p = new NodeNV();
    p->data = nv;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

bool themNV(ListNV &list, NodeNV *nv)
{
    if (nv != nullptr)
    {
        if (list.head == nullptr)
        {
            list.head = nv;
            list.tail = nv;
        }
        else
        {
            nv->next = list.head;
            list.head->prev = nv;
            list.head = nv;
        }
        return true;
    }
    return false;
}

bool themNVcuoiDS(ListNV &list, NodeNV *nv)
{
    if (nv != nullptr)
    {
        if (list.tail != nullptr)
        {
            list.tail->next = nv;
            nv->prev = list.tail;
            list.tail = nv;
        }
        else
        {
            list.tail = nv;
            list.head = nv;
        }
        return true;
    }
    return false;
}

bool xoaNVdauDS(ListNV &list, Nhanvien &nv)
{
    if (list.head != NULL)
    {
        NodeNV *p = list.head;
        nv = p->data;
        list.head = p->next;
        list.head->prev = nullptr;
        delete p;
        if (list.head == nullptr)
        {
            list.tail = nullptr;
        }
        return true;
    }
    return false;
}

bool xoaNVcuoiDS(ListNV &list, Nhanvien &nv)
{
    if (list.tail != nullptr)
    {
        NodeNV *p = list.tail;
        nv = p->data;
        list.tail = p->prev;
        list.tail->next = nullptr;
        delete p;
        if (list.tail == nullptr)
        {
            list.head = nullptr;
        }
        return true;
    }
    return false;
}

void hienDSNV(ListNV list)
{
    NodeNV *p = list.head;
    while (p != nullptr)
    {
        hienNV(p->data);
        p = p->next;
    }
}

NodeNV *timNV(ListNV list, char manv[30])
{
    NodeNV *p = list.head;
    while (p != nullptr)
    {
        if (std::strcmp(p->data.maNV, manv) == 0)
        {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void inNVvoiMa(NodeNV *nv)
{
    if (nv != nullptr)
    {
        std::cout << "Tim kiem thanh cong \n";
        hienNV(nv->data);
    }
    else
    {
        std::cout << "Khong tim thay nhan vien voi ma duoc chi dinh \n";
    }
}

bool xoaNVvoiMa(ListNV &list, char maNV[30], Nhanvien &nv)
{
    NodeNV *p = timNV(list, maNV);
    if (p != nullptr)
    {
        if (p == list.head)
        {
            return xoaNVdauDS(list, nv);
        }
        if (p == list.tail)
        {
            return xoaNVcuoiDS(list, nv);
        }
        NodeNV *tam = p;
        tam->prev->next = p->next;
        p->next->prev = tam->next;
        delete p;
        if (list.head == nullptr)
        {
            list.tail = nullptr;
            return true;
        }
    }
    return false;
}

bool chensauNV(ListNV &list, Queue q, char maNV[30])
{
    NodeNV *p = timNV(list, maNV);
    NodeNV *nv = makeNodeNV(*nhapNV(q));
    if (p != nullptr)
    {
        nv->next = p->next;
        nv->prev = p;
        p->next->prev = nv;
        p->next = nv;
        return true;
    }
    return false;
}

void sapXepNVwithbbsort(ListNV &list)
{
    NodeNV *p = list.head;
    for (NodeNV *tam = p; tam != list.tail; tam = tam->next)
    {
        bool check = false;
        for (NodeNV *tam1 = tam->next; tam1 != nullptr; tam1 = tam1->next)
        {
            if (strcmp(tam->data.maNV, tam1->data.maNV) >= 0)
            {
                Nhanvien nv = tam1->data;
                tam1->data = tam->data;
                tam->data = nv;
                check = true;
            }
        }
        if (!check)
        {
            break;
        }
    }
}

int soNVNu(ListNV list)
{
    NodeNV *p = list.head;
    int count = 0;
    while (p != nullptr)
    {
        if (p->data.gioiTinh == false)
        {
            count++;
        }
        p = p->next;
    }
    return count;
}

bool suaTenNV(ListNV &list, char maNV[30])
{
    NodeNV *nv = timNV(list, maNV);
    if (nv != nullptr)
    {
        char tenNV[30];
        std::cout << "Vui long nhap lai ten nhan vien ban can sua:";
        std::cin.getline(tenNV, 30);
        std::strcpy(nv->data.tenNV, tenNV);
        return true;
    }
    return false;
}

void ghiFileNV(ListNV &list, std::string filename)
{
    std::fstream ofs;
    ofs.open(filename, std::ios::out | std::ios::binary);
    if (!ofs.is_open())
    {
        std::cout << "Mo file that bai";
        return;
    }
    NodeNV *p = list.head;
    while (p != nullptr)
    {
        ofs.write((char *)&p->data, sizeof(Nhanvien));
        p = p->next;
    }
    ofs.close();
    std::cout << "Ghi file thanh cong \n";
}

void docFileNV(ListNV &list, std::string filename)
{
    std::fstream ifs;
    ifs.open(filename, std::ios::in | std::ios::binary);
    if (!ifs.is_open())
    {
        std::cout << "Mo file that bai";
        return;
    }
    Nhanvien nv;
    while (ifs.read((char *)&nv, sizeof(Nhanvien)))
    {
        themNV(list, makeNodeNV(nv));
    }
    ifs.close();
    std::cout << "Doc file thanh cong\n";
}

// Khoa (danh sach lien ket don)

struct Khoa
{
    char maKhoa[30], tenKhoa[30], tenTruonhKhoa[30];
    ListNV listnvthuockhoa;
    int soLuongnv;
};

struct NodeKhoa
{
    Khoa data;
    NodeKhoa *next;
};

struct ListKhoa
{
    NodeKhoa *head;
    NodeKhoa *tail;
};

void createListKhoa(ListKhoa &list)
{
    list.head = nullptr;
    list.tail = nullptr;
}

Khoa *nhapKhoa(ListNV listnv_)
{
    Khoa *khoa = new Khoa();
    std::cout << "Nhap ma khoa:";
    char maK[30];
    std::cin.getline(maK, 30);
    std::strcpy(khoa->maKhoa, maK);
    std::cout << "Nhap ten khoa:";
    std::cin.getline(khoa->tenKhoa, 30);
    char manv[30];
    int count = 0;
    std::cout << "Nhap ma nhan vien lam truong khoa:";
    std::cin.getline(manv, 30);
    createListNV(khoa->listnvthuockhoa);
    NodeNV *truongkhoa = timNV(listnv_, manv);
    if (truongkhoa != nullptr)
    {
        Nhanvien tam = truongkhoa->data;
        std::strcpy(khoa->tenTruonhKhoa, truongkhoa->data.tenNV);
        themNV(khoa->listnvthuockhoa, makeNodeNV(tam));
        count = 1;
        NodeNV *p = listnv_.head;
        while (p != nullptr)
        {
            if ((std::strcmp(p->data.maKhoa, maK) == 0) && (std::strcmp(manv, p->data.maNV) != 0))
            {
                Nhanvien tam1 = p->data;
                std::cout << tam.tenNV << " " << "\n";
                themNV(khoa->listnvthuockhoa, makeNodeNV(tam1));
                ++count;
            }
            p = p->next;
        }
        khoa->soLuongnv = count;
    }
    else
    {
        std::cout << "Khong co nhan vien nao voi ma " << manv << " lam truong khoa\n";
        return nullptr;
    }
    return khoa;
}

void hienKhoa(Khoa khoa)
{
    std::cout << std::left
              << std::setw(30) << "Ma khoa:" << khoa.maKhoa << "\n"
              << std::setw(30) << "Ten khoa:" << khoa.tenKhoa << "\n"
              << std::setw(30) << "Ten truong khoa:" << khoa.tenTruonhKhoa << "\n"
              << std::setw(30) << "So luong nhan vien:" << khoa.soLuongnv << "\n"
              << std::setw(30) << "Danh sach nhan vien thuoc khoa:" << "\n";

    // Hiển thị danh sách nhân viên thuộc khoa
    NodeNV *p = khoa.listnvthuockhoa.head;
    if (p != nullptr)
    {
        while (p != nullptr)
        {
            std::cout << "Ten nhan vien thuoc khoa: " << p->data.maNV << "\n";
            p = p->next;
        }
    }
    else
    {
        std::cout << std::setw(30) << "" << "Danh sach nhan vien rong.\n";
    }

    std::cout << std::string(50, '-') << "\n";
}

void hienDSKhoa(ListKhoa list)
{
    NodeKhoa *p = list.head;
    while (p != nullptr)
    {
        hienKhoa(p->data);
        p = p->next;
    }
}

NodeKhoa *makeNodeKhoa(Khoa khoa)
{
    NodeKhoa *p = new NodeKhoa();
    p->data = khoa;
    p->next = nullptr;
    return p;
}

bool themKhoa(ListKhoa &list, NodeKhoa *khoa)
{
    if (khoa != nullptr)
    {
        if (list.head == nullptr)
        {
            list.head = khoa;
            list.tail = khoa;
        }
        else
        {
            khoa->next = list.head;
            list.head = khoa;
        }
        return true;
    }
    return false;
}

bool themKhoacuoiDS(ListKhoa &list, NodeKhoa *khoa)
{
    if (khoa != nullptr)
    {
        if (list.tail == nullptr)
        {
            list.tail = khoa;
            list.head = khoa;
        }
        else
        {
            list.tail->next = khoa;
            list.tail = khoa;
        }
        return true;
    }
    return false;
}

bool xoaKhoadauDS(ListKhoa &list, Khoa &khoa)
{
    if (list.head != NULL)
    {
        NodeKhoa *p = list.head;
        khoa = p->data;
        list.head = p->next;
        delete p;
        if (list.head == nullptr)
        {
            list.tail = nullptr;
        }
        return true;
    }
    return false;
}

bool xoaKhoacuoiDS(ListKhoa &list, Khoa &khoa)
{
    if (list.tail != nullptr)
    {
        NodeKhoa *tam = list.tail;
        khoa = tam->data;
        NodeKhoa *p = list.head;
        while (p->next != list.tail)
        {
            p = p->next;
        }
        list.tail = p;
        list.tail->next = nullptr;
        delete tam;
        if (list.tail == nullptr)
        {
            list.head = nullptr;
        }
        return true;
    }
    return false;
}

NodeKhoa *timKhoa(ListKhoa list, char maK[30])
{
    NodeKhoa *p = list.head;
    while (p != nullptr)
    {
        if (strcmp(p->data.maKhoa, maK) == 0)
        {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void inKhoavoiMa(NodeKhoa *khoa)
{
    if (khoa != nullptr)
    {
        std::cout << "Tim kiem thanh cong \n";
        hienKhoa(khoa->data);
    }
    else
    {
        std::cout << "Khong tim thay khoa voi ma duoc chi dinh \n";
    }
}

bool xoaKhoavoiMa(ListKhoa &list, char maK[30], Khoa &khoa)
{
    NodeKhoa *p = timKhoa(list, maK);
    if (p != nullptr)
    {
        if (p == list.head)
        {
            return xoaKhoadauDS(list, khoa);
        }
        if (p == list.tail)
        {
            return xoaKhoacuoiDS(list, khoa);
        }
        NodeKhoa *q = list.head;
        while (q->next != p)
        {
            q = q->next;
        }
        q->next = p->next;
        delete p;
        if (list.head == nullptr)
        {
            list.tail = nullptr;
        }
        return true;
    }
    return false;
}

bool chensauKhoa(ListKhoa &list, ListNV listnv, char maKhoa[30])
{
    NodeKhoa *p = timKhoa(list, maKhoa);
    if (p != nullptr)
    {
        Khoa *tam = nhapKhoa(listnv);
        if (tam != nullptr)
        {
            NodeKhoa *khoa = makeNodeKhoa(*tam);
            khoa->next = p->next;
            p->next = khoa;
            return true;
        }
    }
    return false;
}

NodeKhoa *khoaMaxNV(ListKhoa list)
{
    NodeKhoa *p = list.head;
    NodeKhoa *khoa = p;
    if (p != nullptr)
    {
        int max = p->data.soLuongnv;
        while (p != nullptr)
        {
            if (p->data.soLuongnv > max)
            {
                max = p->data.soLuongnv;
                khoa = p;
            }
        }
    }
    return khoa;
}

void sapXepKhoatheoSLNV(ListKhoa &list)
{
    NodeKhoa *p = list.head;
    for (NodeKhoa *tam = p; tam != list.tail; tam = tam->next)
    {
        for (NodeKhoa *tam1 = tam->next; tam1 != nullptr; tam1 = tam1->next)
        {
            if (tam->data.soLuongnv > tam1->data.soLuongnv)
            {
                Khoa khoa = tam1->data;
                tam1->data = tam->data;
                tam->data = khoa;
            }
        }
    }
}

void ghiFileKhoa(ListKhoa &list, std::string filename)
{
    std::fstream ofs(filename, std::ios::out | std::ios::binary);
    if (!ofs.is_open())
    {
        std::cout << "Mo file that bai \n";
        return;
    }

    NodeKhoa *current = list.head;
    while (current != nullptr)
    {
        Khoa khoa = current->data;

        ofs.write((char *)&khoa.maKhoa, sizeof(khoa.maKhoa));
        ofs.write((char *)&khoa.tenKhoa, sizeof(khoa.tenKhoa));
        ofs.write((char *)&khoa.tenTruonhKhoa, sizeof(khoa.tenTruonhKhoa));
        ofs.write((char *)&khoa.soLuongnv, sizeof(khoa.soLuongnv));

        // Ghi danh sách nhân viên
        NodeNV *currentNV = khoa.listnvthuockhoa.head;
        while (currentNV != nullptr)
        {
            if (!ofs.write((char *)&currentNV->data, sizeof(Nhanvien)))
            {
                std::cout << "Loi khi ghi thong tin nhan vien \n";
                break;
            }
            currentNV = currentNV->next;
        }
        current = current->next;
    }
    ofs.close();
    std::cout << "Ghi file thanh cong \n";
}

void docFileKhoa(ListKhoa &list, std::string filename)
{
    std::fstream ifs(filename, std::ios::in | std::ios::binary);
    if (!ifs.is_open())
    {
        std::cout << "Mo file that bai\n";
        return;
    }

    while (true)
    {
        Khoa khoa;

        // Đọc thông tin cơ bản của Khoa
        if (!ifs.read((char *)&khoa.maKhoa, sizeof(khoa.maKhoa)) ||
            !ifs.read((char *)&khoa.tenKhoa, sizeof(khoa.tenKhoa)) ||
            !ifs.read((char *)&khoa.tenTruonhKhoa, sizeof(khoa.tenTruonhKhoa)) ||
            !ifs.read((char *)&khoa.soLuongnv, sizeof(khoa.soLuongnv)))
        {
            if (ifs.eof())
                break; // Kết thúc đọc file
            std::cout << "Doc file that bai\n";
            break;
        }

        // Khởi tạo danh sách nhân viên thuộc khoa
        createListNV(khoa.listnvthuockhoa);

        for (int i = 0; i < khoa.soLuongnv; i++)
        {
            Nhanvien nv;
            if (!ifs.read((char *)&nv, sizeof(Nhanvien)))
            {
                std::cout << "Lỗi khi đọc thông tin nhân viên\n";
                break;
            }
            themNV(khoa.listnvthuockhoa, makeNodeNV(nv));
        }

        // Thêm khoa vào danh sách
        themKhoa(list, makeNodeKhoa(khoa));
    }

    ifs.close();
    std::cout << "Đọc file thành công\n";
}

// Bang luong (TRee)

struct Bangluong
{
    int maBL;
    Nhanvien nv;
    Date thangLuong;
    float tongLuong;
};

Bangluong *nhapBL(ListNV listnv)
{
    Bangluong *bl = new Bangluong();
    std::cout << "Nhap ma bang luong:";
    std::cin >> bl->maBL;
    std::cin.ignore();
    std::cout << "Nhap ma nhan vien de quan ly bang luong cua nhan vien do:";
    char manv[30];
    std::cin.getline(manv, 30);
    NodeNV *nv = timNV(listnv, manv);
    if (nv != nullptr)
    {
        std::cout << "Tim thay nhan vien torng danh sach nhan vien duoc quan ly\n";
        bl->nv = nv->data;
        std::cout << "Nhap ngay thang nam cua bang luong:\n";
        bl->thangLuong = nhapDate();
        bl->tongLuong = nv->data.Hsl * nv->data.chucvu.hsCV;
        return bl;
    }
    return nullptr;
}

void hienBL(Bangluong bl)
{
    std::cout << std::left
              << std::setw(30) << "Ma bang luong:" << bl.maBL << "\n"
              << std::setw(30) << "Ma nhan vien:" << bl.nv.maNV << "\n"
              << std::setw(30) << "Ngay thang nam luong:";

    hienDate(bl.thangLuong);

    std::cout << std::setw(30) << "Tong luong:"
              << std::fixed << std::setprecision(2) << bl.tongLuong << "\n"
              << std::string(50, '-') << "\n";
}

struct NodeBL
{
    Bangluong data;
    NodeBL *right;
    NodeBL *left;
};

typedef struct NodeBL *Tree;

void createTree(Tree &root)
{
    root = nullptr;
}

NodeBL *makeNodeBL(Bangluong bl)
{
    NodeBL *tmp = new NodeBL();
    tmp->data = bl;
    tmp->left = nullptr;
    tmp->right = nullptr;
    return tmp;
}

bool themBL(Tree &root, NodeBL *bl)
{
    if (bl != nullptr)
    {
        if (root == nullptr)
        {
            root = bl;
        }
        else
        {
            if (root->data.maBL > bl->data.maBL)
            {
                return themBL(root->left, bl);
            }
            else if (root->data.maBL < bl->data.maBL)
            {
                return themBL(root->right, bl);
            }
        }
        return true;
    }
    return false;
}

void HienTreeBL_NLR(Tree root)
{
    if (root != nullptr)
    {
        hienBL(root->data);
        HienTreeBL_NLR(root->left);
        HienTreeBL_NLR(root->right);
    }
}

void HienTreeBL_LNR(Tree root)
{
    if (root != nullptr)
    {
        HienTreeBL_NLR(root->left);
        hienBL(root->data);
        HienTreeBL_NLR(root->right);
    }
}

void HienTreeBL_LRN(Tree root)
{
    if (root != nullptr)
    {
        HienTreeBL_NLR(root->left);
        HienTreeBL_NLR(root->right);
        hienBL(root->data);
    }
    else
    {
        std::cout << "Danh sach rong\n";
    }
}

NodeBL *timBL(Tree root, int mabl)
{
    if (root != nullptr)
    {
        if (root->data.maBL < mabl)
        {
            return timBL(root->right, mabl);
        }
        else if (root->data.maBL > mabl)
        {
            return timBL(root->left, mabl);
        }
        else
        {
            return root;
        }
    }
    return nullptr;
}

void FindAndReplace(Tree &t, Tree &y)
{
    if (y->left != nullptr)
    {
        FindAndReplace(t, y->left);
    }
    else
    {
        t->data = y->data;
        t = y;
        y = y->right;
    }
}

bool xoaNodevoiMa(Tree &t, NodeBL *x, Bangluong &bl)
{
    if (x != nullptr)
    {
        if (t != nullptr)
        {
            if (t->data.maBL < x->data.maBL)
            {
                return xoaNodevoiMa(t->right, x, bl);
            }
            else if (t->data.maBL > x->data.maBL)
            {
                return xoaNodevoiMa(t->left, x, bl);
            }
            else
            {
                NodeBL *tam = t;
                if (t->left == nullptr)
                {
                    t = t->right;
                }
                else if (t->right == nullptr)
                {
                    t = t->left;
                }
                else
                {
                    FindAndReplace(tam, tam->right);
                }
                bl = tam->data;
                delete tam;
                return true;
            }
        }
    }
    return false;
}

bool suaTTNVQuaMaBL(Tree &t, int mabl, ListNV listnv)
{
    if (t != nullptr)
    {
        NodeBL *tam = timBL(t, mabl);
        if (tam != nullptr)
        {
            std::cout << "Nhap lai ma nhan vien de thay doi lai thong tin nhan vien trong bang luong:";
            std::cin.ignore();
            char manv[30];
            std::cin.getline(manv, 30);
            NodeNV *nv = timNV(listnv, manv);
            if (nv != nullptr)
            {
                tam->data.nv = nv->data;
                return true;
            }
        }
    }
    return false;
}

int demBangLuongLonHon(Tree root, float luongCanKiemTra)
{
    if (root == nullptr)
    {
        return 0; // Cây rỗng, không có bảng lương nào
    }

    int count = 0;

    // Nếu tổng lương của bảng lương hiện tại lớn hơn luongCanKiemTra, tăng biến đếm
    if (root->data.tongLuong > luongCanKiemTra)
    {
        count = 1;
    }

    // Duyệt cây con trái
    count += demBangLuongLonHon(root->left, luongCanKiemTra);

    // Duyệt cây con phải
    count += demBangLuongLonHon(root->right, luongCanKiemTra);

    return count;
}

void ghiFileNLR(Tree &t, std::fstream &ofs)
{
    if (t != nullptr)
    {
        ofs.write((char *)&t->data, sizeof(Bangluong));
        ghiFileNLR(t->left, ofs);
        ghiFileNLR(t->right, ofs);
    }
}

void ghiFileBL(Tree &t, std::string filename)
{
    std::fstream ofs;
    ofs.open(filename, std::ios::out | std::ios::binary);
    if (!ofs.is_open())
    {
        std::cout << "Mo file that bai \n";
        return;
    }
    if (t != nullptr)
    {
        ghiFileNLR(t, ofs);
    }
    ofs.close();
    std::cout << "Ghi file thanh cong \n";
}

void docFileBL(Tree &t, std::string filename)
{
    std::fstream ifs;
    ifs.open(filename, std::ios::in | std::ios::binary);
    if (!ifs.is_open())
    {
        std::cout << "Mo file that bai \n";
        return;
    }
    Bangluong bl;
    while (ifs.read((char *)&bl, sizeof(Bangluong)))
    {
        themBL(t, makeNodeBL(bl));
    }
    ifs.close();
    std::cout << "Doc file thanh cong \n";
}

void MenuCV()
{
    std::cout << " 0-Thoat ra khoi chuc nang cho chuc vu \n"
              << " 1-Them chuc vu vao hang doi \n"
              << " 2-Hien hang doi chuc vu \n"
              << " 3-Lay ra chuc vu dau hang doi va thuc hien xoa node \n"
              << " 4-Lay ra chuc vu dau hang doi nhung khong thuc hien xoa node\n"
              << " 5-Xoa chuc vu ra khoi cuoi hang doi \n"
              << " 6-Xoa chuc vu voi ma duoc chi dinh \n"
              << " 7-In chuc vu voi ma duoc chi dinh \n"
              << " 8-Chen mot chuc vu sau mot chuc vu khac voi ma duoc chi dinh trong hang doi \n"
              << " 9-Thong tin chuc vu voi he so cao nhat \n"
              << " 10-Sap xep chuc vu theo he so \n"
              << " 11-Ghi gile cho hang doi chuc vu \n"
              << " 12-Doc file cho hang doi chuc vu \n"
              << " 13-Khoi phuc lai du lieu chuc vu vua xoa \n"
              << " Nhap su lua chon theo huong dan:";
}

void MenuNV()
{
    std::cout << " 0-Thoat ra khoi chuc nang cho nhan vien \n"
              << " 1-Them nhan vien vao danh sach \n"
              << " 2-Hien danh sach nhan vien \n"
              << " 3-Them nhan vien vao cuoi danh sach \n"
              << " 4-Xoa nhan vien ra khoi dau danh sach \n"
              << " 5-Xoa nhan vien ra khoi cuoi danh sach \n"
              << " 6-Xoa nhan vien voi ma duoc chi dinh \n"
              << " 7-In nhan vien voi ma duoc chi dinh \n"
              << " 8-Chen mot nhan vien sau mot nhan vien khac voi ma duoc chi dinh trong danh sach \n"
              << " 9-So nhan vien nu trong danh sach \n"
              << " 10-Sap xep nhan vien theo ma nhan vien \n"
              << " 11-Sua ten nhan vien voi ma nhan vien chi dinh \n"
              << " 12-Ghi gile cho danh sach nhan vien \n"
              << " 13-Doc file cho danh sach nhan vien \n"
              << " 14-Khoi phuc lai nhan vien vua xoa \n"
              << " Nhap su lua chon theo huong dan:";
}

void MenuKhoa()
{
    std::cout << " 0-Thoat ra khoi chuc nang cho khoa \n"
              << " 1-Them khoa vao danh sach \n"
              << " 2-Hien danh sach khoa \n"
              << " 3-Them khoa vao cuoi danh sach \n"
              << " 4-Xoa khoa ra khoi dau danh sach \n"
              << " 5-Xoa khoa ra khoi cuoi danh sach \n"
              << " 6-Xoa khoa voi ma duoc chi dinh \n"
              << " 7-In khoa voi ma duoc chi dinh \n"
              << " 8-Chen mot khoa sau mot khoa khac voi ma duoc chi dinh trong danh sach \n"
              << " 9-Thong tin khoa co nhieu nhan vien nhat \n"
              << " 10-Sap xep khoa theo so luong nhan vien \n"
              << " 11-Ghi gile cho danh sach khoa \n"
              << " 12-Doc file cho danh sach khoa \n"
              << " 13-Khoi phuc lai khoa vua xoa \n"
              << " Nhap su lua chon theo huong dan:";
}

void MenuBangLuong()
{
    std::cout << " 0-Thoat ra khoi chuc nang cho bang luong \n"
              << " 1-Them bang luong vao tree \n"
              << " 2-Hien cay bang luong theo thu tu NLR \n"
              << " 3-Hien cay bang luong theo thu tu LNR \n"
              << " 4-Hien cay bang luong theo thu tu LRN \n"
              << " 5-In ra thong tin bang luong trong cay voi ma da biet \n"
              << " 6-Xoa bang luong voi ma da biet \n"
              << " 7-Sua thong tin nhan vien thuoc bang luong thong qua ma\n"
              << " 8-So bang luong co luong lon hon muc luong nhat dinh \n"
              << " 9-Ghi file cho cay bang luong\n"
              << " 10-Doc file cho cay bang luong \n"
              << " 11-Khoi phuc lai node vua xoa\n"
              << " Nhap su lua chon theo huong dan:";
}
