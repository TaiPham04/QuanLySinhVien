#include"thuvien.h"



void setTextColor(int maMau) {
	// Lấy handle tới console hiện tại
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

	// Đặt màu chữ theo mã màu
	SetConsoleTextAttribute(hConsole, maMau);
}

void themSinhVien(DanhSachSV& dssv)
{
	SinhVien sv;
	do {
		cout << "\nMa so sinh vien: ";
		cin >> sv.mssv;

		inHoa(sv.mssv);
		while (kiemTraTrungMASSV(dssv, sv.mssv) == true)
		{
			cout << "\nMa sinh vien da ton tai. Vui long nhap lai!!!";
			cout << "\nMa sinh vien: ";
			cin >> sv.mssv;
		}

	} while (kiemTraHopLeMSSV(sv.mssv) == false);

	do {
		cout << "\nLop: ";
		cin >> sv.malop;

		inHoa(sv.malop);

	} while (kiemtraLop(sv.malop) == false);



	do {
		cout << "\nHo va Ten: ";
		cin.ignore();
		getline(cin, sv.tensv);
	} while (kiemTraTenSV(sv.tensv) == false);

	chuanHoaChuoi(sv.tensv);

	setTextColor(2);
	cout << "\nDa them sinh vien thanh cong!!!" << endl;
	setTextColor(7);

	dssv.danhSachSV.push_back(sv);
}

string boQuaKhoangTrangDau(string& x)
{
	while (!x.empty() && x[0] == ' ') {
		x.erase(0, 1); // Xóa ký tự đầu tiên nếu là khoảng trắng
	}
	return x; // Trả về chuỗi đã xóa khoảng trắng đầu
}

bool kiemTraTenSV(string x) //chi can dem so luong khoang trang >1 => correct
{
	int dem = 0;
	for (int i = 0; i < x.length(); i++)
	{
		if (x[0] == ' ')
		{
			boQuaKhoangTrangDau(x);
		}
		if (x[i] == ' ')
			dem++;
	}
	if (dem >= 1) {
		return true;
	}
	return false;
}

void inHoa(string& x)
{
	for (size_t i = 0; i < x.length(); ++i) {
		x[i] = toupper(x[i]); // Chuyển từng ký tự thành chữ in hoa
	}
}

bool kiemtraLop(string x)
{
	regex pattern("^D\\d{2}"); // ^,$ mo dau va ket thuc chuoi; D\\d{2} bat dau bang D va sau do la 2 ki tu so; _TH\\d{2} bat dau bang _TH va sau do la 2 ki tu so
	if (regex_match(x, pattern)) // kiem tra chuoi x co phu hop voi bieu thuc chinh quy hay khong(bieu thuc da khai bao).
	{
		return true;
	}
	return false;
}

bool kiemTraHopLeMSSV(string x)
{
	regex pattern("^DH\\d{3}$");
	if (regex_match(x, pattern))
	{
		return true;
	}
	return false;
}

bool docFileSinhVien(const char* fileSinhVien, DanhSachSV& dssv)
{
	ifstream file(fileSinhVien); // Mở file để đọc
	if (!file.is_open()) {
		cout << "\nKhong the mo file " << fileSinhVien << endl;
		return false;
	}

	string line;
	while (getline(file, line)) {
		stringstream ss(line); // Sử dụng stringstream để phân tích dòng dữ liệu
		SinhVien sv;
		ss >> sv.mssv >> sv.malop; // Đọc MSSV và mã lớp

		// Đọc toàn bộ tên sinh viên
		getline(ss, sv.tensv);

		// Loại bỏ khoảng trắng thừa trong `tensv`
		size_t first = sv.tensv.find_first_not_of(' ');
		size_t last = sv.tensv.find_last_not_of(' ');
		if (first != string::npos && last != string::npos) {
			sv.tensv = sv.tensv.substr(first, last - first + 1);
		}
		else {
			sv.tensv = ""; // Nếu chỉ toàn khoảng trắng, đặt tên sinh viên là chuỗi rỗng
		}

		// Thêm sinh viên vào danh sách
		dssv.danhSachSV.push_back(sv);
	}

	file.close(); // Đóng file sau khi đọc xong
	return true;
}

bool ghiFileSinhVien(const char* fileSinhVien, DanhSachSV& dssv)
{
	ofstream file(fileSinhVien);
	if (!file.is_open()) {
		cout << "\nKhong the mo file " << fileSinhVien << endl;
		return false;
	}

	for (const auto& sv : dssv.danhSachSV) {
		string tensv = sv.tensv;
		size_t first = tensv.find_first_not_of(' ');
		size_t last = tensv.find_last_not_of(' ');
		if (first != string::npos && last != string::npos) {
			tensv = tensv.substr(first, last - first + 1);
		}
		else {
			tensv = ""; // Nếu tên sinh viên toàn khoảng trắng
		}

		// Ghi vào file
		file << sv.mssv << " "    
			<< sv.malop << " " 
			<< tensv << endl;  
	}

	file.close();
	return true;
}

void xuatSinhVien(DanhSachSV dssv)
{
	// Chiều rộng các cột
	const int widthMSSV = 10;
	const int widthMaLop = 10;
	const int widthTenSV = 25;

	// In tiêu đề
	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthTenSV, '-') << "+" << endl;

	cout << "|" << setw(widthMSSV) << left << " MSSV"
		<< "|" << setw(widthMaLop) << left << " Ma Lop"
		<< "|" << setw(widthTenSV) << left << " Ten Sinh Vien"
		<< "|" << endl;

	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthTenSV, '-') << "+" << endl;

	// In từng sinh viên
	for (const auto& sv : dssv.danhSachSV) {
		cout << "|" << setw(widthMSSV) << left << sv.mssv
			<< "|" << setw(widthMaLop) << left << sv.malop
			<< "|" << setw(widthTenSV) << left << sv.tensv
			<< "|" << endl;
	}

	// In đường kết thúc bảng
	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthTenSV, '-') << "+" << endl;
}


void xoaSinhVien(DanhSachSV& dssv, DanhSachDK dsdk) {
	string x;
	do {
		cout << "\nNhap ma so sinh vien can xoa: ";
		cin >> x;

		inHoa(x);

		for (auto dk : dsdk.danhSachDK)
		{
			if (dk.sinhv.mssv == x)
			{
				setTextColor(4);
				cout << "\nSinh vien nay da thuc hien dang ki mon!!!" << endl;
				setTextColor(7);
				return;
			}
		}

		if (!kiemTraHopLeMSSV(x))
		{
			setTextColor(4);
			cout << "\nMa sinh vien khong hop le. Vui long nhap lai!!!" << endl;
			setTextColor(7);
			continue;
		}

		if (!kiemTraTonTaiMSSV(dssv, x))
		{
			setTextColor(4);
			cout << "\nMa sinh vien nay khong ton tai. Vui long nhap lai!!!" << endl;
			setTextColor(7);
			continue;
		}
		break;
	} while (true);


	for (auto it = dssv.danhSachSV.begin(); it != dssv.danhSachSV.end(); ++it) {
		if (x == it->mssv) {
			// Xóa sinh viên khỏi danh sách
			dssv.danhSachSV.erase(it);
			setTextColor(2);
			cout << "Da xoa sinh vien co ma so " << x << endl;
			setTextColor(7);
			return;
		}
	}
	setTextColor(4);
	cout << "Khong tim thay sinh vien co ma so " << x << endl;
	setTextColor(7);
}

bool kiemTraTrungMASSV(DanhSachSV dssv, string x)
{
	for (int i = 0; i < dssv.danhSachSV.size(); i++) {
		if (dssv.danhSachSV[i].mssv == x) {
			return true; // Trùng mssv
		}
	}
	return false; // Không trùng mssv
}

