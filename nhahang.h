#ifndef NHAHANG_H
#define NHAHANG_H
#include <string>
#include <vector>
#include <memory>
#include "Mon.h"
#include "MonFactory.h"
#include "TramBep.h"
#include "DonGoi.h"
struct MucThucDon {
    std::string maMon;
    std::string loaiMon;
    std::string tenMon;
    double donGia;
};
class BanAn {
private:
    int soBan;
    bool coKhach;
    std::shared_ptr<DonGoi> donHienTai;
public:
    BanAn(int soBan);
    int getSoBan() const;
    bool isCoKhach() const;
    std::shared_ptr<DonGoi> getDonHienTai() const;
    void moBan(std::shared_ptr<DonGoi> donMoi);
    void dongBan();
};
class NhaHang {
private:
    std::string tenNhaHang;
    std::vector<BanAn> danhSachBan;
    std::vector<MucThucDon> thucDon;
    std::vector<std::shared_ptr<DonGoi>> lichSuDon;
    BepNong bepNong;
    QuayBar quayBar;
    int demMaDon;
public:
    NhaHang(const std::string& tenNhaHang, int soLuongBan = 10);
    void khoiTaoThucDonMau();
    void hienThiThucDon() const;
    void hienThiTrangThaiBan() const;
    BanAn* timBan(int soBan);
    const MucThucDon* timMonTrongThucDon(const std::string& maMon) const;
    std::shared_ptr<DonGoi> moBanVaTaoDon(int soBan);
    bool goiThemMonChoBan(int soBan, const std::string& maMon);
    bool huyMonChoBan(int soBan, const std::string& maMon);
    bool capNhatTrangThaiMon(int soBan, const std::string& maMon, TrangThaiMon trangThaiMoi);
    bool thanhToanBan(int soBan, double phanTramKhuyenMai = 0.0);
    void hienThiDoanhThu() const;
};
#endif
