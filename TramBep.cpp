#include "TramBep.h"
#include "DonGoi.h"
#include <iostream>
// ==================== LỚP CƠ SỞ TRAMBEP ====================
TramBep::TramBep(const std::string& tenTram, const std::string& boPhan)
    : tenTram(tenTram), boPhanPhuTrach(boPhan) {}
std::string TramBep::getTenTram() const {
    return tenTram;
}
std::string TramBep::getBoPhanPhuTrach() const {
    return boPhanPhuTrach;
}
// ==================== LỚP BEPNONG ====================
BepNong::BepNong(const std::string& tenTram)
    : TramBep(tenTram, "BepNong") {}
void BepNong::capNhat(const DonGoi& don) {
    std::cout << "\n[" << tenTram << "] Nhan cap nhat tu Don " << don.getMaDon()
              << " (Ban " << don.getSoBan() << "):\n";
    bool coMon = false;
    for (const auto& mon : don.getDanhSachMon()) {
        if (mon->phuTrach() == boPhanPhuTrach && mon->getTrangThai() != TrangThaiMon::DA_HUY) {
            std::cout << "   -> Bep nong xu ly: " << mon->getTenMon()
                      << " | Thoi gian: " << mon->thoiGianChuanBi() << " phut"
                      << " | Trang thai: " << mon->getTenTrangThai() << "\n";
            coMon = true;
        }
    }
    if (!coMon) {
        std::cout << "   -> Khong co mon nao thuoc Bep Nong trong don nay.\n";
    }
}
// ==================== LỚP QUAYBAR ====================
QuayBar::QuayBar(const std::string& tenTram)
    : TramBep(tenTram, "QuayBar") {}
void QuayBar::capNhat(const DonGoi& don) {
    std::cout << "\n[" << tenTram << "] Nhan cap nhat tu Don " << don.getMaDon()
              << " (Ban " << don.getSoBan() << "):\n";
    bool coMon = false;
    for (const auto& mon : don.getDanhSachMon()) {
        if (mon->phuTrach() == boPhanPhuTrach && mon->getTrangThai() != TrangThaiMon::DA_HUY) {
            std::cout << "   -> Quay bar pha che: " << mon->getTenMon()
                      << " | Thoi gian: " << mon->thoiGianChuanBi() << " phut"
                      << " | Trang thai: " << mon->getTenTrangThai() << "\n";
            coMon = true;
        }
    }
    if (!coMon) {
        std::cout << "   -> Khong co do uong nao trong don nay.\n";
    }
}
