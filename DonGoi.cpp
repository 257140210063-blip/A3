#include"DonGoi.h"
#include<iostream>
#include<iomanip>
#include<algorithm>
DonGoi::DonGoi(std::string maDon, int soBan)
  :maDon(maDon),soBan(soBan),phanTramKhuyenMai(0.0), daThanhToan(false){}
void DonGoi::dangKy(TramBep* tram){
if(tram != nullptr){
  danhSachTramBep.push_back(tram);
}
}
void DonGoi::huyDangKy(TramBep* tram){
danhSachTramBep.erase(
    std::remove(danhSachTramBep.begin(), danhSachTramBep.end(), tram),
    danhSachTramBep.end()
);
}
void DonGoi::thongBao() const{
  for(TramBep* tram: danhSachTramBep){
    if(tram != nullptr){
      tram->capNhat(*this);
      }
    }
}
void DonGoi::themMon(std::shared_ptr<Mon> mon){
  if(daThanhToan){
std::cout<<"Loi nghiep vu: Don da thanh toan, khong the them mon!\n";
    return;
  }
  if(mon != nullptr){
    danhSachMon.push_back(mon);
    thongBao();
  }
}
bool DonGoi::huyMon(const std::string& maMon) {
    if (daThanhToan) {
        std::cout << "Loi nghiep vu: Don da thanh toan, khong the huy mon!\n";
        return false;
    }
    for (auto it = danhSachMon.begin(); it != danhSachMon.end(); ++it) {
        if ((*it)->getMaMon() == maMon) {
            if ((*it)->getTrangThai() == TrangThaiMon::DA_XONG) {
                std::cout << "Loi nghiep vu: Mon da che bien xong, khong the huy!\n";
                return false;
            }
            (*it)->setTrangThai(TrangThaiMon::DA_HUY);
            danhSachMon.erase(it);
            thongBao();
            return true;
        }
    }
    std::cout << "Loi nghiep vu: Khong tim thay ma mon " << maMon << " trong don!\n";
    return false;
}
void DonGoi::apDungKhuyenMai(double phanTram) {
    if (phanTram < 0.0 || phanTram > 100.0) {
        std::cout << "Loi nghiep vu: Phan tram khuyen mai phai tu 0 den 100%!\n";
        return;
    }
    phanTramKhuyenMai = phanTram;
}

void DonGoi::xacNhanThanhToan() {
    daThanhToan = true;
}
double DonGoi::tinhTienGoc() const {
    double tong = 0.0;
    for (const auto& mon : danhSachMon) {
        if (mon->getTrangThai() != TrangThaiMon::DA_HUY) {
            tong += mon->getDonGia();
        }
    }
    return tong;
}
double DonGoi::tinhPhuThu() const{
  return tinhTienGoc() *0.05;
}
double DonGoi::tinhGiamGia() const {
    return (tinhTienGoc() + tinhPhuThu()) * (phanTramKhuyenMai / 100.0);
}
double DonGoi::tinhTongThanhToan() const {
    return tinhTienGoc() + tinhPhuThu() - tinhGiamGia();
}
void DonGoi::xuatHoaDon() const {
    std::cout << "\n================ HOA DON BAN " << soBan << " ================\n";
    std::cout << "Ma don: " << maDon << "\n";
    std::cout << std::left << std::setw(10) << "Ma" 
              << std::setw(25) << "Ten mon" 
              << std::right << std::setw(15) << "Don gia (VND)" << "\n";
    std::cout << "--------------------------------------------------\n";
    
    for (const auto& mon : danhSachMon) {
        std::cout << std::left << std::setw(10) << mon->getMaMon()
                  << std::setw(25) << mon->getTenMon()
                  << std::right << std::setw(15) << std::fixed << std::setprecision(0) << mon->getDonGia() << "\n";
    }
std::cout << "--------------------------------------------------\n";
    std::cout << std::left << std::setw(35) << "Tien mon an:" 
              << std::right << std::setw(15) << tinhTienGoc() << "\n";
    std::cout << std::left << std::setw(35) << "Phu thu dich vu (5%):" 
              << std::right << std::setw(15) << tinhPhuThu() << "\n";
    std::cout << std::left << std::setw(35) << "Khuyen mai (" + std::to_string((int)phanTramKhuyenMai) + "%):" 
              << std::right << std::setw(15) << "-" + std::to_string((long long)tinhGiamGia()) << "\n";
    std::cout << "==================================================\n";
    std::cout << std::left << std::setw(35) << "TONG THANH TOAN:" 
              << std::right << std::setw(15) << tinhTongThanhToan() << " VND\n";
    std::cout << "==================================================\n";
  }
