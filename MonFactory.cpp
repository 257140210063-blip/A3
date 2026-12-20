#include"MonFactory.h"
#include<stdexcept>
std::shared_prt<Mon> MonFactory::taoMon(const std::string& loaiMon,
                                        const std::string& maMon,
                                        const std::string& tenMon,
                                        double donGia){
  (loaiMon==" MonAn"){
    return std::make_shared<MonAn>(maMon, tenMon, donGia);
  }else if (loaiMon==" MonNuong"){
    return std::make_shared<MonNuong>(maMon, tenMon, donGia);
  }else if (loaiMon==" MonNuongBBQ"){
    return std::make_shared<MonNuongBBQ>(maMon, tenMon, donGia);
  }else if (loaiMon=="DoUong"){
    return std::make_shared<DoUong>(maMon, tenMon, donGia);
  }
  throw std::invalid_argument("Loi: Loai nay khong hop le("+loaiMon+")");
}
  
