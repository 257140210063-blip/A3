#ifndef TRAMBEP_H
#define TRAMBEP_H

#include <string>
#include <vector>
#include <memory>
#include "Mon.h"

class DonGoi; // Khai báo trước để tránh lỗi vòng lặp #include

// Lớp cơ sở trừu tượng đóng vai trò Observer
class TramBep {
protected:
    std::string tenTram;
    std::string boPhanPhuTrach;

public:
    TramBep(const std::string& tenTram, const std::string& boPhan);
    virtual ~TramBep() = default;

    std::string getTenTram() const;
    std::string getBoPhanPhuTrach() const;

    // Phương thức thuần ảo nhận thông báo tự động từ DonGoi (Subject)
    virtual void capNhat(const DonGoi& don) = 0;
};

// Trạm Bếp Nóng: chuyên xử lý MonAn, MonNuong, MonNuongBBQ
class BepNong : public TramBep {
public:
    BepNong(const std::string& tenTram = "Tram Bep Nong");

    void capNhat(const DonGoi& don) override;
};

// Quầy Bar: chuyên pha chế DoUong
class QuayBar : public TramBep {
public:
    QuayBar(const std::string& tenTram = "Quay Pha Che");

    void capNhat(const DonGoi& don) override;
};

#endif