void suaSinhVien(DanhSachSV& dssv)
{
	do {
		xuatSinhVien(dssv);
		string x;
		cout << "\nNhap ma so sinh vien de chinh sua thong tin('exit' de thoat): ";
		cin >> x;
		inHoa(x);
		if (x == "exit" || x == "EXIT")
		{
			system("cls");
			return;
		}
		while (!kiemTraTonTaiMSSV(dssv, x))
		{
			setTextColor(4);
			cout << "\nMa so sinh vien khong ton tai!!";
			setTextColor(7);
			cout << "\nNhap lai: ";
			cin >> x;
			inHoa(x);
		}

		while (!kiemTraHopLeMSSV(x))
		{
			setTextColor(4);
			cout << "\nMa khong hop le. Nhap lai: ";
			setTextColor(7);
			cin >> x;
			inHoa(x);
		}
		for (int i = 0; i < dssv.danhSachSV.size(); i++)
		{
			if (dssv.danhSachSV[i].mssv == x)
			{
				cout << "---Thong tin sinh vien---" << endl;
				cout << "MSSV: " << dssv.danhSachSV[i].mssv << endl;
				cout << "Lop: " << dssv.danhSachSV[i].malop << endl;
				cout << "Ten: " << dssv.danhSachSV[i].tensv << endl;
				cout << "--------------------------" << endl;

				int chon;
				cout << "\nChon thong tin can sua: ";
				cout << "\n1.Lop";
				cout << "\n2.Ten.";
				cout << "\n3.Thoat";
				cout << "\nChoice: ";
				cin >> chon;

				if (chon == 1)
				{
					string y;
					cout << "\nMa lop: ";
					cin >> y;
					inHoa(y);
					while (!kiemtraLop(y))
					{
						setTextColor(4);
						cout << "\nMa lop khong hop le!";
						setTextColor(7);
						cout << "\nMa lop: ";
						cin >> y;
						inHoa(y);
					}
					dssv.danhSachSV[i].malop = y;
					ghiFileSinhVien("fileSinhVien.txt", dssv);
					setTextColor(2);
					cout << "\nDa chinh sua thanh cong!!!" << endl;
					setTextColor(7);
				}
				else if (chon == 2)
				{
					string z;
					cout << "\nTen: ";
					cin.ignore();
					getline(cin, z);
					while (!kiemTraTenSV(z))
					{
						setTextColor(4);
						cout << "\nTen khong hop le!";
						setTextColor(7);
						cout << "\nTen: ";
						cin.ignore();
						getline(cin, z);
					}
					chuanHoaChuoi(z);
					dssv.danhSachSV[i].tensv = z;
					ghiFileSinhVien("fileSinhVien.txt", dssv);
					setTextColor(2);
					cout << "\nDa chinh sua thanh cong!!!" << endl;
					setTextColor(7);
				}
				else
					break;
			}
		}

		char choice;
		do {
			cout << "\nBan co chac chan muon thoat khong? (Y/N): ";
			cin >> choice;

			if (choice == 'Y' || choice == 'y') {
				system("cls");
				return; // Thoát
			}
			else if (choice == 'N' || choice == 'n') {
				system("cls");
				break; // Quay lại
			}
			else {
				cout << "Lua chon khong hop le. Vui long chon lai.\n";
			}
		} while (true);
	} while (true);
}

bool kiemTraTonTaiMSSV(DanhSachSV dssv, string x)
{
	for (int i = 0; i < dssv.danhSachSV.size(); i++)
	{
		if (dssv.danhSachSV[i].mssv == x)
		{
			return true; //ton tai
		}
	}
	return false; //khong ton tai
}

void chuanHoaChuoi(string& x)
{
	while (!x.empty() && isspace(x[0])) {
		x.erase(0, 1);
	}

	// Xóa khoảng trắng ở cuối chuỗi
	while (!x.empty() && isspace(x.back())) {
		x.pop_back();
	}

	string result = ""; // Kết quả sau chuẩn hóa
	bool dauTu = true;  // Cờ xác định ký tự đầu từ

	for (size_t i = 0; i < x.length(); i++) {
		if (isspace(x[i])) {
			result += ' '; // Thêm khoảng trắng vào kết quả
			dauTu = true;  // Đánh dấu từ mới
		}
		else {
			if (dauTu) {
				result += toupper(x[i]); // Ký tự đầu viết hoa
				dauTu = false;
			}
			else {
				result += tolower(x[i]); // Các ký tự khác viết thường
			}
		}
	}

	x = result; // Gán chuỗi đã chuẩn hóa lại cho tham biến

}

void timKiemSV(DanhSachSV dssv)
{
	do {
		int chon;
		cout << "+---------------------------------------+" << endl;
		cout << "|Chon phuong thuc tim kiem:		|" << endl;
		cout << "+---------------------------------------+" << endl;
		cout << "|0.Tro lai				|" << endl;
		cout << "|1.Tim kiem theo ma sinh vien.		|" << endl;
		cout << "|2.Tim kiem theo lop.			|" << endl;
		cout << "|3.Tim kiem theo ten.			|" << endl;
		cout << "|4.Tim tong hop.				|" << endl;
		cout << "+---------------------------------------+" << endl;
		cout << "Choice: ";
		cin >> chon;
		switch (chon)
		{
		case 0:
			system("cls");
			return;
		case 1:
			do {
				//Tìm theo mã
				timTheoMSSV(dssv);

				char choice;
				do {
					cout << "\nBan co muon tiep tuc khong? (Y/N): ";
					cin >> choice;

					if (choice == 'Y' || choice == 'y') {
						system("cls");
						break; // Quay lại
					}
					else if (choice == 'N' || choice == 'n') {
						system("cls");
						return; // Thoát khỏi hàm
					}
					else {
						cout << "Lua chon khong hop le. Vui long chon lai.\n";
					}
				} while (true);
				break;
			} while (true);
			break;
		case 2:
			do {
				//Tìm theo lớp
				timTheoLop(dssv);

				char choice;
				do {
					cout << "\nBan co muon tiep tuc khong? (Y/N): ";
					cin >> choice;

					if (choice == 'Y' || choice == 'y') {
						system("cls");
						break; // Quay lại
					}
					else if (choice == 'N' || choice == 'n') {
						system("cls");
						return; // Thoát khỏi hàm
					}
					else {
						cout << "Lua chon khong hop le. Vui long chon lai.\n";
					}
				} while (true);
				break;
			} while (true);
			break;
		case 3:
			do {
				//Tìm theo tên
				timTheoTen(dssv);

				char choice;
				do {
					cout << "\nBan co muon tiep tuc khong? (Y/N): ";
					cin >> choice;

					if (choice == 'Y' || choice == 'y') {
						system("cls");
						break; // Quay lại
					}
					else if (choice == 'N' || choice == 'n') {
						system("cls");
						return; // Thoát khỏi hàm
					}
					else {
						cout << "Lua chon khong hop le. Vui long chon lai.\n";
					}
				} while (true);
				break;
			} while (true);
			break;

		case 4:
			timTongHop(dssv);

			do {
				char choice;
				do {
					cout << "\nBan co muon tiep tuc khong? (Y/N): ";
					cin >> choice;

					if (choice == 'Y' || choice == 'y') {
						system("cls");
						break; // Quay lại
					}
					else if (choice == 'N' || choice == 'n') {
						system("cls");
						return; // Thoát khỏi hàm
					}
					else {
						cout << "Lua chon khong hop le. Vui long chon lai.\n";
					}
				} while (true);
				break;
			} while (true);
			break;

		default:
			cout << "Lua chon khong ton tai!!!" << endl;
			continue;
		}
	} while (true);
}

