#ifndef MONFACTORY_H
#define MONFACTORY_H
#include "Mon.h"
#include <memory>
#include <string>
class MonFactory {
public:
  static std::shared_ptr<Mon> taoMon(const std::string& loaiMon,
                                     const std::string& maMon,
                                     const std::string& tenMon,
                                     double donGia);
};
#endif
