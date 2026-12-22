#include "NhaHang.h"
#include <iostream>
#include <iomanip>
// ==================== Lá»P BANAN ====================
BanAn::BanAn(int soBan) : soBan(soBan), coKhach(false), donHienTai(nullptr) {}
int BanAn::getSoBan() const { return soBan; }
bool BanAn::isCoKhach() const { return coKhach; }
std::shared_ptr<DonGoi> BanAn::getDonHienTai() const { return donHienTai; }
void BanAn::moBan(std::shared_ptr<DonGoi> donMoi) {
    donHienTai = donMoi;
    coKhach = true;
}
void BanAn::dongBan() {
    donHienTai = nullptr;
    coKhach = false;
}
// ==================== Lá»P NHAHANG ====================
NhaHang::NhaHang(const std::string& tenNhaHang, int soLuongBan)
    : tenNhaHang(tenNhaHang), bepNong("Tram Bep Nong"), quayBar("Quay Pha Che"), demMaDon(1) {
    for (int i = 1; i <= soLuongBan; ++i) {
        danhSachBan.emplace_back(i);
    }
    khoiTaoThucDonMau();
}
void NhaHang::khoiTaoThucDonMau() {
    thucDon = {
        {"M01", "MonAn",       "Com chien duong chau",   80000},
        {"M02", "MonAn",       "Pho bo tai lan",         65000},
        {"M03", "MonNuong",    "Ga nuong mat ong",      180000},
        {"M04", "MonNuongBBQ", "Suon nuong tang BBQ",   250000},
        {"M05", "MonNuongBBQ", "Ba chi bo My nuong",    220000},
        {"M06", "DoUong",      "Tra dao cam sa",         45000},
        {"M07", "DoUong",      "Nuoc ep dua hau",        40000}
    };
}
void NhaHang::hienThiThucDon() const {
    std::cout << "\n================ THUC DON " << tenNhaHang << " ================\n";
    std::cout << std::left << std::setw(8) << "Ma"
              << std::setw(26) << "Ten mon"
              << std::setw(15) << "Phan loai"
              << std::right << std::setw(15) << "Don gia (VND)" << "\n";
    std::cout << "----------------------------------------------------------------\n";
    for (const auto& item : thucDon) {
        std::cout << std::left << std::setw(8) << item.maMon
                  << std::setw(26) << item.tenMon
                  << std::setw(15) << item.loaiMon
                  << std::right << std::setw(15) << std::fixed << std::setprecision(0) << item.donGia << "\n";
    }
    std::cout << "================================================================\n";
}
void NhaHang::hienThiTrangThaiBan() const {
    std::cout << "\n--- TRANG THAI DANH SACH BAN AN ---\n";
    for (const auto& ban : danhSachBan) {
        std::cout << "Ban " << std::setw(2) << ban.getSoBan() << ": "
                  << (ban.isCoKhach() ? "Dang phuc vu (" + ban.getDonHienTai()->getMaDon() + ")" : "Trong")
                  << "\n";
    }
}
BanAn* NhaHang::timBan(int soBan) {
    for (auto& ban : danhSachBan) {
        if (ban.getSoBan() == soBan) {
            return &ban;
        }
    }
    return nullptr;
}
const MucThucDon* NhaHang::timMonTrongThucDon(const std::string& maMon) const {
    for (const auto& item : thucDon) {
        if (item.maMon == maMon) {
            return &item;
        }
    }
    return nullptr;
}
std::shared_ptr<DonGoi> NhaHang::moBanVaTaoDon(int soBan) {
    BanAn* ban = timBan(soBan);
    if (ban == nullptr) {
        std::cout << "Loi nghiep vu: So ban " << soBan << " khong ton tai!\n";
        return nullptr;
    }
    if (ban->isCoKhach()) {
        std::cout << "Thong bao: Ban " << soBan << " dang co khach, tiep tuc su dung don "
                  << ban->getDonHienTai()->getMaDon() << ".\n";
        return ban->getDonHienTai();
    }
    std::string maDon = "DH" + std::to_string(100 + demMaDon++);
    auto donMoi = std::make_shared<DonGoi>(maDon, soBan);
    donMoi->dangKy(&bepNong);
    donMoi->dangKy(&quayBar);
    ban->moBan(donMoi);
    std::cout << "Mo ban " << soBan << " thanh cong! Ma don moi: " << maDon << "\n";
    return donMoi;
}
bool NhaHang::goiThemMonChoBan(int soBan, const std::string& maMon) {
    BanAn* ban = timBan(soBan);
    if (ban == nullptr || !ban->isCoKhach()) {
        std::cout << "Loi nghiep vu: Ban " << soBan << " chua mo don!\n";
        return false;
    }
    const MucThucDon* muc = timMonTrongThucDon(maMon);
    if (muc == nullptr) {
        std::cout << "Loi nghiep vu: Ma mon " << maMon << " khong co trong thuc don!\n";
        return false;
    }
    auto monMoi = MonFactory::taoMon(muc->loaiMon, muc->maMon, muc->tenMon, muc->donGia);
    ban->getDonHienTai()->themMon(monMoi);
    return true;
}
bool NhaHang::huyMonChoBan(int soBan, const std::string& maMon) {
    BanAn* ban = timBan(soBan);
    if (ban == nullptr || !ban->isCoKhach()) {
        std::cout << "Loi nghiep vu: Ban " << soBan << " chua mo don!\n";
        return false;
    }
    return ban->getDonHienTai()->huyMon(maMon);
}
bool NhaHang::capNhatTrangThaiMon(int soBan, const std::string& maMon, TrangThaiMon trangThaiMoi) {
    BanAn* ban = timBan(soBan);
    if (ban == nullptr || !ban->isCoKhach()) {
        std::cout << "Loi nghiep vu: Ban " << soBan << " chua mo don!\n";
        return false;
    }
    for (const auto& mon : ban->getDonHienTai()->getDanhSachMon()) {
        if (mon->getMaMon() == maMon) {
            mon->setTrangThai(trangThaiMoi);
            std::cout << "Da cap nhat trang thai mon " << mon->getTenMon()
                      << " -> " << mon->getTenTrangThai() << "\n";
            return true;
        }
    }
    std::cout << "Loi nghiep vu: Khong tim thay ma mon " << maMon << " tai ban " << soBan << "!\n";
    return false;
}
bool NhaHang::thanhToanBan(int soBan, double phanTramKhuyenMai) {
    BanAn* ban = timBan(soBan);
    if (ban == nullptr || !ban->isCoKhach()) {
        std::cout << "Loi nghiep vu: Ban " << soBan << " khong co don can thanh toan!\n";
        return false;
    }
    auto don = ban->getDonHienTai();
    don->apDungKhuyenMai(phanTramKhuyenMai);
    don->xuatHoaDon();
    don->xacNhanThanhToan();
    lichSuDon.push_back(don);
    ban->dongBan();
    std::cout << "Thanh toan hoan tat! Ban " << soBan << " da san sang don khach moi.\n";
    return true;
}
void NhaHang::hienThiDoanhThu() const {
double tongDoanhThu = 0.0;
    std::cout << "\n================ BAO CAO DOANH THU ================\n";
    std::cout << "So luong don da thanh toan: " << lichSuDon.size() << "\n";
    for (const auto& don : lichSuDon) {
        double tienDon = don->tinhTongThanhToan();
        tongDoanhThu += tienDon;
        std::cout << " - Don " << don->getMaDon() << " (Ban " << don->getSoBan() << "): "
                  << std::fixed << std::setprecision(0) << tienDon << " VND\n";
    }
    std::cout << "---------------------------------------------------\n";
    std::cout << "TONG DOANH THU: " << std::fixed << std::setprecision(0) << tongDoanhThu << " VND\n";
    std::cout << "===================================================\n";
}