void timTheoMSSV(DanhSachSV dssv)
{
	SinhVien sv;

	do {
		cout << "\nNhap ma so sinh vien(VD: DH007): ";
		cin >> sv.mssv;
		inHoa(sv.mssv);
		while (kiemTraTonTaiMSSV(dssv, sv.mssv) == false)
		{
			cout << "\nMa sinh vien khong ton tai trong he thong,Vui long nhap lai!";
			cout << "\nMa so sinh vien: ";
			cin >> sv.mssv;
			inHoa(sv.mssv);
		}

	} while (kiemTraHopLeMSSV(sv.mssv) == false);
	const int widthMSSV = 10;
	const int widthMaLop = 10;
	const int widthTenSV = 25;

	// In tiêu đề
	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthTenSV, '-') << "+" << endl;

	cout << "|" << setw(widthMSSV) << left << " MSSV"
		<< "|" << setw(widthMaLop) << left << " Ma Lop"
		<< "|" << setw(widthTenSV) << left << " Ten Sinh Vien"
		<< "|" << endl;

	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthTenSV, '-') << "+" << endl;

	for (int i = 0; i < dssv.danhSachSV.size(); i++)
	{
		if (dssv.danhSachSV[i].mssv == sv.mssv) {
			cout << "|" << setw(widthMSSV) << left << dssv.danhSachSV[i].mssv
				<< "|" << setw(widthMaLop) << left << dssv.danhSachSV[i].malop
				<< "|" << setw(widthTenSV) << left << dssv.danhSachSV[i].tensv
				<< "|" << endl;
		}
	}

	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthTenSV, '-') << "+" << endl;

}

void timTheoLop(DanhSachSV dssv)
{
	SinhVien sv;
	do {
		cout << "\nNhap ma lop sinh vien(VD: D02): ";
		cin >> sv.malop;
		inHoa(sv.malop);
		if (!kiemtraLop(sv.malop))
		{
			cout << "\nMa lop khong hop le. Vui long nhap lai!";
			continue;
		}
		break;
	} while (true);

	const int widthMSSV = 10;
	const int widthMaLop = 10;
	const int widthTenSV = 25;

	// In tiêu đề
	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthTenSV, '-') << "+" << endl;

	cout << "|" << setw(widthMSSV) << left << " MSSV"
		<< "|" << setw(widthMaLop) << left << " Ma Lop"
		<< "|" << setw(widthTenSV) << left << " Ten Sinh Vien"
		<< "|" << endl;

	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthTenSV, '-') << "+" << endl;

	for (int i = 0; i < dssv.danhSachSV.size(); i++)
	{
		if (dssv.danhSachSV[i].malop == sv.malop) {
			cout << "|" << setw(widthMSSV) << left << dssv.danhSachSV[i].mssv
				<< "|" << setw(widthMaLop) << left << dssv.danhSachSV[i].malop
				<< "|" << setw(widthTenSV) << left << dssv.danhSachSV[i].tensv
				<< "|" << endl;
		}
	}

	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthTenSV, '-') << "+" << endl;
}

void timTheoTen(DanhSachSV dssv)
{
	SinhVien sv;

	cout << "\nNhap ten sinh vien(VD: Nguyen Van An): ";
	cin.ignore();
	getline(cin, sv.tensv);

	while (!kiemTraTenSV(sv.tensv))
	{
		cout << "\nTen sinh vien khong hop le. Vui long nhap lai!";
		cout << "\nTen sinh vien: ";
		cin.ignore();
		getline(cin, sv.tensv);
	}
	chuanHoaChuoi(sv.tensv);

	const int widthMSSV = 10;
	const int widthMaLop = 10;
	const int widthTenSV = 25;

	// In tiêu đề
	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthTenSV, '-') << "+" << endl;

	cout << "|" << setw(widthMSSV) << left << " MSSV"
		<< "|" << setw(widthMaLop) << left << " Ma Lop"
		<< "|" << setw(widthTenSV) << left << " Ten Sinh Vien"
		<< "|" << endl;

	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthTenSV, '-') << "+" << endl;

	for (int i = 0; i < dssv.danhSachSV.size(); i++)
	{
		if (dssv.danhSachSV[i].tensv == sv.tensv) {
			cout << "|" << setw(widthMSSV) << left << dssv.danhSachSV[i].mssv
				<< "|" << setw(widthMaLop) << left << dssv.danhSachSV[i].malop
				<< "|" << setw(widthTenSV) << left << dssv.danhSachSV[i].tensv
				<< "|" << endl;
		}
	}

	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthTenSV, '-') << "+" << endl;
}

void timTongHop(DanhSachSV dssv)
{
	string x;
	cout << "\nNhap thong tin can tim: ";
	cin >> x;
	chuanHoaChuoi(x);
	
	
	const int widthMSSV = 10;
	const int widthMaLop = 10;
	const int widthTenSV = 25;

	// In tiêu đề
	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthTenSV, '-') << "+" << endl;

	cout << "|" << setw(widthMSSV) << left << " MSSV"
		<< "|" << setw(widthMaLop) << left << " Ma Lop"
		<< "|" << setw(widthTenSV) << left << " Ten Sinh Vien"
		<< "|" << endl;

	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthTenSV, '-') << "+" << endl;

	if (kiemTraHopLeMSSV(x) == true)
	{
		for (int i = 0; i < dssv.danhSachSV.size(); i++)
		{
			if (dssv.danhSachSV[i].mssv == x) {
				cout << "|" << setw(widthMSSV) << left << dssv.danhSachSV[i].mssv
					<< "|" << setw(widthMaLop) << left << dssv.danhSachSV[i].malop
					<< "|" << setw(widthTenSV) << left << dssv.danhSachSV[i].tensv
					<< "|" << endl;
			}
		}
	}

	else if (kiemtraLop(x) == true)
	{
		for (int i = 0; i < dssv.danhSachSV.size(); i++)
		{
			if (dssv.danhSachSV[i].malop == x) {
				cout << "|" << setw(widthMSSV) << left << dssv.danhSachSV[i].mssv
					<< "|" << setw(widthMaLop) << left << dssv.danhSachSV[i].malop
					<< "|" << setw(widthTenSV) << left << dssv.danhSachSV[i].tensv
					<< "|" << endl;
			}
		}
	}

	else
	{
		for (int i = 0; i < dssv.danhSachSV.size(); i++)
		{
			if (dssv.danhSachSV[i].tensv == x) {
				cout << "|" << setw(widthMSSV) << left << dssv.danhSachSV[i].mssv
					<< "|" << setw(widthMaLop) << left << dssv.danhSachSV[i].malop
					<< "|" << setw(widthTenSV) << left << dssv.danhSachSV[i].tensv
					<< "|" << endl;
			}
		}
	}


	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthTenSV, '-') << "+" << endl;
	
}


bool docFileMonHoc(const char* fileMonHoc, DanhSachMH& dsmh)
{
	ifstream file(fileMonHoc);
	if (!file.is_open())
	{
		cout << "\nKhong the mo file " << fileMonHoc << endl;
		return false;
	}

	MonHoc mh;
	while (file >> mh.mamh >> mh.sotinchi)
	{
		file.ignore();  // Để bỏ qua ký tự newline sau khi đọc số tín chỉ
		getline(file, mh.tenmh);  // Đọc tên môn học
		dsmh.danhSachMH.push_back(mh);  // Thêm môn học vào danh sách
	}

	file.close();
	return true;
}

bool ghiFileMonHoc(const char* fileMonHoc, DanhSachMH& dsmh)
{
	ofstream fileOut(fileMonHoc);
	if (!fileOut.is_open()) {
		cerr << "Error: Cannot open file " << fileMonHoc << endl;
		return false; // Return false if file couldn't be opened
	}

	// Duyệt qua vector MonHoc trong DanhSachMH
	for (const auto& monHoc : dsmh.danhSachMH) {
		fileOut << monHoc.mamh << " "
			<< monHoc.sotinchi << " "
			<< monHoc.tenmh << endl;
	}

	fileOut.close();
	return true; // Return true if writing was successful
}

