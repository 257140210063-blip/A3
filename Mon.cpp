#include "Mon.h"
#include <iomanip>

// ==================== LỚP CƠ SỞ MON ====================
Mon::Mon(const std::string& ma, const std::string& ten, double gia)
    : maMon(ma), tenMon(ten), donGia(gia), trangThai(TrangThaiMon::CHO_CHE_BIEN) {}

std::string Mon::getMaMon() const {
    return maMon;
}

std::string Mon::getTenMon() const {
    return tenMon;
}

double Mon::getDonGia() const {
    return donGia;
}

TrangThaiMon Mon::getTrangThai() const {
    return trangThai;
}

std::string Mon::getTenTrangThai() const {
    switch (trangThai) {
        case TrangThaiMon::CHO_CHE_BIEN: return "Chờ chế biến";
        case TrangThaiMon::DANG_NAU:     return "Đang nấu";
        case TrangThaiMon::DA_XONG:      return "Đã xong";
        case TrangThaiMon::DA_HUY:       return "Đã hủy";
        default:                         return "Không xác định";
    }
}

void Mon::setTrangThai(TrangThaiMon tt) {
    trangThai = tt;
}

void Mon::hienThiThongTin() const {
    std::cout << std::left << std::setw(8) << maMon
              << std::setw(24) << tenMon
              << std::setw(14) << getLoaiMon()
              << std::right << std::setw(12) << std::fixed << std::setprecision(0) << donGia << " VND"
              << "  [" << getTenTrangThai() << "]\n";
}

// ==================== LỚP MONAN ====================
int MonAn::thoiGianChuanBi() const {
    return 10;
}

std::string MonAn::phuTrach() const {
    return "BepNong";
}

std::string MonAn::getLoaiMon() const {
    return "MonAn";
}

// ==================== LỚP MONNUONG ====================
int MonNuong::thoiGianChuanBi() const {
    return 15;
}

std::string MonNuong::getLoaiMon() const {
    return "MonNuong";
}

// ==================== LỚP MONNUONGBBQ ====================
int MonNuongBBQ::thoiGianChuanBi() const {
    return 20;
}

std::string MonNuongBBQ::getLoaiMon() const {
    return "MonNuongBBQ";
}

// ==================== LỚP DOUONG ====================
int DoUong::thoiGianChuanBi() const {
    return 5;
}

std::string DoUong::phuTrach() const {
    return "QuayBar";
}

std::string DoUong::getLoaiMon() const {
    return "DoUong";
}
