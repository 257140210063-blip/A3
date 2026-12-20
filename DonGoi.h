#ifndef DONGOI_H
#define DONGOI_H
#include "Mon.h"
#include "TramBep.h"
#include <vector>
#include <memory>
#include <string>
class DonGoi{
private:
  std::string maDon;
  int soBan;
  std::vector<std::shared_ptr<Mon>> danhSachMon;
  std::vector<TramBep*> danhSachTramBep;
  double phanTramKhuyenMai;
  bool daThanhToan;
public:
  DonGoi(std::string maDon, int soBan);
  void dangKy(TramBep* tram);
  void huyDangKy(TramBep* tram);
  void thongBao() const;
  void themMon(std::shared_ptr<Mon> mon);
  bool huyMon(const std::string& maMon);
  void apDungKhuyenMai(double phanTram);
  void xacNhanThanhToan();
  double tinhTienGoc() const;
  double tinhPhuThu() const;
  double tinhGiamGia() const;
  double tinhTongThanhToan() const;
  void xuatHoaDon() const;
std::string getMaDon() const{return maDon;}
int getSoBan() const {return soBan;}
const std::vector<std::shared_ptr<Mon>>& getDanhSachMon() const {return danhSachMon;}
bool isDaThanhToan() const {return daThanhToan;}
};
#endif