void themMonHoc(DanhSachMH& dsmh)
{
	MonHoc mh;
	do {
		cout << "\nMa mon hoc: ";
		cin >> mh.mamh;
		inHoa(mh.mamh);
		while (kiemTraTonTaiMH(dsmh, mh.mamh) == true)
		{
			setTextColor(4);
			cout << "\nMa mon hoc da ton tai. Vui long nhap lai!";
			setTextColor(7);
			cout << "\nMa mon hoc: ";
			cin >> mh.mamh;
			inHoa(mh.mamh);
		}
	} while (!kiemTraMaMon(mh.mamh));

	cout << "\nTin chi: ";
	cin >> mh.sotinchi;
	while (kiemTraHopLeTC(mh.sotinchi) == false)
	{
		setTextColor(4);
		cout << "\nTin chi khong hop le. Vui long nhap lai!!!";
		setTextColor(7);
		cout << "\nTin chi: ";
		cin >> mh.sotinchi;
	}
	do {
		cout << "\nTen mon hoc: ";
		cin.ignore();
		getline(cin, mh.tenmh);

	} while (kiemTraTenMH(mh.tenmh) == false);
	chuanHoaChuoi(mh.tenmh);

	setTextColor(2);
	cout << "\nDa them mon hoc thanh cong!!!" << endl;
	setTextColor(7);
	dsmh.danhSachMH.push_back(mh);
}

bool kiemTraMaMon(string x)
{
	regex pattern("^MH\\d{3}$");
	if (regex_match(x, pattern))
	{
		return true;
	}
	return false;
}

bool kiemTraTonTaiMH(DanhSachMH dsmh, string x)
{
	for (int i = 0; i < dsmh.danhSachMH.size(); i++)
	{
		if (dsmh.danhSachMH[i].mamh == x)
			return true; //co ton tai ma trong file (khong hop le)
	}
	return false; //khong ton tai ma trong file (hop le)
}

bool kiemTraHopLeTC(int x)
{
	if (x < 1 || x > 5)
	{
		return false; // khong hop le
	}
	return true;
}

bool kiemTraTenMH(string x) //vd: ten mon hoc la "Ki" la kh hop le hoac "Ki thuat" =>hop le "Ki thuat lap trinh"=> hop le
{

	int dem = 0;
	///*if (x[0] = ' ') boQuaKhoangTrangDau(x);*/
	for (int i = 0; i < x.length(); i++)
	{
		if (x[0] == ' ') boQuaKhoangTrangDau(x);
		if (x[i] == ' ')
			dem++;
	}
	if (dem >= 1)
		return true;
	return false;
}

void xuatDSMonHoc(DanhSachMH dsmh)
{
	const int widthMaMH = 10;
	const int widthTinChi = 15;
	const int widthTenMH = 35;

	// In tiêu đề
	cout << "+" << string(widthMaMH, '-') << "+"
		<< string(widthTinChi, '-') << "+"
		<< string(widthTenMH, '-') << "+" << endl;

	cout << "|" << setw(widthMaMH) << left << " Ma MH"
		<< "|" << setw(widthTinChi) << left << " So Tin Chi"
		<< "|" << setw(widthTenMH) << left << " Ten Mon Hoc"
		<< "|" << endl;

	cout << "+" << string(widthMaMH, '-') << "+"
		<< string(widthTinChi, '-') << "+"
		<< string(widthTenMH, '-') << "+" << endl;

	// In từng môn học
	for (const auto& mh : dsmh.danhSachMH) {
		cout << "|" << setw(widthMaMH) << left << mh.mamh
			<< "|" << setw(widthTinChi) << left << mh.sotinchi
			<< "|" << setw(widthTenMH) << left << mh.tenmh
			<< "|" << endl;
	}

	// In đường kết thúc bảng
	cout << "+" << string(widthMaMH, '-') << "+"
		<< string(widthTinChi, '-') << "+"
		<< string(widthTenMH, '-') << "+" << endl;
}

void xoaMonHoc(DanhSachMH& dsmh, DanhSachDK dsdk)
{
	string x;
	do {
		cout << "\nNhap ma mon hoc can xoa: ";
		cin >> x;
		inHoa(x);
		if (!kiemTraMaMon(x))
		{
			setTextColor(4);
			cout << "\nMa mon hoc khong hop le. Vui long nhap lai!!! ";
			setTextColor(7);
			continue;
		}
		break;
	} while (true);

	for (int i = 0; i < dsdk.danhSachDK.size(); i++) {
		if (x == dsdk.danhSachDK[i].monh.mamh)
		{
			setTextColor(4);
			cout << "\nMon nay khong the xoa do da co sinh vien dang ki!!!" << endl;
			setTextColor(7);
			return;
		}
	}

	for (auto it = dsmh.danhSachMH.begin(); it != dsmh.danhSachMH.end(); ++it) {
		if (it->mamh == x) {
			// Xóa phần tử tại vị trí it
			dsmh.danhSachMH.erase(it);
			setTextColor(2);
			cout << "Da xoa mon hoc co ma so " << x << endl;
			setTextColor(7);
			return; 
		}
	}
	setTextColor(4);
	cout << "\nKhong tim thay ma mon hoc can xoa." << endl;
	setTextColor(7);
}

void suaMonHoc(DanhSachMH& dsmh)
{
	do {
		string x;
		cout << "\nNhap ma mon hoc de chinh sua: ";
		cin >> x;
		inHoa(x);
		
		if (!kiemTraMaMon(x))
		{
			setTextColor(4);
			cout << "\nMa mon hoc khong hop le. Vui long nhap lai!!!";
			setTextColor(7);
			continue;
		}
		
		if (!kiemTraTonTaiMH(dsmh, x))
		{
			setTextColor(4);
			cout << "\nMa mon hoc khong ton tai. Vui long nhap lai!!!";
			setTextColor(7);
			continue;
		}

		for (int i = 0; i < dsmh.danhSachMH.size(); i++)
		{
			if (dsmh.danhSachMH[i].mamh == x)
			{
				cout << "------------Thong Tin Mon Hoc--------------" << endl;
				cout << "MaMH: " << dsmh.danhSachMH[i].mamh << endl;
				cout << "SoTinChi: " << dsmh.danhSachMH[i].sotinchi << endl;
				cout << "TenMH: " << dsmh.danhSachMH[i].tenmh << endl;
				cout << "-------------------------------------------" << endl;


				int chon;
				cout << "\nChon thong tin can sua: ";
				cout << "\n1.Ten mon hoc.";
				cout << "\n2.So tin chi.";
				cout << "\n3.Thoat";
				cout << "\nChoice: ";
				cin >> chon;

				if (chon == 1)
				{
					string y;
					cout << "\nTen mon hoc: ";
					cin.ignore();
					getline(cin, y);
					chuanHoaChuoi(y);
					dsmh.danhSachMH[i].tenmh = y;
					ghiFileMonHoc("fileMonHoc.txt", dsmh);
					setTextColor(2);
					cout << "\nDa chinh sua thanh cong!!!" << endl;
					setTextColor(7);

				}
				else if (chon == 2)
				{
					int z;
					cout << "\nSo tin chi: ";
					cin >> z;
					while (!kiemTraHopLeTC(z))
					{
						setTextColor(4);
						cout << "\nSo tin chi khong hop le!!!" << endl;
						setTextColor(7);
						cout << "\nSo tin chi: ";
						cin >> z;
					}
					dsmh.danhSachMH[i].sotinchi = z;
					ghiFileMonHoc("fileMonHoc.txt", dsmh);
					setTextColor(2);
					cout << "\nDa chinh sua thanh cong!!!";
					setTextColor(7);
				}
				else
					/*system("cls");*/
					break;
			}
		}
		char choice;
		do {
			cout << "\nBan co chac chan muon thoat khong? (Y/N): ";
			cin >> choice;

			if (choice == 'Y' || choice == 'y') {
				system("cls");
				return; // Thoát
			}
			else if (choice == 'N' || choice == 'n') {
				break; // Quay lại
			}
			else {
				cout << "Lua chon khong hop le. Vui long chon lai.\n";
			}
		} while (true);
	} while (true);
}





bool docFileDangKi(const char* fileDangKi, DanhSachDK& dsdk)
{
	ifstream inFile(fileDangKi);
	if (!inFile.is_open()) {
		cout << "Khong the mo file " << fileDangKi << " de doc du lieu!" << endl;
		return false;
	}

	string maSV, maMH;
	while (inFile >> maSV >> maMH) {
		DangKi dangKi;
		dangKi.sinhv.mssv = maSV; // Gán mã sinh viên
		dangKi.monh.mamh = maMH; // Gán mã môn học
		dsdk.danhSachDK.push_back(dangKi); // Thêm vào danh sách
	}

	inFile.close();
	return true;

}

