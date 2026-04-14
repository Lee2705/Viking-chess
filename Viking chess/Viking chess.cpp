#include "Viking.h"

OCo::OCo() {
    quan = KHONG;
    phe = TRONG;
    laGoc = false;
    laNgaiVang = false;
}

int BoPhanPhanTich::TinhKhoangCach(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

float BoPhanPhanTich::DanhGiaTheTran(OCo luoi[9][9], int slXamLuoc, int slPhongThu) {
    float diem = 0;
    int vx = 4, vy = 4;

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (luoi[i][j].quan == VUA) {
                vx = i; vy = j;
            }
        }
    }

    int d1 = TinhKhoangCach(vx, vy, 0, 0);
    int d2 = TinhKhoangCach(vx, vy, 0, 8);
    int d3 = TinhKhoangCach(vx, vy, 8, 0);
    int d4 = TinhKhoangCach(vx, vy, 8, 8);
    int kcGanNhat = min({ d1, d2, d3, d4 });

    diem += (10 - kcGanNhat) * 4.0;
    diem += slPhongThu * 5.0;
    diem -= slXamLuoc * 3.5;

    return diem;
}

void BoPhanPhanTich::HienThiTiLeThang(float diem) {
    float phanTramVuaThang = 100 / (1 + exp(-diem * 0.1));
    cout << ">> Ti le thang Phe Vua [" << fixed << setprecision(1) << phanTramVuaThang
        << "%] - Phe Xam Luoc [" << 100 - phanTramVuaThang << "%] <<";
}

BanCoViking::BanCoViking() {
    slXamLuoc = 16;
    slPhongThu = 9;
    luotDi = XAM_LUOC;
    troChoiKetThuc = false;
}

void BanCoViking::KhoiTao(int doKho) {
    for (int i = 0; i < 9; i++)
        for (int j = 0; j < 9; j++)
            luoi[i][j] = OCo();

    luoi[0][0].laGoc = luoi[0][8].laGoc = luoi[8][0].laGoc = luoi[8][8].laGoc = true;
    luoi[4][4].laNgaiVang = true;

    luoi[4][4].quan = VUA; luoi[4][4].phe = PHONG_THU;

    int cv[8][2] = { {3,4},{5,4},{4,3},{4,5},{2,4},{6,4},{4,2},{4,6} };
    for (auto p : cv) { luoi[p[0]][p[1]].quan = CAN_VE; luoi[p[0]][p[1]].phe = PHONG_THU; }

    int xl_de[12][2] = { {0,3},{0,4},{0,5},{8,3},{8,4},{8,5},{3,0},{4,0},{5,0},{3,8},{4,8},{5,8} };
    int xl_kho[16][2] = { {0,3},{0,4},{0,5},{1,4},{8,3},{8,4},{8,5},{7,4},{3,0},{4,0},{5,0},{4,1},{3,8},{4,8},{5,8},{4,7} };

    if (doKho == 1) {
        slXamLuoc = 12;
        for (auto p : xl_de) { luoi[p[0]][p[1]].quan = LINH_XAM_LUOC; luoi[p[0]][p[1]].phe = XAM_LUOC; }
    }
    else {
        slXamLuoc = 16;
        for (auto p : xl_kho) { luoi[p[0]][p[1]].quan = LINH_XAM_LUOC; luoi[p[0]][p[1]].phe = XAM_LUOC; }
    }
}

bool BanCoViking::DuongDiHopLe(int x1, int y1, int x2, int y2) {
	// Di chuyen cheo khong hop le
    if (x1 != x2 && y1 != y2) return false;
	// O dich co trong khong
    if (luoi[x2][y2].phe != TRONG) return false;
	// O dich khong duoc la goc hay ngai vang neu khong phai vua
    if (luoi[x2][y2].laGoc && luoi[x1][y1].quan != VUA) return false;
    if (luoi[x2][y2].laNgaiVang && luoi[x1][y1].quan != VUA) return false;
	// Kiem tra duong di ngang khong bi chan
    if (x1 == x2) {
        int minY = min(y1, y2), maxY = max(y1, y2);
        for (int i = minY + 1; i < maxY; i++)
            if (luoi[x1][i].phe != TRONG) return false;
    }
	// Kiem tra duong di doc khong bi chan
    else {
        int minX = min(x1, x2), maxX = max(x1, x2);
        for (int i = minX + 1; i < maxX; i++)
            if (luoi[i][y1].phe != TRONG) return false;
    }
    return true;
}
// kiem tra co phai la ke thu khong
bool BanCoViking::LaKeThu(int x, int y, Phe pheHienTai) {
    return (luoi[x][y].phe != TRONG && luoi[x][y].phe != pheHienTai);
}
// kiem tra o nay co the dung de kep doi phuong khong
bool BanCoViking::LaDongMinhHoacGoc(int x, int y, Phe pheHienTai) {
    // neu o do la goc hoac ngai vang thi co the kep duoc
    if (luoi[x][y].laGoc || luoi[x][y].laNgaiVang) return true;
    // neu o do la quan minh
    return luoi[x][y].phe == pheHienTai;
}

