#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

class Manager;
void handleMenu(Manager* mgr, string title);
void runSystem();

int main() {
    runSystem();
    return 0;
}

struct Classroom {
    string maLop, tenLop, chuyenNganh, phanLoai;
};

struct Student {
    string maSV, tenSV, ngaySinh, email, sdt;
};

class Manager {
public:
    virtual void hienThi() = 0;
    virtual void themMoi() = 0;
    virtual void xoa() = 0;
    virtual void capNhat() = 0;
    virtual ~Manager() {}
};

class ClassroomManager : public Manager {
private:
    vector<Classroom> ds;
public:
    void hienThi() override {
        cout << "\n--- DS LOP HOC ---\n";
        cout << left << setw(10) << "Ma" << setw(15) << "Ten" << setw(15) << "Nganh" << "Loai" << endl;
        for (int i = 0; i < ds.size(); i++) {
            Classroom x = ds[i];
            cout << left << setw(10) << x.maLop << setw(15) << x.tenLop << setw(15) << x.chuyenNganh << x.phanLoai << endl;
        }
    }

    void themMoi() override {
        Classroom x;
        cout << "Ma lop: "; 
		cin >> x.maLop; 
		cin.ignore();
        cout << "Ten lop: "; 
		getline(cin, x.tenLop);
        cout << "Chuyen nganh: "; 
		getline(cin, x.chuyenNganh);
        cout << "Phan loai: "; 
		getline(cin, x.phanLoai);
        ds.push_back(x);
    }

    void xoa() override {
        string ma; cout << "Ma lop can xoa: "; 
		cin >> ma;
        for (int i = 0; i < (int)ds.size(); i++) {
            if (ds[i].maLop == ma) { 
			ds.erase(ds.begin() + i); 
			cout << "Da xoa!\n"; 
			return; 
			}
        }
        cout << "Khong tim thay!\n";
    }

    void capNhat() override {
        string ma; cout << "Ma lop can sua: "; cin >> ma;
        for (int i = 0; i < (int)ds.size(); i++) {
            if (ds[i].maLop == ma) { 
                cin.ignore(); 
                cout << "Ten moi: "; 
				getline(cin, ds[i].tenLop); 
                cout << "Xong!\n"; 
				return; 
            }
        }
        cout << "Khong tim thay!\n";
    }
};

class StudentManager : public Manager {
private:
    vector<Student> ds;
public:
    void hienThi() override {
        cout << "\n--- DS SINH VIEN ---\n";
        cout << left << setw(10) << "Ma" << setw(20) << "Ten" << "Email" << endl;
        for (int i = 0; i < ds.size(); i++) {
            Student x = ds[i];
            cout << left << setw(10) << x.maSV << setw(20) << x.tenSV << x.email << endl;
        }
    }

    void themMoi() override {
        Student x;
        cout << "Ma SV: "; 
		cin >> x.maSV; 
		cin.ignore();
        cout << "Ten SV: "; 
		getline(cin, x.tenSV);
        cout << "Email: "; 
		cin >> x.email;
        ds.push_back(x);
    }

    void xoa() override {
        string ma; 
		cout << "Ma SV can xoa: "; 
		cin >> ma;
        for (int i = 0; i < (int)ds.size(); i++) {
            if (ds[i].maSV == ma) { 
			ds.erase(ds.begin() + i); 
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
        for (int i = 0; i < (int)ds.size(); i++) {
            if (ds[i].maSV == ma) { 
                cin.ignore(); 
                cout << "Ten moi: "; 
				getline(cin, ds[i].tenSV); 
                cout << "Xong!\n"; 
				return; 
            }
        }
        cout << "Khong tim thay!\n";
    }
};

void handleMenu(Manager* mgr, string title) {
    int choice;
    do {
        cout << "\n--- " << title << " ---\n";
        cout << "1. Hien thi\n2. Them moi\n3. Xoa\n4. Cap nhat\n0. Quay lai\nChon: ";
        cin >> choice;
        switch (choice) {
            case 1: 
			mgr->hienThi(); 
			break;
            case 2: 
			mgr->themMoi(); 
			break;
            case 3: 
			mgr->xoa(); 
			break;
            case 4: 
			mgr->capNhat(); 
			break;
        }
    } while (choice != 0);
}

void runSystem() {
    ClassroomManager* cMgr = new ClassroomManager();
    StudentManager* sMgr = new StudentManager();
    int choice;
    do {
        cout << "\n========== RIKKEI EDU ==========\n";
        cout << "1. Quan ly lop hoc\n2. Quan ly sinh vien\n0. Thoat\nChon: ";
        cin >> choice;
        if (choice == 1) handleMenu(cMgr, "MENU LOP HOC");
        else if (choice == 2) handleMenu(sMgr, "MENU SINH VIEN");
    } while (choice != 0);
    delete cMgr; delete sMgr;
}