bool ghiFileDangKi(const char* fileDangKi, DanhSachDK& dsdk)
{
	ofstream outFile(fileDangKi);
	if (!outFile.is_open()) {
		cout << "Khong the mo file " << fileDangKi << " de ghi du lieu!" << endl;
		return false;
	}

	for (const auto& dangKi : dsdk.danhSachDK) {
		// Ghi mỗi dòng là một cặp Ma SV và Ma MH
		outFile << dangKi.sinhv.mssv << " " << dangKi.monh.mamh << endl;
	}

	outFile.close();
	return true;
}

void dangKyMonHoc(DanhSachSV& dsSV, DanhSachMH& dsMH, DanhSachDK& dsdk)
{
	string maSV;
	while (true) {
		xuatSinhVien(dsSV);
		cout << "Nhap ma sinh vien (hoac nhap 'exit' de ket thuc): ";
		cin >> maSV;
		inHoa(maSV);
		if (maSV == "exit" || maSV == "EXIT")
		{
			system("cls");
			break;
		}

		DangKi* dangKi = nullptr;
		int dem = 0;
		for (auto& dk : dsdk.danhSachDK)
		{
			if (dk.sinhv.mssv == maSV)
			{
				dem += dk.monh.sotinchi;
			}
		}
		if (dem > 10)
		{
			int chon;
			setTextColor(4);
			cout << "\nSo tin chi ban dang ki qua nhieu. Ban khong the dang ki them duoc nua!!!" << endl;
			setTextColor(7);
			break;
		}

		SinhVien* sinhVien = nullptr;
		for (auto& sv : dsSV.danhSachSV) {
			if (sv.mssv == maSV) {
				sinhVien = &sv;
				break;
			}
		}

		if (!sinhVien) {
			setTextColor(4);
			cout << "Khong tim thay sinh vien: " << maSV << endl;
			setTextColor(7);
			continue;
		}

		system("cls");

		while (true) {
			string maMH;
			danhSachMonDDKI(dsdk, dsMH, dsSV, maSV);
			xuatDanhSachMHChuaDKi(dsdk, dsMH, maSV);
			cout << "Nhap ma mon hoc muon dang ki(nhap 'back' de ngung dang ky mon): ";
			cin >> maMH;
			inHoa(maMH);
			if (maMH == "back" || maMH == "BACK")
			{
				system("cls");
				break;
			}

			MonHoc* monHoc = nullptr;
			for (auto& mh : dsMH.danhSachMH) {
				if (mh.mamh == maMH) {
					monHoc = &mh;
					break;
				}
			}
			if (kiemTraSVDK(dsdk, maSV, maMH))
			{
				setTextColor(9);
				cout << "\nSinh vien " << maSV << " da dang ki mon " << maMH << " roi!!!" << endl;
				setTextColor(7);
				continue;
			}

			if (!monHoc) {
				setTextColor(4);
				cout << "Khong tim thay mon hoc: " << maMH << endl;
				setTextColor(7);
				continue;
			}

			// Thêm đăng ký vào danh sách
			dsdk.danhSachDK.push_back({ *sinhVien, *monHoc });
			setTextColor(2);
			cout << "Da dang ky mon " << monHoc->tenmh << " thanh cong!!!" << endl;
			setTextColor(7);
		}
	}
}

SinhVien timSinhVien(DanhSachSV dssv, string mssv)
{
	for (const auto& sv : dssv.danhSachSV) {
		if (sv.mssv == mssv) {
			return sv;
		}
	}
	return { " ", " ", " " }; //Nếu hàm rỗng thì trả về giá trị rỗng lần lươt cho mssv, lớp, tên sv
}

MonHoc timMonHoc(DanhSachMH dsmh, string mamh)
{
	for (const auto& mh : dsmh.danhSachMH) {
		if (mh.mamh == mamh) {
			return mh;
		}
	}
	return { "", "", 0 };
}

void xuatFileDangKi(DanhSachDK dsdk, DanhSachSV dssv, DanhSachMH dsmh)
{
	const int widthMSSV = 10;
	const int widthMaLop = 10;
	const int widthTenSV = 25;
	const int widthMaMH = 10;
	const int widthTinChi = 10;
	const int widthTenMH = 45;
	// Tiêu đề
	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthTenSV, '-') << "+"
		<< string(widthMaMH, '-') << "+"
		<< string(widthTinChi, '-') << "+"
		<< string(widthTenMH, '-') << "+" << endl;

	cout << "|" << setw(widthMSSV) << left << "MSSV"
		<< "|" << setw(widthMaLop) << left << "Ma Lop"
		<< "|" << setw(widthTenSV) << left << "Ten SV"
		<< "|" << setw(widthMaMH) << left << "Ma MH"
		<< "|" << setw(widthTinChi) << left << "Tin Chi"
		<< "|" << setw(widthTenMH) << left << "Ten MH"
		<< "|" << endl;

	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthTenSV, '-') << "+"
		<< string(widthMaMH, '-') << "+"
		<< string(widthTinChi, '-') << "+"
		<< string(widthTenMH, '-') << "+" << endl;
	// Dữ liệu
	for (const auto& dk : dsdk.danhSachDK) {
		SinhVien sv = timSinhVien(dssv, dk.sinhv.mssv);
		MonHoc mh = timMonHoc(dsmh, dk.monh.mamh);

		cout << "|" << setw(widthMSSV) << left << sv.mssv
			<< "|" << setw(widthMaLop) << left << sv.malop
			<< "|" << setw(widthTenSV) << left << sv.tensv
			<< "|" << setw(widthMaMH) << left << mh.mamh
			<< "|" << setw(widthTinChi) << left << mh.sotinchi
			<< "|" << setw(widthTenMH) << left << mh.tenmh
			<< "|" << endl;
	}
	// Kết thúc bảng
	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthTenSV, '-') << "+"
		<< string(widthMaMH, '-') << "+"
		<< string(widthTinChi, '-') << "+"
		<< string(widthTenMH, '-') << "+" << endl;
}

bool kiemTraSVDK(DanhSachDK dsdk, string mssv, string mamh)
{
	for (int i = 0; i < dsdk.danhSachDK.size(); i++)
	{
		if (dsdk.danhSachDK[i].sinhv.mssv == mssv && dsdk.danhSachDK[i].monh.mamh == mamh)
			return true; // Sinh viên đã đki môn này rồi
	}
	return false;
}


bool kiemTraSVTrongDSDK(DanhSachDK dsdk, string mssv)
{
	for (size_t i = 0; i < dsdk.danhSachDK.size(); i++)
	{
		if (dsdk.danhSachDK[i].sinhv.mssv == mssv)
		{
			return true; //Sinh viên đã thực hiện đăng kí ít nhất 1 môn
		}
	}
	return false; //Sinh viên chưa thực hiện đăng kí bất kì môn nào
}