void BanCoViking::KiemTraKepThit(int x, int y) {
    // lay phe cua quan vua moi di chuyen
    Phe pheCuaToi = luoi[x][y].phe;
    // check huong len tren
    if (x >= 2 && LaKeThu(x - 1, y, pheCuaToi) && LaDongMinhHoacGoc(x - 2, y, pheCuaToi)) {
        if (luoi[x - 1][y].quan == VUA) troChoiKetThuc = true;
        // xoa quan vua bi an
        luoi[x - 1][y] = OCo();
        // giam so quan cua phe bi an
        (pheCuaToi == XAM_LUOC) ? slPhongThu-- : slXamLuoc--;
        cout << "\n>>> BUUUM! Da khep vong vay, an 1 quan tai (" << x - 1 << "," << y << ")!\n";
    }
	// check huong xuong duoi
    if (x <= 6 && LaKeThu(x + 1, y, pheCuaToi) && LaDongMinhHoacGoc(x + 2, y, pheCuaToi)) {
        if (luoi[x + 1][y].quan == VUA) troChoiKetThuc = true;
        luoi[x + 1][y] = OCo();
        (pheCuaToi == XAM_LUOC) ? slPhongThu-- : slXamLuoc--;
        cout << "\n>>> BUUUM! Da khep vong vay, an 1 quan tai (" << x + 1 << "," << y << ")!\n";
    }
	// check huong sang trai
    if (y >= 2 && LaKeThu(x, y - 1, pheCuaToi) && LaDongMinhHoacGoc(x, y - 2, pheCuaToi)) {
        if (luoi[x][y - 1].quan == VUA) troChoiKetThuc = true;
        luoi[x][y - 1] = OCo();
        (pheCuaToi == XAM_LUOC) ? slPhongThu-- : slXamLuoc--;
        cout << "\n>>> BUUUM! Da khep vong vay, an 1 quan tai (" << x << "," << y - 1 << ")!\n";
    }
	// check huong sang phai
    if (y <= 6 && LaKeThu(x, y + 1, pheCuaToi) && LaDongMinhHoacGoc(x, y + 2, pheCuaToi)) {
        if (luoi[x][y + 1].quan == VUA) troChoiKetThuc = true;
        luoi[x][y + 1] = OCo();
        (pheCuaToi == XAM_LUOC) ? slPhongThu-- : slXamLuoc--;
        cout << "\n>>> BUUUM! Da khep vong vay, an 1 quan tai (" << x << "," << y + 1 << ")!\n";
    }
}

void BanCoViking::VeBanCo() {
    cout << "\n   0  1  2  3  4  5  6  7  8"; 
    for (int i = 0; i < 9; i++) {
        cout << "\n" << i << " "; 
        for (int j = 0; j < 9; j++) {
            if (luoi[i][j].quan == VUA) cout << " V ";
            else if (luoi[i][j].quan == CAN_VE) cout << " o ";
            else if (luoi[i][j].quan == LINH_XAM_LUOC) cout << " x ";
            else if (luoi[i][j].laGoc || luoi[i][j].laNgaiVang) cout << " + ";
            else cout << " . ";
        }
        if (i == 1) {
            cout << "   [Thong ke] Xam luoc (x) con: " << slXamLuoc;
        }
        else if (i == 2) {
            cout << "   [Thong ke] Phong thu (V,o) con: " << slPhongThu;
        }
        else if (i == 4) {
            cout << "   ";
            float diem = BoPhanPhanTich::DanhGiaTheTran(luoi, slXamLuoc, slPhongThu);
            BoPhanPhanTich::HienThiTiLeThang(diem);
        }
    }
    cout << "\n--------------------------------------------------------------\n";
}

void BanCoViking::ThucHienNuocDi(int x1, int y1, int x2, int y2) {
	// Kiem tra o nguon co quan cua nguoi choi khong
    if (luoi[x1][y1].phe != luotDi) {
        cout << "Khong phai luot cua ban hoac chon sai quan!\n";
        return;
    }

    if (!DuongDiHopLe(x1, y1, x2, y2)) {
        cout << "Nuoc di khong hop le (Bi chan hoac di cheo)!\n";
        return;
    }
	// Thuc hien nuoc di
    luoi[x2][y2] = luoi[x1][y1];
    luoi[x1][y1] = OCo();

    if (luoi[x2][y2].quan == VUA && luoi[x2][y2].laGoc) {
        cout << "\nVUA DA DEN GOC! PHE PHONG THU CHIEN THANG!\n";
        troChoiKetThuc = true;
        return;
    }

    KiemTraKepThit(x2, y2);

    if (troChoiKetThuc && luotDi == XAM_LUOC) {
        cout << "\nVUA DA BI BAT! PHE XAM LUOC CHIEN THANG!\n";
    }

    luotDi = (luotDi == XAM_LUOC) ? PHONG_THU : XAM_LUOC;
}

bool BanCoViking::DaKetThuc() {
    return troChoiKetThuc;
}

int ChuTro::ThietLapLuatChoi() {
    cout << "=== MENU CHU TRO (ADMIN) ===\n";
    cout << "1. Che do Dan thuong (12 Xam luoc - De cho Vua)\n";
    cout << "2. Che do Chien binh (16 Xam luoc - Can bang)\n";
    cout << "Chon do kho (1/2): ";
    int luaChon;
    cin >> luaChon;
    return luaChon;
}
