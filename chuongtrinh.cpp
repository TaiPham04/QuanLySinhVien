#include"thuvien.h"

void main()
{
	SetConsoleTitle(L"Quan Ly Dang Ki Mon Hoc");
	SinhVien sv;
	DanhSachMH dsmh;
	DanhSachDK dsdk;
	DanhSachSV dssv;
	int chon;

	docFileSinhVien("fileSinhVien.txt", dssv);
	docFileMonHoc("fileMonHoc.txt", dsmh);
	docFileDangKi("fileDangKi.txt", dsdk);


	system("cls");
	do {
		cout << "#=============[Menu]============#" << endl;
		cout << "|1.Quan ly sinh vien.		|" << endl;
		cout << "|2.Quan ly mon hoc.		|" << endl;
		cout << "|3.Quan ly dang ki mon hoc.	|" << endl;
		cout << "|4.Thoat.			|" << endl;
		cout << "#===============================#" << endl;
		cout << "Choice: ";
		cin >> chon;

		system("cls");

		if (chon)
			switch (chon)
			{

			case 1:
				system("cls");
				int chonSV;
				do
				{

					cout << "+----------[ Quan ly sinh vien ]--------+" << endl;
					cout << "|0.Thoat.				|" << endl;
					cout << "|1.Them sinh vien.			|" << endl;
					cout << "|2.Xoa sinh vien.			|" << endl;
					cout << "|3.Sua thong tin sinh vien.		|" << endl;
					cout << "|4.Tim kiem sinh vien.			|" << endl;
					cout << "|5.Xuat danh sach sinh vien.		|" << endl;
					cout << "+---------------------------------------+" << endl;
					cout << "Choice: ";
					cin >> chonSV;

					switch (chonSV)
					{
					case 0:
						break;
					case 1:
						system("cls");
						//xuatSinhVien(dssv);
						themSinhVien(dssv);
						ghiFileSinhVien("fileSinhVien.txt", dssv);

						break;
					case 2:
						system("cls");
						xuatSinhVien(dssv);
						//Xoa sinh vien
						xoaSinhVien(dssv, dsdk);
						ghiFileSinhVien("fileSinhVien.txt", dssv);
						break;
					case 3:
						system("cls");
						//Sua thong tin sinh vien.
						suaSinhVien(dssv);
						break;

					case 4:
						system("cls");
						timKiemSV(dssv);
						break;
					case 5:
						system("cls");
						xuatSinhVien(dssv);
						break;
					default:
						cout << "Lua chon khong ton tai!!!" << endl;
						continue;
					}
				} while (chonSV != 0);
				system("cls");
				break;


			case 2:
				system("cls");
				int chonMH;
				do {
					cout << "+------------[ Quan Ly Mon Hoc ]--------+" << endl;
					cout << "|0.Thoat.				|" << endl;
					cout << "|1.Them mon hoc.			|" << endl;
					cout << "|2.Xoa mon hoc.				|" << endl;
					cout << "|3.Sua thong tin mon hoc.		|" << endl;
					cout << "|4.Xuat danh sach mon hoc.		|" << endl;
					cout << "+---------------------------------------+" << endl;
					cout << "Choice: ";
					cin >> chonMH;

					switch (chonMH)
					{

					case 0:
						break;
					case 1:
						//them mon hoc
						system("cls");
						//xuatDSMonHoc(dsmh);
						themMonHoc(dsmh);
						ghiFileMonHoc("fileMonHoc.txt", dsmh);
						break;
					case 2:
						//xoa mon hoc
						system("cls");
						xuatDSMonHoc(dsmh);
						xoaMonHoc(dsmh, dsdk);
						ghiFileMonHoc("fileMonHoc.txt", dsmh);
						break;
					case 3:
						//sua thong tin mon hoc
						system("cls");
						xuatDSMonHoc(dsmh);
						suaMonHoc(dsmh);
						break;
					case 4:
						system("cls");
						xuatDSMonHoc(dsmh);
						break;
					default:
						cout << "Lua cho khong ton tai!!!" << endl;
						continue;
					}
				} while (chonMH != 0);
				system("cls");
				break;


			case 3:
				system("cls");
				int chonDK;
				do {

					cout << "+-----------[ Quan Ly Dang Ki ]---------+" << endl;
					cout << "|0.Thoat.				|" << endl;
					cout << "|1.Dang ki mon hoc.			|" << endl;
					cout << "|2.Huy dang ki mon.			|" << endl;
					cout << "|3.Tim kiem.				|" << endl;
					cout << "|4.Danh sach dang ki.			|" << endl;
					cout << "+---------------------------------------+" << endl;
					cout << "Choice: ";
					cin >> chonDK;

					switch (chonDK)
					{

					case 0:
						break;
					case 1:
						//them mon hoc
						system("cls");
						dangKyMonHoc(dssv, dsmh, dsdk);
						ghiFileDangKi("fileDangKi.txt", dsdk);

						break;
					case 2:
						//huy dang ki mon hoc
						system("cls");
						huyDangKiMon(dsdk, dssv, dsmh);
						ghiFileDangKi("fileDangKi.txt", dsdk);

						break;
					case 3:
						//tim kiem dang ki
						system("cls");
						timKiemDK(dsdk, dssv, dsmh);

						break;

					case 4:
						system("cls");
						xuatFileDangKi(dsdk, dssv, dsmh);
						break;
					default:
						cout << "Lua cho khong ton tai!!!" << endl;
						continue;
					}

				} while (chonDK != 0);
				system("cls");
				break;


			case 4:
				break;
			default:
				cout << "Lua chon khong ton tai!!!" << endl;
				continue;
			}
	} while (chon != 4);

}