void huyDangKiMon(DanhSachDK& dsdk, DanhSachSV dssv, DanhSachMH dsmh)
{
	while (true) {
		string mssv, mamh;
		xuatFileDangKi(dsdk, dssv, dsmh);
		while (true) {
			cout << "\nNhap ma sinh vien can huy mon ('exit' de thoat): ";
			cin >> mssv;
			inHoa(mssv);

			if (mssv == "exit" || mssv == "EXIT") {
				system("cls");
				return; // Thoát
			}

			if (!kiemTraHopLeMSSV(mssv)) {
				setTextColor(4);
				cout << "Ma sinh vien khong hop le. Vui long nhap lai!!!\n";
				setTextColor(7);
				continue;
			}

			if (!kiemTraTonTaiMSSV(dssv, mssv)) {
				setTextColor(4);
				cout << "Ma sinh vien khong ton tai trong he thong. Vui long nhap lai!!!\n";
				setTextColor(7);
				continue;
			}

			if (!kiemTraSVTrongDSDK(dsdk, mssv))
			{
				setTextColor(4);
				cout << "\nSinh vien nay chua thuc hien dang ki mon!!!";
				setTextColor(7);
				continue;
			}
			break;
		}


		while (true) {
			danhSachMonDDKI(dsdk, dsmh, dssv, mssv);
			cout << "\nNhap ma mon can huy ('back' de tro lai, 'exit' de thoat): ";
			cin >> mamh;
			inHoa(mamh);
			if (mamh == "exit" || mamh == "EXIT") {
				system("cls");
				return; // Thoát 
			}

			if (mamh == "back" || mamh == "BACK") {
				break;; // Quay lại
			}

			if (!kiemTraMaMon(mamh)) {
				setTextColor(4);
				cout << "Ma mon hoc khong hop le. Vui long nhap lai!!!\n";
				setTextColor(7);
				continue;
			}

			if (!kiemTraTonTaiMH(dsmh, mamh)) {
				setTextColor(4);
				cout << "Ma mon hoc khong ton tai trong he thong. Vui long nhap lai!!!\n";
				setTextColor(7);
				continue;
			}
			break;
		}
		if (mamh == "exit" || mamh == "EXIT") {
			system("cls");
			return; // Thoát 
		}

		if (mamh == "back" || mamh == "BACK") {
			continue; // Quay lại
		}
		// Tìm và xóa đăng ký
		auto oldSize = dsdk.danhSachDK.size();
		dsdk.danhSachDK.erase( //Xóa phần tử trong danh sách đăng kí
			remove_if(dsdk.danhSachDK.begin(), dsdk.danhSachDK.end(), //Điều kiện là bắt đầu từ đầu danh sách đăng kí đến cuối danh sách
				[&mssv, &mamh](DangKi& dk) { // Xác định điều kiện xóa là mã số sinh viên và mã môn học trong cấu trúc đăng kí
					return dk.sinhv.mssv == mssv && dk.monh.mamh == mamh; //Trả về sinh viên và môn học cần thực hiện xóa và hàm erase sẽ xóa
				}),
			dsdk.danhSachDK.end());

		if (oldSize > dsdk.danhSachDK.size()) {
			setTextColor(2);
			cout << "Da huy dang ky mon hoc co ma " << mamh << " cua sinh vien " << mssv << ".\n";
			setTextColor(7);
		}
		else {
			setTextColor(4);
			cout << "Khong tim thay dang ky voi ma sinh vien " << mssv << " va ma mon hoc " << mamh << ".\n";
			setTextColor(7);
		}


		char choice;
		do {
			cout << "\nBan co muon tiep tuc khong? (Y/N): ";
			cin >> choice;

			if (choice == 'Y' || choice == 'y') {
				system("cls");
				break; // Quay lại vòng lặp chính, tiếp tục hủy đăng ký
			}
			else if (choice == 'N' || choice == 'n') {
				system("cls");
				return; // Thoát khỏi hàm
			}
			else {
				cout << "Lua chon khong hop le. Vui long chon lai.\n";
			}
		} while (true);
	}
}

void timKiemDK(DanhSachDK dsdk, DanhSachSV dssv, DanhSachMH dsmh)
{
	do {
		string mssv, mamh;

		int chon;
		cout << "+---------------------------------------+" << endl;
		cout << "|Chon phuong thuc tim kiem:		|" << endl;
		cout << "+---------------------------------------+" << endl;
		cout << "|0.Thoat.				|" << endl;
		cout << "|1.Tim kiem theo ma so sinh vien.	|" << endl;
		cout << "|2.Tim kiem theo ma mon hoc.		|" << endl;
		cout << "|3.Tim kiem theo lop.			|" << endl;
		cout << "|4.Tim theo so tin chi.			|" << endl;
		cout << "+---------------------------------------+" << endl;
		cout << "Choice: ";
		cin >> chon;

		switch (chon)
		{
		case 0:
			system("cls");
			return;

		case 1:
			do {
				timKiemTheoMSSV(dsdk, dssv, dsmh);

				char choice;
				do {
					cout << "\nBan co muon tiep tuc khong? (Y/N): ";
					cin >> choice;

					if (choice == 'Y' || choice == 'y') {
						system("cls");
						break; // Quay lại
					}
					else if (choice == 'N' || choice == 'n') {
						system("cls");
						return; // Thoát khỏi hàm
					}
					else {
						cout << "Lua chon khong hop le. Vui long chon lai.\n";
					}
				} while (true);
				break;
			} while (true);
			break;


		case 2:
			do {
				timKiemTheoMaMH(dsdk, dsmh, dssv);

				char choice;
				do {
					cout << "\nBan co muon tiep tuc khong? (Y/N): ";
					cin >> choice;

					if (choice == 'Y' || choice == 'y') {
						system("cls");
						break; // Quay lại
					}
					else if (choice == 'N' || choice == 'n') {
						system("cls");
						return; // Thoát khỏi hàm
					}
					else {
						cout << "Lua chon khong hop le. Vui long chon lai.\n";
					}
				} while (true);
				break;
			} while (true);
			break;

		case 3:
			do {
				timKiemTheoLop(dsdk, dssv, dsmh);

				char choice;
				do {
					cout << "\nBan co muon tiep tuc khong? (Y/N): ";
					cin >> choice;

					if (choice == 'Y' || choice == 'y') {
						system("cls");
						break; // Quay lại
					}
					else if (choice == 'N' || choice == 'n') {
						system("cls");
						return; // Thoát khỏi hàm
					}
					else {
						cout << "Lua chon khong hop le. Vui long chon lai.\n";
					}
				} while (true);
				break;
			} while (true);
			break;

		case 4:
			do {
				timKiemTheoTC(dsdk, dsmh, dssv);

				char choice;
				do {
					cout << "\nBan co muon tiep tuc khong? (Y/N): ";
					cin >> choice;

					if (choice == 'Y' || choice == 'y') {
						system("cls");
						break; // Quay lại
					}
					else if (choice == 'N' || choice == 'n') {
						system("cls");
						return; // Thoát khỏi hàm
					}
					else {
						cout << "Lua chon khong hop le. Vui long chon lai.\n";
					}
				} while (true);
				break;
			} while (true);
			break;

		default:
			cout << "\nLua chon khong ton tai!!!" << endl;
			continue;
		}
	}while (true);
}

