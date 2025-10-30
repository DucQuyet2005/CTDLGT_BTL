#include <iostream>
#include <fstream>
#include <iomanip>
// #include "QuanLyBangLuong.cpp"

struct Nhanvien
{
    char maNV[30], tenNV[30], diaChiNV[30], maKhoa[30], sdt[30];
    bool gioiTinh;
    // Date ngaySinh;
    // Chucvu chucvu;
    float Hsl;
    int ngayCong;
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

Nhanvien *nhapNV()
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
    std::cin.ignore();
    std::cout << "Nhap ma khoa cua nhan vien:";
    std::cin.getline(nv->maKhoa, 30);
    /*
    std::cout << "Nhap ngay thang nam sinh cua nhan vien:\n";
    nv->ngaySinh = nhapDate();
    std::cin.ignore();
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
    */
    std::cout << "Nhap so ngay cong cua nhan vien:";
    std::cin >> (nv->ngayCong);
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
              << std::setw(25) << "So dien thoai:" << nv.sdt << "\n";
    // << std::setw(25) << "Ngay sinh:";
    // hienDate(nv.ngaySinh);
    std::cout << std::setw(25) << "Ma khoa:" << nv.maKhoa << "\n"
              //<< std::setw(25) << "Ma chuc vu:" << nv.chucvu.maCV << "\n"
              << std::setw(25) << "So ngay cong:" << nv.ngayCong << "\n"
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

void hienDSNV(ListNV list)
{
    NodeNV *p = list.head;
    while (p != nullptr)
    {
        hienNV(p->data);
        p = p->next;
    }
}

void nhapListNV(ListNV &list, int n)
{
    std::string thongbao;
    for (int i = 0; i < n; i++)
    {
        Nhanvien *tam = nhapNV();
        if (tam != nullptr)
        {
            thongbao = themNV(list, makeNodeNV(*(tam))) ? "Them thanh cong \n" : "Them that bai \n";
            std::cout << thongbao << std::endl;
        }
        else
        {
            std::cout << "Ban da nhap sai o dau do\n";
        }
    }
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

void sapXepNVtangtheosoNC(ListNV &list)
{
    NodeNV *p = list.head;
    for (NodeNV *tam = p; tam != list.tail; tam = tam->next)
    {
        for (NodeNV *tam1 = tam->next; tam1 != nullptr; tam1 = tam1->next)
        {
            if (tam->data.ngayCong >= tam1->data.ngayCong)
            {
                Nhanvien nv = tam1->data;
                tam1->data = tam->data;
                tam->data = nv;
            }
        }
    }
}

void inTenDTcoNGTM(ListNV list, int x)
{
    NodeNV *p = list.head;
    std::cout << "Nhung nhan vien thoa man so ngay cong lon hon " << x << " la:";
    while (p != nullptr)
    {
        if (p->data.ngayCong > x)
        {
            std::cout << p->data.tenNV << std::endl;
        }
        p = p->next;
    }
}
void Menu()
{
    std::cout << " 1- Nhap danh sach nhan vien\n"
              << " 2-Hien danh sach nhan vien \n"
              << " 3-Sap xep danh sach nhan vien theo so ngay cong tang dan...Chon 2 de kiem tra lai danh sach \n"
              << " 4-In ra ten nhan vien thoa man dieu kien \n"
              << " 5-Ghi file nhan vien\n"
              << " 6-Doc file nhan vien \n";
}

int main()
{
    ListNV listnv;
    createListNV(listnv);
    docFileNV(listnv, "Nhanvien_thi.dat");
    //  int n;
    // std::cout << "Nhap so luong nhan vien ban can quan ly:";
    //  std::cin >> n;
    //  nhapListNV(listnv, n);
    hienDSNV(listnv);
    //  ghiFileNV(listnv, "Nhanvien_thi.dat");
    sapXepNVtangtheosoNC(listnv);
    std::cout << "Danh sach sau khi sap xep la:\n";
    hienDSNV(listnv);
    std::cout << "Nhap so ngay cong:";
    int sonc;
    std::cin >> sonc;
    inTenDTcoNGTM(listnv, sonc);
    // ghiFileNV(listnv, "Nhanvien_thi.dat");
    // docFileNV(listnv, "Nhanvien_thi.dat");

    /*
    nhapListNV() int choice;
    do
    {
        Menu();
        switch (choice)
        {
        case
            break;

        default:
            break;
        }
    } while (choice != 0);
*/
    return 0;
}
