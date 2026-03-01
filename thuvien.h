#include<iostream>
#include<iomanip>
#include<string>
#include<regex>
#include<cctype> 
#include<fstream>
#include<sstream>
#include<vector>
#include<Windows.h>

using namespace std;


//Sinh vien
struct SinhVien {
	string mssv;
	string tensv;
	string malop;
};
struct DanhSachSV {
	vector<SinhVien> danhSachSV;
};

//Mon hoc
struct MonHoc {
	string mamh;
	string tenmh;
	int sotinchi;
};

struct DanhSachMH {
	vector<MonHoc> danhSachMH;
};

//Dang ki
struct DangKi {
	SinhVien sinhv;
	MonHoc monh;
};
struct DanhSachDK {
	vector<DangKi> danhSachDK;
};


void setTextColor(int maMau);

//QUAN LY SINH VIEN
void themSinhVien(DanhSachSV& dssv);
string boQuaKhoangTrangDau(string& x);
bool kiemTraTenSV(string x);
void inHoa(string& x);
bool kiemtraLop(string x);
bool kiemTraHopLeMSSV(string x);
bool docFileSinhVien(const char* fileSinhVien, DanhSachSV& dssv);
bool ghiFileSinhVien(const char* fileSinhVien, DanhSachSV& dssv);
void xuatSinhVien(DanhSachSV dssv);
void xoaSinhVien(DanhSachSV& dssv, DanhSachDK dsdk);
bool kiemTraTrungMASSV(DanhSachSV dssv, string x);
void suaSinhVien(DanhSachSV& dssv);
bool kiemTraTonTaiMSSV(DanhSachSV dssv, string x);
void chuanHoaChuoi(string& x);
void timKiemSV(DanhSachSV dssv);
void timTheoMSSV(DanhSachSV dssv);
void timTheoLop(DanhSachSV dssv);
void timTheoTen(DanhSachSV dssv);
void timTongHop(DanhSachSV dssv);



//QUAN LY MON HOC
bool docFileMonHoc(const char* fileMonHoc, DanhSachMH& dsmh);
bool ghiFileMonHoc(const char* fileMonHoc, DanhSachMH& dsmh);
void themMonHoc(DanhSachMH& dsmh);
bool kiemTraMaMon(string x);
bool kiemTraTonTaiMH(DanhSachMH dsmh, string x);
bool kiemTraHopLeTC(int x);
bool kiemTraTenMH(string x);
void xuatDSMonHoc(DanhSachMH dsmh);
void xoaMonHoc(DanhSachMH& dsmh, DanhSachDK dsdk);
void suaMonHoc(DanhSachMH& dsmh);


//QUAN LY DANG KI MON HOC
bool docFileDangKi(const char* fileDangKi, DanhSachDK& dsdk);
bool ghiFileDangKi(const char* fileDangKi, DanhSachDK& dsdk);
void dangKyMonHoc(DanhSachSV& dsSV, DanhSachMH& dsMH, DanhSachDK& dsdk);
SinhVien timSinhVien(DanhSachSV dssv, string mssv);
MonHoc timMonHoc(DanhSachMH dsmh, string mamh);
void xuatFileDangKi(DanhSachDK dsdk, DanhSachSV dssv, DanhSachMH dsmh);
bool kiemTraSVDK(DanhSachDK dsdk, string mssv, string mamh);
bool kiemTraSVTrongDSDK(DanhSachDK dsdk, string mssv);
void huyDangKiMon(DanhSachDK& dsdk, DanhSachSV dssv, DanhSachMH dsmh);
void timKiemDK(DanhSachDK dsdk, DanhSachSV dssv, DanhSachMH dsmh);
void timKiemTheoMSSV(DanhSachDK dsdk, DanhSachSV dssv, DanhSachMH dsmh);
void timKiemTheoMaMH(DanhSachDK dsdk, DanhSachMH dsmh, DanhSachSV dssv);
void timKiemTheoLop(DanhSachDK dsdk, DanhSachSV dssv, DanhSachMH dsmh);
void timKiemTheoTC(DanhSachDK dsdk, DanhSachMH dsmh, DanhSachSV dssv);
void danhSachMonDDKI(DanhSachDK dsdk, DanhSachMH dsmh, DanhSachSV dssv, string maSV);
void xuatDanhSachMHChuaDKi(DanhSachDK dsdk, DanhSachMH dsmh, string maSV);