void timKiemTheoMSSV(DanhSachDK dsdk, DanhSachSV dssv, DanhSachMH dsmh)
{
	string mssv;
	do {
		cout << "\nNhap ma sinh vien can tim: ";
		cin >> mssv;
		inHoa(mssv);
		if (!kiemTraHopLeMSSV(mssv)) {
			setTextColor(4);
			cout << "Ma sinh vien khong hop le. Vui long nhap lai!!!\n";
			setTextColor(7);
			continue;
		}
		if (!kiemTraTonTaiMSSV(dssv, mssv)) {
			setTextColor(4);
			cout << "Ma sinh vien khong ton tai trong he thong. Vui long nhap lai!!!\n";
			setTextColor(7);
			continue;
		}
		break; // MSSV hợp lệ và tồn tại
	} while (true);
	// In tiêu đề bảng
	const int widthMSSV = 12;
	const int widthTenSV = 25;
	const int widthMaLop = 10;
	const int widthMaMH = 12;
	const int widthTenMH = 30;
	const int widthTinChi = 12;

	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthTenSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthMaMH, '-') << "+"
		<< string(widthTenMH, '-') << "+"
		<< string(widthTinChi, '-') << "+" << endl;

	cout << "|" << setw(widthMSSV) << left << "MSSV"
		<< "|" << setw(widthTenSV) << left << "Ten SV"
		<< "|" << setw(widthMaLop) << left << "Ma Lop"
		<< "|" << setw(widthMaMH) << left << "Ma MH"
		<< "|" << setw(widthTenMH) << left << "Ten MH"
		<< "|" << setw(widthTinChi) << left << "Tin Chi"
		<< "|" << endl;

	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthTenSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthMaMH, '-') << "+"
		<< string(widthTenMH, '-') << "+"
		<< string(widthTinChi, '-') << "+" << endl;
	// Lặp qua danh sách đăng ký
	bool flag = false;
	for (const auto& dk : dsdk.danhSachDK) {
		if (dk.sinhv.mssv == mssv) {
			// Tìm thông tin sinh viên
			SinhVien sv;
			for (const auto& svTemp : dssv.danhSachSV) {
				if (svTemp.mssv == mssv) {
					sv = svTemp;
					break;
				}
			}
			// Tìm thông tin môn học
			MonHoc mh;
			for (const auto& mhTemp : dsmh.danhSachMH) {
				if (mhTemp.mamh == dk.monh.mamh) {
					mh = mhTemp;
					break;
				}
			}
			// In thông tin trên một dòng
			cout << "|" << setw(widthMSSV) << left << sv.mssv
				<< "|" << setw(widthTenSV) << left << sv.tensv
				<< "|" << setw(widthMaLop) << left << sv.malop
				<< "|" << setw(widthMaMH) << left << mh.mamh
				<< "|" << setw(widthTenMH) << left << mh.tenmh
				<< "|" << setw(widthTinChi) << left << mh.sotinchi
				<< "|" << endl;

			flag = true; // Có dữ liệu hợp lệ
		}
	}
	// In dòng cuối cùng (kết thúc bảng)
	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthTenSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthMaMH, '-') << "+"
		<< string(widthTenMH, '-') << "+"
		<< string(widthTinChi, '-') << "+" << endl;

	if (!flag) {
		setTextColor(12);
		cout << "\nSinh vien nay chua thuc hien dang ki mon." << endl;
		setTextColor(7);
	}
}

void timKiemTheoMaMH(DanhSachDK dsdk, DanhSachMH dsmh, DanhSachSV dssv)
{
	string mamh;

	do {
		cout << "\nNhap ma mon can tim: ";
		cin >> mamh;
		inHoa(mamh);

		if (!kiemTraMaMon(mamh)) {
			setTextColor(4);
			cout << "Ma mon hoc khong hop le. Vui long nhap lai!!!\n";
			setTextColor(7);
			continue;
		}
		if (!kiemTraTonTaiMH(dsmh, mamh)) {
			setTextColor(4);
			cout << "Ma mon hoc khong ton tai trong he thong. Vui long nhap lai!!!\n";
			setTextColor(7);
			continue;
		}
		break; // Mã môn học hợp lệ và tồn tại
	} while (true);

	const int widthMSSV = 12;
	const int widthTenSV = 25;
	const int widthMaLop = 10;
	const int widthMaMH = 12;
	const int widthTenMH = 30;
	const int widthTinChi = 12;

	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthTenSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthMaMH, '-') << "+"
		<< string(widthTenMH, '-') << "+"
		<< string(widthTinChi, '-') << "+" << endl;

	cout << "|" << setw(widthMSSV) << left << "MSSV"
		<< "|" << setw(widthTenSV) << left << "Ten SV"
		<< "|" << setw(widthMaLop) << left << "Ma Lop"
		<< "|" << setw(widthMaMH) << left << "Ma MH"
		<< "|" << setw(widthTenMH) << left << "Ten MH"
		<< "|" << setw(widthTinChi) << left << "Tin Chi"
		<< "|" << endl;

	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthTenSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthMaMH, '-') << "+"
		<< string(widthTenMH, '-') << "+"
		<< string(widthTinChi, '-') << "+" << endl;

	// Lặp qua danh sách đăng ký
	bool flag = false;
	for (const auto& dk : dsdk.danhSachDK) {
		if (dk.monh.mamh == mamh) {
			// Tìm thông tin sinh viên
			SinhVien sv;
			for (const auto& svTemp : dssv.danhSachSV) {
				if (svTemp.mssv == dk.sinhv.mssv) {
					sv = svTemp;
					break;
				}
			}
			// Tìm thông tin môn học
			MonHoc mh;
			for (const auto& mhTemp : dsmh.danhSachMH) {
				if (mhTemp.mamh == mamh) {
					mh = mhTemp;
					break;
				}
			}
			// In thông tin trên một dòng
			cout << "|" << setw(widthMSSV) << left << sv.mssv
				<< "|" << setw(widthTenSV) << left << sv.tensv
				<< "|" << setw(widthMaLop) << left << sv.malop
				<< "|" << setw(widthMaMH) << left << mh.mamh
				<< "|" << setw(widthTenMH) << left << mh.tenmh
				<< "|" << setw(widthTinChi) << left << mh.sotinchi
				<< "|" << endl;

			flag = true; // Có dữ liệu hợp lệ
		}
	}
	// In dòng cuối cùng (kết thúc bảng)
	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthTenSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthMaMH, '-') << "+"
		<< string(widthTenMH, '-') << "+"
		<< string(widthTinChi, '-') << "+" << endl;

	if (!flag)
	{
		setTextColor(12);
		cout << "\nMon hoc nay chua duoc sinh vien nao dang ki.";
		setTextColor(7);
		return;
	}
}

void timKiemTheoLop(DanhSachDK dsdk, DanhSachSV dssv, DanhSachMH dsmh)
{
	string lop;
	do {
		cout << "\nNhap ma lop can tim: ";
		cin >> lop;
		inHoa(lop);

		if (!kiemtraLop(lop)) {
			setTextColor(4);
			cout << "Ma lop khong hop le. Vui long nhap lai!!!\n";
			setTextColor(7);
			continue;
		}
		break;
	} while (true);
	const int widthMSSV = 12;
	const int widthTenSV = 25;
	const int widthMaLop = 10;
	const int widthMaMH = 12;
	const int widthTenMH = 30;
	const int widthTinChi = 12;

	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthTenSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthMaMH, '-') << "+"
		<< string(widthTenMH, '-') << "+"
		<< string(widthTinChi, '-') << "+" << endl;

	cout << "|" << setw(widthMSSV) << left << "MSSV"
		<< "|" << setw(widthTenSV) << left << "Ten SV"
		<< "|" << setw(widthMaLop) << left << "Ma Lop"
		<< "|" << setw(widthMaMH) << left << "Ma MH"
		<< "|" << setw(widthTenMH) << left << "Ten MH"
		<< "|" << setw(widthTinChi) << left << "Tin Chi"
		<< "|" << endl;

	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthTenSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthMaMH, '-') << "+"
		<< string(widthTenMH, '-') << "+"
		<< string(widthTinChi, '-') << "+" << endl;
	// Lặp qua danh sách đăng ký
	bool flag = false;

	for (const auto& dk : dsdk.danhSachDK) {
		bool timDuocLop = false;
		// Tìm thông tin sinh viên
		SinhVien sv;
		for (const auto& svTemp : dssv.danhSachSV) {
			if (dk.sinhv.mssv == svTemp.mssv && svTemp.malop == lop) {
				sv = svTemp;
				timDuocLop = true;
				break;
			}
		}

		if (!timDuocLop)
		{
			continue;
		}
		// Tìm thông tin môn học
		MonHoc mh;
		for (const auto& mhTemp : dsmh.danhSachMH) {
			if (mhTemp.mamh == dk.monh.mamh) {
				mh = mhTemp;
				break;
			}
		}
		// In thông tin trên một dòng
		cout << "|" << setw(widthMSSV) << left << sv.mssv
			<< "|" << setw(widthTenSV) << left << sv.tensv
			<< "|" << setw(widthMaLop) << left << sv.malop
			<< "|" << setw(widthMaMH) << left << mh.mamh
			<< "|" << setw(widthTenMH) << left << mh.tenmh
			<< "|" << setw(widthTinChi) << left << mh.sotinchi
			<< "|" << endl;

		flag = true; // Có dữ liệu hợp lệ

	}
	// In dòng cuối cùng (kết thúc bảng)
	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthTenSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthMaMH, '-') << "+"
		<< string(widthTenMH, '-') << "+"
		<< string(widthTinChi, '-') << "+" << endl;

	if (!flag)
	{
		setTextColor(12);
		cout << "\nLop nay chua co sinh vien nao thuc hien dang ki mon.";
		setTextColor(7);
		return;
	}
}

