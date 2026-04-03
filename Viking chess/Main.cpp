#include "Viking.h"

int main() {
    BanCoViking game;
    ChuTro admin;

    int doKho = admin.ThietLapLuatChoi();
    game.KhoiTao(doKho);

    while (!game.DaKetThuc()) {
        game.VeBanCo();

        int x1, y1, x2, y2;
        cout << "\nNhap toa do di chuyen (H_Nguon C_Nguon H_Dich C_Dich): ";
        cin >> x1 >> y1 >> x2 >> y2;

        game.ThucHienNuocDi(x1, y1, x2, y2);
    }

    cout << "TRO CHOI KET THUC. CAM ON DA CHOI!" << endl;
    return 0;
}