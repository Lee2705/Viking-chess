#pragma once
#ifndef HNEFATAFL_H
#define HNEFATAFL_H

#include <iostream>
#include <vector>
#include <cmath>
#include <string>
#include <iomanip>

using namespace std;

enum Phe { TRONG = 0, XAM_LUOC = 1, PHONG_THU = 2 };
enum LoaiQuan { KHONG = 0, LINH_XAM_LUOC = 1, CAN_VE = 2, VUA = 3 };

class OCo {
public:
    LoaiQuan quan;
    Phe phe;
    bool laGoc;
    bool laNgaiVang;

    OCo();
};

class BoPhanPhanTich {
public:
    static int TinhKhoangCach(int x1, int y1, int x2, int y2);
    static float DanhGiaTheTran(OCo luoi[9][9], int slXamLuoc, int slPhongThu);
    static void HienThiTiLeThang(float diem);
};

class BanCoViking {
private:
    OCo luoi[9][9];
    int slXamLuoc;
    int slPhongThu;
    Phe luotDi;
    bool troChoiKetThuc;

    bool DuongDiHopLe(int x1, int y1, int x2, int y2);
    void KiemTraKepThit(int x, int y);
    bool LaKeThu(int x, int y, Phe pheHienTai);
    bool LaDongMinhHoacGoc(int x, int y, Phe pheHienTai);

public:
    BanCoViking();
    void KhoiTao(int doKho);
    void VeBanCo();
    void ThucHienNuocDi(int x1, int y1, int x2, int y2);
    bool DaKetThuc();
};

class ChuTro {
public:
    int ThietLapLuatChoi();
};

#endif