void timKiemTheoTC(DanhSachDK dsdk, DanhSachMH dsmh, DanhSachSV dssv)
{
	int soChi;

	do {
		cout << "\nNhap so tin chi can tim: ";
		cin >> soChi;
		if (!kiemTraHopLeTC(soChi)) {
			setTextColor(4);
			cout << "So tin chi khong hop le. Vui long nhap lai!!!\n";
			setTextColor(7);
			continue;
		}
		break;
	} while (true);
	const int widthMSSV = 12;
	const int widthTenSV = 25;
	const int widthMaLop = 10;
	const int widthMaMH = 12;
	const int widthTenMH = 30;
	const int widthTinChi = 12;
	// In tiêu đề bảng
	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthTenSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthMaMH, '-') << "+"
		<< string(widthTenMH, '-') << "+"
		<< string(widthTinChi, '-') << "+" << endl;

	cout << "|" << setw(widthMSSV) << left << "MSSV"
		<< "|" << setw(widthTenSV) << left << "Ten SV"
		<< "|" << setw(widthMaLop) << left << "Ma Lop"
		<< "|" << setw(widthMaMH) << left << "Ma MH"
		<< "|" << setw(widthTenMH) << left << "Ten MH"
		<< "|" << setw(widthTinChi) << left << "Tin Chi"
		<< "|" << endl;

	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthTenSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthMaMH, '-') << "+"
		<< string(widthTenMH, '-') << "+"
		<< string(widthTinChi, '-') << "+" << endl;
	// Lặp qua danh sách đăng ký để tìm môn học có số tín chỉ trùng khớp
	bool flag = false;
	for (const auto& dk : dsdk.danhSachDK) {
		// Tìm thông tin môn học từ danh sách môn học
		MonHoc mh;
		bool monHocTimDuoc = false;
		for (const auto& mhTemp : dsmh.danhSachMH) {
			if (dk.monh.mamh == mhTemp.mamh && mhTemp.sotinchi == soChi) {
				mh = mhTemp;
				monHocTimDuoc = true;
				break;
			}
		}

		if (!monHocTimDuoc) {
			continue;
		}
		// Tìm thông tin sinh viên từ danh sách sinh viên
		SinhVien sv;
		bool sinhVienTimDuoc = false;
		for (const auto& svTemp : dssv.danhSachSV) {
			if (dk.sinhv.mssv == svTemp.mssv) {
				sv = svTemp;
				sinhVienTimDuoc = true;
				break;
			}
		}

		if (!sinhVienTimDuoc) {
			continue;
		}
		// In thông tin bản ghi tìm được
		cout << "|" << setw(widthMSSV) << left << sv.mssv
			<< "|" << setw(widthTenSV) << left << sv.tensv
			<< "|" << setw(widthMaLop) << left << sv.malop
			<< "|" << setw(widthMaMH) << left << mh.mamh
			<< "|" << setw(widthTenMH) << left << mh.tenmh
			<< "|" << setw(widthTinChi) << left << mh.sotinchi
			<< "|" << endl;

		flag = true;
	}
	// In dòng cuối cùng (kết thúc bảng)
	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthTenSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthMaMH, '-') << "+"
		<< string(widthTenMH, '-') << "+"
		<< string(widthTinChi, '-') << "+" << endl;

	if (!flag) {
		setTextColor(12);
		cout << "\nMon hoc voi so tin chi nay chua duoc sinh vien nao dang ki.";
		setTextColor(7);
	}
}

void danhSachMonDDKI(DanhSachDK dsdk, DanhSachMH dsmh, DanhSachSV dssv, string maSV)
{
	const int widthMSSV = 12;
	const int widthTenSV = 25;
	const int widthMaLop = 10;
	const int widthMaMH = 12;
	const int widthTenMH = 35;
	const int widthTinChi = 12;

	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthTenSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthMaMH, '-') << "+"
		<< string(widthTenMH, '-') << "+"
		<< string(widthTinChi, '-') << "+" << endl;

	cout << "|" << setw(widthMSSV) << left << "MSSV"
		<< "|" << setw(widthTenSV) << left << "Ten SV"
		<< "|" << setw(widthMaLop) << left << "Ma Lop"
		<< "|" << setw(widthMaMH) << left << "Ma MH"
		<< "|" << setw(widthTenMH) << left << "Ten MH"
		<< "|" << setw(widthTinChi) << left << "Tin Chi"
		<< "|" << endl;

	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthTenSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthMaMH, '-') << "+"
		<< string(widthTenMH, '-') << "+"
		<< string(widthTinChi, '-') << "+" << endl;
	// Lặp qua danh sách đăng ký
	for (const auto& dk : dsdk.danhSachDK) {
		if (dk.sinhv.mssv == maSV) {
			// Tìm thông tin sinh viên
			SinhVien sv;
			for (const auto& svTemp : dssv.danhSachSV) {
				if (svTemp.mssv == maSV) {
					sv = svTemp;
					break;
				}
			}
			// Tìm thông tin môn học
			MonHoc mh;
			for (const auto& mhTemp : dsmh.danhSachMH) {
				if (mhTemp.mamh == dk.monh.mamh) {
					mh = mhTemp;
					break;
				}
			}
			// In thông tin trên một dòng
			cout << "|" << setw(widthMSSV) << left << sv.mssv
				<< "|" << setw(widthTenSV) << left << sv.tensv
				<< "|" << setw(widthMaLop) << left << sv.malop
				<< "|" << setw(widthMaMH) << left << mh.mamh
				<< "|" << setw(widthTenMH) << left << mh.tenmh
				<< "|" << setw(widthTinChi) << left << mh.sotinchi
				<< "|" << endl;
		}
	}
	// In dòng cuối cùng (kết thúc bảng)
	cout << "+" << string(widthMSSV, '-') << "+"
		<< string(widthTenSV, '-') << "+"
		<< string(widthMaLop, '-') << "+"
		<< string(widthMaMH, '-') << "+"
		<< string(widthTenMH, '-') << "+"
		<< string(widthTinChi, '-') << "+" << endl;
}

void xuatDanhSachMHChuaDKi(DanhSachDK dsdk, DanhSachMH dsmh, string maSV)
{
	const int widthMaMH = 10;
	const int widthTinChi = 15;
	const int widthTenMH = 35;

	// In tiêu đề
	cout << "+" << string(widthMaMH, '-') << "+"
		<< string(widthTinChi, '-') << "+"
		<< string(widthTenMH, '-') << "+" << endl;

	cout << "|" << setw(widthMaMH) << left << " Ma MH"
		<< "|" << setw(widthTinChi) << left << " So Tin Chi"
		<< "|" << setw(widthTenMH) << left << " Ten Mon Hoc"
		<< "|" << endl;

	cout << "+" << string(widthMaMH, '-') << "+"
		<< string(widthTinChi, '-') << "+"
		<< string(widthTenMH, '-') << "+" << endl;

	// In từng môn học
	for (const auto& mh : dsmh.danhSachMH) {
		bool daDangKy = false;

		for (const auto& dk : dsdk.danhSachDK) {
			if (dk.sinhv.mssv == maSV && dk.monh.mamh == mh.mamh) {
				daDangKy = true;
				break;
			}
		}

		if (!daDangKy) {
			// In môn học chưa được đăng ký
			cout << "|" << setw(widthMaMH) << left << mh.mamh
				<< "|" << setw(widthTinChi) << left << mh.sotinchi
				<< "|" << setw(widthTenMH) << left << mh.tenmh
				<< "|" << endl;
		}
	}


	// In đường kết thúc bảng
	cout << "+" << string(widthMaMH, '-') << "+"
		<< string(widthTinChi, '-') << "+"
		<< string(widthTenMH, '-') << "+" << endl;
}
