#include <iostream>
#include "QuanLyBangLuong.cpp"
using namespace std;

void Menu()
{
	std::cout << " 0-Dung va thoat khoi chuong trinh \n"
			  << " 1-Quan ly hang doi chuc vu \n"
			  << " 2-Quan ly danh sach nhan vien \n"
			  << " 3-Quan ly danh sach khoa \n"
			  << " 4-Quan ly cay bang luong \n"
			  << " Nhap su lua chon theo huong dan:";
}
int main()
{
	Queue QChucvu;
	createQueueCV(QChucvu);
	ListNV listnv;
	createListNV(listnv);
	ListKhoa listkhoa;
	createListKhoa(listkhoa);
	Tree root;
	createTree(root);
	std::string thongbao;
	int choice;
	Chucvu cv;
	Nhanvien nv;
	Khoa khoa;
	Bangluong bl;
	char matim[30];
	do
	{
		Menu();
		std::cin >> choice;
		if (choice == 1)
		{
			while (true)
			{
				MenuCV();
				int choiceCV;
				std::cin >> choiceCV;
				if (choiceCV == 0)
				{
					break;
				}
				switch (choiceCV)
				{
				case 1:
				{
					int soCV;
					std::cout << "Nhap so chuc vu ban can quan ly:";
					std::cin >> soCV;
					Chucvu cvcanthem;
					for (int i = 0; i < soCV; i++)
					{
						cvcanthem = nhapCV();
						thongbao = Enqueue(QChucvu, makeNodeCV(cvcanthem)) ? "Them thanh cong\n" : "Them that bai\n";
						std::cout << thongbao << std::endl;
					}
					break;
				}
				case 2:
				{
					printQueue(QChucvu);
					break;
				}
				case 3:
				{
					hienCV(QChucvu.head->data);
					thongbao = Dequeue(QChucvu, cv) ? "Xoa thanh cong \n" : "Xoa that bai \n";
					std::cout << thongbao << std::endl;
					break;
				}
				case 4:
				{
					Chucvu *tam = Front(QChucvu);
					if (tam == nullptr)
					{
						std::cout << "Hang doi hien tai dang rong \n";
					}
					else
					{
						std::cout << "Lay thanh cong \n";
						hienCV(*tam);
					}
					break;
				}
				case 5:
				{
					thongbao = xoaCVcuoi(QChucvu, cv) ? "Xoa thanh cong\n" : "Xoa that bai\n";
					std::cout << thongbao << std::endl;
					break;
				}
				case 6:
				{
					std::cout << "Nhap ma chuc vu ban can tim kiem va xoa khoi danh sach:";
					std::cin.ignore();
					std::cin.getline(matim, 30);
					thongbao = xoaCVvoiMa(QChucvu, matim, cv) ? "Xoa thanh cong \n" : "Xoa that bai \n";
					std::cout << thongbao << std::endl;
					break;
				}
				case 7:
				{
					std::cout << "Nhap ma chuc vu ban can tim kiem va in ra man hinh:";
					std::cin.ignore();
					std::cin.getline(matim, 30);
					inCVvoiMa(timCV(QChucvu, matim));
					break;
				}
				case 8:
				{
					std::cout << "Nhap ma chuc vu ban can tim kiem va chen sau:";
					std::cin.ignore();
					std::cin.getline(matim, 30);
					thongbao = chensauCV(QChucvu, matim) ? "Them thanh thong\n" : "Them that bai\n";
					break;
				}
				case 9:
				{
					NodeCV *tam = chucVuHesoMax(QChucvu);
					if (tam == nullptr)
					{
						std::cout << "Hang doi hien tai dang rong \n";
					}
					else
					{
						hienCV(tam->data);
					}
				}
				case 10:
				{
					sapXepCVtheoHS(QChucvu);
					std::cout << "Ban nen chon 2 de kiem tra hang doi da duoc sap xep chua\n";
					break;
				}
				case 11:
				{
					ghiFileCV(QChucvu, "Chucvu.dat");
					break;
				}
				case 12:
				{
					docFileCV(QChucvu, "Chucvu.dat");
					break;
				}
				case 13:
				{
					Enqueue(QChucvu, makeNodeCV(cv));
					std::cout << "Khoi phuc chuc vu thanh cong\n";
					break;
				}
				default:
				{
					std::cout << "Nhap lai theo huong dan.\n";
					break;
				}
				}
			}
		}
		else if (choice == 2)
		{
			while (true)
			{
				MenuNV();
				int choiceNV;
				std::cin >> choiceNV;
				if (choiceNV == 0)
				{
					break;
				}
				switch (choiceNV)
				{
				case 1:
				{
					int soNV;
					std::cout << "Nhap so nhan vien ban can quan ly:";
					std::cin >> soNV;
					for (int i = 0; i < soNV; i++)
					{
						Nhanvien *tam = nhapNV(QChucvu);
						if (tam != nullptr)
						{
							thongbao = themNV(listnv, makeNodeNV(*(tam))) ? "Them thanh cong \n" : "Them that bai \n";
							std::cout << thongbao << std::endl;
						}
						else
						{
							std::cout << "Ban da sai o buoc nhap chuc vu \n";
							continue;
						}
						// thongbao = themNV(listnv, makeNodeNV(*(nhapNV(QChucvu)))) ? "Them thanh cong \n" : "Them that bai \n";
						// std::cout << thongbao << std::endl;
					}
					break;
				}
				case 2:
				{
					hienDSNV(listnv);
					break;
				}
				case 3:
				{
					thongbao = themNVcuoiDS(listnv, makeNodeNV(*(nhapNV(QChucvu)))) ? "Them thanh cong \n" : "Them that bai \n";
					std::cout << thongbao << std::endl;
					break;
				}
				case 4:
				{
					thongbao = xoaNVdauDS(listnv, nv) ? "Xoa thanh cong \n" : "Xoa that bai \n";
					std::cout << thongbao << std::endl;
					break;
				}
				case 5:
				{
					thongbao = xoaNVcuoiDS(listnv, nv) ? "Xoa thanh cong \n" : "Xoa that bai \n";
					std::cout << thongbao << std::endl;
					break;
				}
				case 6:
				{
					std::cout << "Nhap ma nhan vien ban can tim kiem va xoa khoi danh sach:";
					std::cin.ignore();
					std::cin.getline(matim, 30);
					thongbao = xoaNVvoiMa(listnv, matim, nv);
					std::cout << thongbao << std::endl;
					break;
				}
				case 7:
				{
					std::cout << "Nhap ma nhan vien vien ban can tim kiem va in ra man hinh:";
					std::cin.ignore();
					std::cin.getline(matim, 30);
					inNVvoiMa(timNV(listnv, matim));
					break;
				}

				case 8:
				{
					std::cout << "Nhap ma nhan vien ban can tim kiem va chen sau nhan vien do:";
					std::cin.ignore();
					std::cin.getline(matim, 30);
					thongbao = chensauNV(listnv, QChucvu, matim);
					std::cout << thongbao << std::endl;
					break;
				}
				case 9:
				{
					int sonu = soNVNu(listnv);
					if (sonu > 0)
					{
						std::cout << "So nhan vien nu trong danh sach la:" << sonu << std::endl;
					}
					else
					{
						std::cout << "Khong co nhan vien nu nao trong danh sach \n";
					}
					break;
				}
				case 10:
				{
					sapXepNVwithbbsort(listnv);
					std::cout << "Ban nen  chon 2 de kiem tra xem danh sach da duoc sap xep hay chua\n";
					break;
				}
				case 11:
				{
					std::cout << "Nhap ma nhan vien ban can tim kiem va sua lai ten:";
					std::cin.ignore();
					std::cin.getline(matim, 30);
					thongbao = suaTenNV(listnv, matim);
					std::cout << thongbao << std::endl;
					break;
				}
				case 12:
				{
					ghiFileNV(listnv, "Nhanvien.dat");
					break;
				}
				case 13:
				{
					docFileNV(listnv, "Nhanvien.dat");
					break;
				}
				case 14:
				{
					themNV(listnv, makeNodeNV(nv));
					std::cout << "Khoi phuc nhan vien thanh cong \n";
					break;
				}
				default:
				{
					std::cout << "Nhap lai theo huong dan.\n";
					break;
				}
				}
			}
		}
		else if (choice == 3)
		{
			while (true)
			{
				MenuKhoa();
				int choiceKhoa;
				std::cin >> choiceKhoa;
				if (choiceKhoa == 0)
				{
					break;
				}
				switch (choiceKhoa)
				{
				case 1:
				{
					int soKhoa;
					std::cout << "Nhap so khoa ban can quan ly:";
					std::cin >> soKhoa;
					std::cin.ignore();
					for (int i = 0; i < soKhoa; i++)
					{
						Khoa *khoa = nhapKhoa(listnv);
						if (khoa != nullptr)
						{
							thongbao = themKhoa(listkhoa, makeNodeKhoa(*(khoa))) ? "Them thanh cong \n" : "Them that bai \n";
							std::cout << thongbao << std::endl;
						}
						else
						{
							std::cout << "Ban da thuc hien sai o buoc nhap khoa \n";
							continue;
						}
						// thongbao = themKhoa(listkhoa, makeNodeKhoa(*(nhapKhoa(listnv)))) ? "Them thanh cong \n" : "Them that bai \n";
						// std::cout << thongbao << std::endl;
					}
					break;
				}
				case 2:
				{
					// hienDSNV(listkhoa.head->data.listnvthuockhoa);
					hienDSKhoa(listkhoa);
					break;
				}
				case 3:
				{
					thongbao = themKhoacuoiDS(listkhoa, makeNodeKhoa(*(nhapKhoa(listnv)))) ? "Them thanh cong \n" : "Them that bai \n";
					std::cout << thongbao << std::endl;
					break;
				}
				case 4:
				{
					thongbao = xoaKhoadauDS(listkhoa, khoa) ? "Xoa thanh cong \n" : "Xoa that bai \n";
					std::cout << thongbao << std::endl;
					break;
				}
				case 5:
				{
					thongbao = xoaKhoacuoiDS(listkhoa, khoa) ? "Xoa thanh cong \n" : "Xoa that bai \n";
					std::cout << thongbao << std::endl;
					break;
				}
				case 6:
				{
					std::cout << "Nhap ma khoa ban can tim kiem va xoa khoi danh sach:";
					std::cin.ignore();
					std::cin.getline(matim, 30);
					thongbao = xoaKhoavoiMa(listkhoa, matim, khoa);
					std::cout << thongbao << std::endl;
					break;
				}
				case 7:
				{
					std::cout << "Nhap ma khoa ban can tim kiem va in ra man hinh:";
					std::cin.ignore();
					std::cin.getline(matim, 30);
					inKhoavoiMa(timKhoa(listkhoa, matim));
					break;
				}

				case 8:
				{
					std::cout << "Nhap ma khoa ban can tim kiem va chen sau khoa do:";
					std::cin.ignore();
					std::cin.getline(matim, 30);
					thongbao = chensauKhoa(listkhoa, listnv, matim);
					std::cout << thongbao << std::endl;
					break;
				}
				case 9:
				{
					NodeKhoa *tam = khoaMaxNV(listkhoa);
					if (tam != nullptr)
					{
						std::cout << "Danh sach khoa hien tai dang rong \n";
					}
					else
					{
						hienKhoa(tam->data);
					}
					break;
				}
				case 10:
				{
					sapXepKhoatheoSLNV(listkhoa);
					std::cout << "Ban nen  chon 2 de kiem tra xem danh sach da duoc sap xep hay chua\n";
					break;
				}
				case 11:
				{
					ghiFileKhoa(listkhoa, "Khoa.dat");
					break;
				}
				case 12:
				{
					docFileKhoa(listkhoa, "Khoa.dat");
					break;
				}
				case 13:
				{
					themKhoa(listkhoa, makeNodeKhoa(khoa));
					std::cout << "Khoi phuc khoa thanh cong\n";
					break;
				}
				default:
				{
					std::cout << "Nhap lai theo huong dan.\n";
					break;
				}
				}
			}
		}
		else if (choice == 4)
		{
			int mabl;
			while (true)
			{
				MenuBangLuong();
				int choiceBL;
				std::cin >> choiceBL;
				if (choiceBL == 0)
				{
					break;
				}
				switch (choiceBL)
				{
				case 1:
				{
					int soBL;
					std::cout << "Nhap so bang luong ban can quan ly:";
					std::cin >> soBL;
					for (int i = 0; i < soBL; i++)
					{
						Bangluong *bl = nhapBL(listnv);
						if (bl != nullptr)
						{
							thongbao = themBL(root, makeNodeBL(*bl)) ? "Them thanh cong \n" : "Them that bai\n";
							std::cout << thongbao << std::endl;
						}
						else
						{
							std::cout << "Ban nhap sai \n";
							continue;
						}
						// thongbao = themBL(root, makeNodeBL(*bl)) ? "Them thanh cong \n" : "Them that bai\n";
						// std::cout << thongbao << std::endl;
					}
					break;
				}
				case 2:
				{
					std::cout << "Hien bang luong theo thu tu tien tu\n";
					HienTreeBL_NLR(root);
					break;
				}
				case 3:
				{
					std::cout << "Hien bang luong theo thu tu trung tu\n";
					HienTreeBL_LNR(root);
					break;
				}
				case 4:
				{
					std::cout << "Hien bang luong theo thu tu hau tu \n";
					HienTreeBL_LRN(root);
					break;
				}
				case 5:
				{
					std::cout << "Nhap ma bang luong ban can tim kiem ra in ra man hinh:";
					std::cin >> mabl;
					NodeBL *tam = timBL(root, mabl);
					if (tam != nullptr)
					{
						std::cout << "Tim thay thong tin bang luong voi ma chi dinh \n";
						hienBL(tam->data);
					}
					else
					{
						std::cout << "Khong tim thay thong tin bang luong voi ma chi dinh";
					}
					break;
				}
				case 6:
				{
					std::cout << "Nhap ma bang luong ban can tim kiem va xoa khoi cay bang luong:";
					std::cin >> mabl;
					NodeBL *blcanxoa = timBL(root, mabl);
					if (blcanxoa != nullptr)
					{
						thongbao = xoaNodevoiMa(root, blcanxoa, bl) ? "Xoa thanh cong \n" : "Xoa that bai \n";
						std::cout << thongbao << std::endl;
					}
					else
					{
						std::cout << "Ban da nhap sai o buoc nhap ma de xoa hoac cay rong \n";
					}
					// thongbao = xoaNodevoiMa(root, blcanxoa, bl) ? "Xoa thanh cong \n" : "Xoa that bai \n";
					// std::cout << thongbao << std::endl;
					break;
				}
				case 7:
				{
					std::cout << "Nhap ma bang luong ban can tim kiem va sua thong tin nhan vien cua bang luong:";
					std::cin >> mabl;
					NodeBL *bl = timBL(root, mabl);
					if (bl != nullptr)
					{
						thongbao = suaTTNVQuaMaBL(root, mabl, listnv) ? "Sua thanh cong \n" : "Sua that bai \n";
						std::cout << thongbao << std::endl;
					}
					else
					{
						std::cout << "Ban da sai o buoc tim kiem bang luong \n";
					}
					break;
				}
				case 8:
				{
					std::cout << "Nhap muc luong quy dinh ban can kiem tra:";
					float luong;
					std::cin >> luong;
					int count = demBangLuongLonHon(root, luong);
					if (count > 0)
					{
						std::cout << "So bang luong co tong luong lon hon " << luong << " la:" << count << std::endl;
					}
					else
					{
						std::cout << "Khong co bang luong nao co tong tien lon hon " << luong << std::endl;
					}
					break;
				}
				case 9:
				{
					ghiFileBL(root, "Bangluong.dat");
					break;
				}
				case 10:
				{
					docFileBL(root, "Bangluong.dat");
					break;
				}
				case 11:
				{
					themBL(root, makeNodeBL(bl));
					std::cout << "Khoi phuc bang luong thanh cong \n";
					break;
				}
				default:
				{
					std::cout << "Vui long nhap lai theo huong dan \n";
					break;
				}
				}
			}
		}
	} while (choice != 0);
}
