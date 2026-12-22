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
    std::cout << "\n[" << tenTram << "] Nhận cập nhật từ đơn " << don.getMaDon()
              << " (Bàn " << don.getSoBan() << "):\n";

    bool coMon = false;

    for (const auto& mon : don.getDanhSachMon()) {
        if (mon->phuTrach() == boPhanPhuTrach &&
            mon->getTrangThai() != TrangThaiMon::DA_HUY) {

            std::cout << "   -> Bếp nóng xử lý: " << mon->getTenMon()
                      << " | Thời gian: " << mon->thoiGianChuanBi() << " phút"
                      << " | Trạng thái: " << mon->getTenTrangThai() << "\n";

            coMon = true;
        }
    }

    if (!coMon) {
        std::cout << "   -> Không có món nào thuộc Bếp nóng trong đơn này.\n";
    }
}

// ==================== LỚP QUAYBAR ====================
QuayBar::QuayBar(const std::string& tenTram)
    : TramBep(tenTram, "QuayBar") {}

void QuayBar::capNhat(const DonGoi& don) {
    std::cout << "\n[" << tenTram << "] Nhận cập nhật từ đơn " << don.getMaDon()
              << " (Bàn " << don.getSoBan() << "):\n";

    bool coMon = false;

    for (const auto& mon : don.getDanhSachMon()) {
        if (mon->phuTrach() == boPhanPhuTrach &&
            mon->getTrangThai() != TrangThaiMon::DA_HUY) {

            std::cout << "   -> Quầy bar pha chế: " << mon->getTenMon()
                      << " | Thời gian: " << mon->thoiGianChuanBi() << " phút"
                      << " | Trạng thái: " << mon->getTenTrangThai() << "\n";

            coMon = true;
        }
    }

    if (!coMon) {
        std::cout << "   -> Không có đồ uống nào trong đơn này.\n";
    }
}
