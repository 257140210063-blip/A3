#include <iostream>
#include <string>
#include <limits>
#include <cctype>
#include "NhaHang.h"

// ==================== CÁC HÀM KIỂM TRA DỮ LIỆU NHẬP (MỤC 3.5) ====================

std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

int nhapSoNguyen(const std::string& thongBao, int minVal, int maxVal) {
    while (true) {
        std::cout << thongBao;
        std::string input;
        std::getline(std::cin, input);
        input = trim(input);

        if (input.empty()) {
            std::cout << "Loi nhap lieu: Khong duoc de trong! Vui long nhap lai.\n";
            continue;
        }

        try {
            size_t pos = 0;
            int val = std::stoi(input, &pos);
            if (pos != input.length()) {
                std::cout << "Loi nhap lieu: Vui long chi nhap so nguyen hop le!\n";
                continue;
            }
            if (val < minVal || val > maxVal) {
                std::cout << "Loi nhap lieu: Gia tri phai nam trong khoang ["
                          << minVal << " - " << maxVal << "]!\n";
                continue;
            }
            return val;
        } catch (...) {
            std::cout << "Loi nhap lieu: Du lieu nhap khong phai so nguyen!\n";
        }
    }
}

double nhapSoThuc(const std::string& thongBao, double minVal, double maxVal) {
    while (true) {
        std::cout << thongBao;
        std::string input;
        std::getline(std::cin, input);
        input = trim(input);

        if (input.empty()) {
            std::cout << "Loi nhap lieu: Khong duoc de trong! Vui long nhap lai.\n";
            continue;
        }

        try {
            size_t pos = 0;
            double val = std::stod(input, &pos);
            if (pos != input.length()) {
                std::cout << "Loi nhap lieu: Vui long chi nhap so hop le!\n";
                continue;
            }
            if (val < minVal || val > maxVal) {
                std::cout << "Loi nhap lieu: Gia tri phai nam trong khoang ["
                          << minVal << " - " << maxVal << "]!\n";
                continue;
            }
            return val;
        } catch (...) {
            std::cout << "Loi nhap lieu: Du lieu nhap khong phai so!\n";
        }
    }
}

std::string nhapChuoiKhongRong(const std::string& thongBao) {
    while (true) {
        std::cout << thongBao;
        std::string input;
        std::getline(std::cin, input);
        input = trim(input);
        if (input.empty()) {
            std::cout << "Loi nhap lieu: Khong duoc de trong! Vui long nhap lai.\n";
            continue;
        }
        return input;
    }
}

// ==================== CÁC HÀM CHỨC NĂNG MENU ====================

void chucNangMoBanVaGoiMon(NhaHang& nh) {
    int soBan = nhapSoNguyen("Nhap so ban can mo / goi mon (1 - 10): ", 1, 10);
    if (nh.moBanVaTaoDon(soBan) == nullptr) return;

    nh.hienThiThucDon();
    while (true) {
        std::string maMon = nhapChuoiKhongRong("Nhap ma mon can them (hoac nhap '0' de dung goi): ");
        if (maMon == "0") break;
        // Chuyển chữ thường sang chữ hoa để tiện nhập (ví dụ m01 -> M01)
        for (char& c : maMon) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        nh.goiThemMonChoBan(soBan, maMon);
    }
}

void chucNangHuyMon(NhaHang& nh) {
    int soBan = nhapSoNguyen("Nhap so ban can huy mon (1 - 10): ", 1, 10);
    std::string maMon = nhapChuoiKhongRong("Nhap ma mon can huy (vi du M01): ");
    for (char& c : maMon) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));

    if (nh.huyMonChoBan(soBan, maMon)) {
        std::cout << "Da huy thanh cong mon " << maMon << " tai ban " << soBan << ".\n";
    }
}

void chucNangCapNhatTrangThaiBep(NhaHang& nh) {
    int soBan = nhapSoNguyen("Nhap so ban can cap nhat trang thai mon (1 - 10): ", 1, 10);
    std::string maMon = nhapChuoiKhongRong("Nhap ma mon (vi du M01): ");
    for (char& c : maMon) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));

    std::cout << "Chon trang thai moi:\n"
              << "  1. Dang nau (DANG_NAU)\n"
              << "  2. Da xong  (DA_XONG)\n";
    int chon = nhapSoNguyen("Lua chon (1 - 2): ", 1, 2);

    TrangThaiMon tt = (chon == 1) ? TrangThaiMon::DANG_NAU : TrangThaiMon::DA_XONG;
    nh.capNhatTrangThaiMon(soBan, maMon, tt);
}

void chucNangThanhToan(NhaHang& nh) {
    int soBan = nhapSoNguyen("Nhap so ban can thanh toan (1 - 10): ", 1, 10);
    double km = nhapSoThuc("Nhap phan tram khuyen mai (0 - 100%): ", 0.0, 100.0);
    nh.thanhToanBan(soBan, km);
}

void hienThiMenu() {
    std::cout << "\n================ HE THONG QUAN LY NHA HANG & BEP ================\n"
              << "1. Xem thuc don nha hang\n"
              << "2. Xem trang thai danh sach ban an\n"
              << "3. Mo ban va goi mon (tu dong bao bep)\n"
              << "4. Huy mon da goi\n"
              << "5. Cap nhat trang thai che bien tai bep\n"
              << "6. Thanh toan va xuat hoa don\n"
              << "7. Xem bao cao doanh thu\n"
              << "0. Thoat chuong trinh\n"
              << "=================================================================\n";
}

// ==================== HÀM MAIN ĐIỀU KHIỂN ====================

int main() {
    NhaHang nhaHang("NHA HANG HPU2", 10);
    int luaChon = -1;

    do {
        hienThiMenu();
        luaChon = nhapSoNguyen("Nhap lua chon cua ban (0 - 7): ", 0, 7);

        switch (luaChon) {
            case 1:
                nhaHang.hienThiThucDon();
                break;
            case 2:
                nhaHang.hienThiTrangThaiBan();
                break;
            case 3:
                chucNangMoBanVaGoiMon(nhaHang);
                break;
            case 4:
                chucNangHuyMon(nhaHang);
                break;
            case 5:
                chucNangCapNhatTrangThaiBep(nhaHang);
                break;
            case 6:
                chucNangThanhToan(nhaHang);
                break;
            case 7:
                nhaHang.hienThiDoanhThu();
                break;
            case 0:
                std::cout << "Cam on da su dung he thong. Hen gap lai!\n";
                break;
        }
    } while (luaChon != 0);

    return 0;
}
