#ifndef MON_H
#define MON_H

#include <string>
#include <iostream>

enum class TrangThaiMon {
    CHO_CHE_BIEN,
    DANG_NAU,
    DA_XONG,
    DA_HUY
};

// Lớp cơ sở trừu tượng (Mức 1)
class Mon {
protected:
    std::string maMon;
    std::string tenMon;
    double donGia;
    TrangThaiMon trangThai;

public:
    Mon(const std::string& ma, const std::string& ten, double gia);
    virtual ~Mon() = default;

    // Các phương thức Getter / Setter (const đúng chuẩn)
    std::string getMaMon() const;
    std::string getTenMon() const;
    double getDonGia() const;
    TrangThaiMon getTrangThai() const;
    std::string getTenTrangThai() const;

    void setTrangThai(TrangThaiMon tt);

    // Phương thức thuần ảo (bắt buộc lớp con ghi đè)
    virtual int thoiGianChuanBi() const = 0;
    virtual std::string phuTrach() const = 0;
    virtual std::string getLoaiMon() const = 0;

    virtual void hienThiThongTin() const;
};

// Lớp con Mức 2 - Nhánh 1: Món ăn thường
class MonAn : public Mon {
public:
    using Mon::Mon;

    int thoiGianChuanBi() const override;
    std::string phuTrach() const override;
    std::string getLoaiMon() const override;
};

// Lớp con Mức 3: Món nướng (kế thừa MonAn)
class MonNuong : public MonAn {
public:
    using MonAn::MonAn;

    int thoiGianChuanBi() const override;
    std::string getLoaiMon() const override;
};

// Lớp con Mức 4: Món nướng BBQ (kế thừa MonNuong - đủ 4 mức cây kế thừa)
class MonNuongBBQ : public MonNuong {
public:
    using MonNuong::MonNuong;

    int thoiGianChuanBi() const override;
    std::string getLoaiMon() const override;
};

// Lớp con Mức 2 - Nhánh 2: Đồ uống
class DoUong : public Mon {
public:
    using Mon::Mon;

    int thoiGianChuanBi() const override;
    std::string phuTrach() const override;
    std::string getLoaiMon() const override;
};

#endif
