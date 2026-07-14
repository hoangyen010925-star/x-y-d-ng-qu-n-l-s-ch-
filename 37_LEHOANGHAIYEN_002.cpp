#include <iostream>
#include <iomanip>
#include <string.h>
using namespace std;

class NGUOI {
protected:
    char manv[5];
    char hoten[30];
    float luong;

public:
    static int ts;

    NGUOI() {
        ts++;
        luong = 0;
    }

    void nhaphoso() {
        cout << "Nhap ma nv: ";
        cin >> manv;
        cout << "Nhap ho ten: ";
        cin.ignore();
        cin.getline(hoten, 30);
    }

    float getLuong() {
        return luong;
    }

    friend bool operator>(NGUOI a, NGUOI b) {
        return a.luong > b.luong;
    }

    void in() {
        cout << setw(10) << manv
             << setw(20) << hoten
             << setw(10) << luong << endl;
    }
};

int NGUOI::ts = 0;

class HanhChinh : virtual public NGUOI {
protected:
    float hsl, lcb, phucap;

public:
    void nhaphanhchinh() {
        cout << "Nhap he so luong: ";
        cin >> hsl;
        cout << "Nhap luong co ban: ";
        cin >> lcb;
        cout << "Nhap phu cap: ";
        cin >> phucap;
        luong = hsl * lcb + phucap;
    }
};

class SanXuat : virtual public NGUOI {
protected:
    int soca;
    float tiencong, sanpham, phucap;

public:
    void nhapsanxuat() {
        cout << "Nhap so ca: ";
        cin >> soca;
        cout << "Nhap tien cong: ";
        cin >> tiencong;
        cout << "Nhap so san pham: ";
        cin >> sanpham;
        cout << "Nhap phu cap: ";
        cin >> phucap;
        luong = soca * tiencong + sanpham * 10 + phucap;
    }
};

class NHANVIEN : public HanhChinh, public SanXuat {
public:
    void nhap() {
        nhaphoso();
        if (manv[0] == 'a')
            nhaphanhchinh();
        else
            nhapsanxuat();
    }
};

void sapxep(NHANVIEN *ds, int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (ds[j] > ds[i])
                swap(ds[i], ds[j]);
}

float tinhLuongTrungBinh(NHANVIEN *ds, int n) {
    float tong = 0;
    for (int i = 0; i < n; i++)
        tong += ds[i].getLuong();
    return tong / n;
}

int main() {
    int n;
    cout << "Nhap so nhan vien: ";
    cin >> n;

    NHANVIEN *dsnv = new NHANVIEN[n];

    for (int i = 0; i < n; i++) {
        cout << "\nNhan vien " << i + 1 << endl;
        dsnv[i].nhap();
    }

    sapxep(dsnv, n);

    cout << "\nDanh sach sau sap xep:\n";
    for (int i = 0; i < n; i++)
        dsnv[i].in();

    cout << "\nLuong trung binh: "
         << tinhLuongTrungBinh(dsnv, n) << endl;

    cout << "Tong so nguoi: " << NGUOI::ts << endl;

    delete[] dsnv;
    return 0;
}
