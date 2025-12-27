#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

class BaseManager;
void xuLyMenu(BaseManager* quanLy, string tieuDe);
void chayHeThong();

int main() {
    chayHeThong();
    return 0;
}

struct LopHoc {
    string maLop, tenLop, chuyenNganh, phanLoai;
};

struct SinhVien {
    string maSV, tenSV, ngaySinh, email, sdt;
};

class BaseManager {
public:
    virtual void hienThi() = 0;
    virtual void themMoi() = 0;
    virtual void xoa() = 0;
    virtual void capNhat() = 0;
    virtual ~BaseManager() {}
};

class QuanLyLopHoc : public BaseManager {
private:
    vector<LopHoc> danhSach;
public:
    void hienThi() override {
        cout << "\n--- DS LOP HOC ---\n";
        cout << left << setw(10) << "Ma" << setw(15) << "Ten"
             << setw(15) << "Nganh" << "Loai" << endl;
        for (int i = 0; i < danhSach.size(); i++) {
            LopHoc item = danhSach[i];
            cout << left << setw(10) << item.maLop
                 << setw(15) << item.tenLop
                 << setw(15) << item.chuyenNganh
                 << item.phanLoai << endl;
        }
    }

    void themMoi() override {
        LopHoc item;
        cout << "Ma lop: ";
        cin >> item.maLop;
        cin.ignore();
        cout << "Ten lop: ";
        getline(cin, item.tenLop);
        cout << "Chuyen nganh: ";
        getline(cin, item.chuyenNganh);
        cout << "Phan loai: ";
        getline(cin, item.phanLoai);
        danhSach.push_back(item);
    }

    void xoa() override {
        string ma;
        cout << "Ma lop can xoa: ";
        cin >> ma;
        for (int i = 0; i < danhSach.size(); i++) {
            if (danhSach[i].maLop == ma) {
                danhSach.erase(danhSach.begin() + i);
                cout << "Da xoa!\n";
                return;
            }
        }
        cout << "Khong tim thay!\n";
    }

    void capNhat() override {
        string ma;
        cout << "Ma lop can sua: ";
        cin >> ma;
        for (int i = 0; i < danhSach.size(); i++) {
            if (danhSach[i].maLop == ma) {
                cin.ignore();
                cout << "Ten moi: ";
                getline(cin, danhSach[i].tenLop);
                cout << "Xong!\n";
                return;
            }
        }
        cout << "Khong tim thay!\n";
    }
};

class QuanLySinhVien : public BaseManager {
private:
    vector<SinhVien> danhSach;
public:
    void hienThi() override {
        cout << "\n--- DS SINH VIEN ---\n";
        cout << left << setw(10) << "Ma"
             << setw(20) << "Ten" << "Email" << endl;
        for (int i = 0; i < danhSach.size(); i++) {
            SinhVien item = danhSach[i];
            cout << left << setw(10) << item.maSV
                 << setw(20) << item.tenSV
                 << item.email << endl;
        }
    }

    void themMoi() override {
        SinhVien item;
        cout << "Ma SV: ";
        cin >> item.maSV;
        cin.ignore();
        cout << "Ten SV: ";
        getline(cin, item.tenSV);
        cout << "Email: ";
        cin >> item.email;
        danhSach.push_back(item);
    }

    void xoa() override {
        string ma;
        cout << "Ma SV can xoa: ";
        cin >> ma;
        for (int i = 0; i < danhSach.size(); i++) {
            if (danhSach[i].maSV == ma) {
                danhSach.erase(danhSach.begin() + i);
                cout << "Da xoa!\n";
                return;
            }
        }
        cout << "Khong tim thay!\n";
    }

    void capNhat() override {
        string ma;
        cout << "Ma SV can sua: ";
        cin >> ma;
        for (int i = 0; i < danhSach.size(); i++) {
            if (danhSach[i].maSV == ma) {
                cin.ignore();
                cout << "Ten moi: ";
                getline(cin, danhSach[i].tenSV);
                cout << "Xong!\n";
                return;
            }
        }
        cout << "Khong tim thay!\n";
    }
};

void xuLyMenu(BaseManager* quanLy, string tieuDe) {
    int luaChon;
    do {
        cout << "\n--- " << tieuDe << " ---\n";
        cout << "1. Hien thi\n2. Them moi\n3. Xoa\n4. Cap nhat\n0. Quay lai\nChon: ";
        cin >> luaChon;
        switch (luaChon) {
            case 1: quanLy->hienThi(); break;
            case 2: quanLy->themMoi(); break;
            case 3: quanLy->xoa(); break;
            case 4: quanLy->capNhat(); break;
        }
    } while (luaChon != 0);
}

void chayHeThong() {
    QuanLyLopHoc* qlLop = new QuanLyLopHoc();
    QuanLySinhVien* qlSV = new QuanLySinhVien();
    int luaChon;
    do {
        cout << "\n========== RIKKEI EDU ==========\n";
        cout << "1. Quan ly lop hoc\n2. Quan ly sinh vien\n0. Thoat\nChon: ";
        cin >> luaChon;
        if (luaChon == 1) xuLyMenu(qlLop, "MENU LOP HOC");
        else if (luaChon == 2) xuLyMenu(qlSV, "MENU SINH VIEN");
    } while (luaChon != 0);
    delete qlLop;
    delete qlSV;
}
