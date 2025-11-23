#include <stdio.h>
#include <string.h>

#define MAX 100

struct ngay_dat_hang {
    int ngay;
    int thang;
    int nam;
};

struct don_hang {
    char ma_don_hang[50];
    char ten_khach_hang[50];
    struct ngay_dat_hang ngay;
    float tong_tien;
    char trang_thai[20]; 
};

struct don_hang ds[MAX];
int soLuong = 0;

struct don_hang thong_tin_hang() {
    struct don_hang dh;
    getchar(); 

    printf("Nhap ma don hang: ");
    fgets(dh.ma_don_hang, sizeof(dh.ma_don_hang), stdin);
    dh.ma_don_hang[strcspn(dh.ma_don_hang, "\n")] = '\0';

    printf("Nhap ten khach hang: ");
    fgets(dh.ten_khach_hang, sizeof(dh.ten_khach_hang), stdin);
    dh.ten_khach_hang[strcspn(dh.ten_khach_hang, "\n")] = '\0';

    printf("Nhap ngay dat hang (dd mm yyyy): ");
    scanf("%d %d %d", &dh.ngay.ngay, &dh.ngay.thang, &dh.ngay.nam);

    printf("Nhap tong tien: ");
    scanf("%f", &dh.tong_tien);

    getchar();
    printf("Nhap trang thai: ");
    fgets(dh.trang_thai, sizeof(dh.trang_thai), stdin);
    dh.trang_thai[strcspn(dh.trang_thai, "\n")] = '\0';

    return dh;
}

void hien_thi(struct don_hang dh) {
    printf("\nMa: %s | Ten KH: %s | Ngay: %02d/%02d/%04d | Tong tien: %.2f | Trang thai: %s\n",
           dh.ma_don_hang, dh.ten_khach_hang,
           dh.ngay.ngay, dh.ngay.thang, dh.ngay.nam,
           dh.tong_tien, dh.trang_thai);
}

void hien_thi_danh_sach() {
    if (soLuong == 0) {
        printf("Danh sach rong!\n");
        return;
    }
    for (int i = 0; i < soLuong; i++) {
        hien_thi(ds[i]);
    }
}

int tim_theo_ma(char ma[]) {
    for (int i = 0; i < soLuong; i++) {
        if (strcmp(ds[i].ma_don_hang, ma) == 0) return i;
    }
    return -1;
}

void cap_nhat_trang_thai() {
    char ma[50];
    printf("Nhap ma don hang can cap nhat: ");
    scanf("%s", ma);

    int vt = tim_theo_ma(ma);
    if (vt == -1) {
        printf("Khong tim thay!\n");
        return;
    }
    printf("Nhap trang thai moi: ");
    scanf("%s", ds[vt].trang_thai);
    printf("Cap nhat thanh cong!\n");
}

void xoa_don_hang() {
    char ma[50];
    printf("Nhap ma don hang can xoa: ");
    scanf("%s", ma);

    int vt = tim_theo_ma(ma);
    if (vt == -1) {
        printf("Khong tim thay!\n");
        return;
    }
    for (int i = vt; i < soLuong - 1; i++) {
        ds[i] = ds[i + 1];
    }
    soLuong--;
    printf("Xoa thanh cong!\n");
}

void sap_xep(int tangDan) {
    for (int i = 0; i < soLuong - 1; i++) {
        for (int j = i + 1; j < soLuong; j++) {
            if ((tangDan && ds[i].tong_tien > ds[j].tong_tien) ||
                (!tangDan && ds[i].tong_tien < ds[j].tong_tien)) {
                struct don_hang temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
    printf("Sap xep xong!\n");
}

void tim_kiem() {
    char ma[50];
    printf("Nhap ma don hang can tim: ");
    scanf("%s", ma);

    int vt = tim_theo_ma(ma);
    if (vt == -1) {
        printf("Khong tim thay!\n");
        return;
    }
    hien_thi(ds[vt]);
}

int main() {
    int chon;
    do {
        printf("\n===== MENU =====\n");
        printf("1. Nhap don hang\n");
        printf("2. Hien thi danh sach\n");
        printf("3. Cap nhat trang thai\n");
        printf("4. Xoa don hang\n");
        printf("5. Sap xep tang dan theo tong tien\n");
        printf("6. Sap xep giam dan theo tong tien\n");
        printf("7. Tim kiem don hang\n");
        printf("0. Thoat\n");
        printf("Chon: ");
        scanf("%d", &chon);

        switch (chon) {
            case 1:
                ds[soLuong++] = thong_tin_hang();
                break;
            case 2: hien_thi_danh_sach(); break;
            case 3: cap_nhat_trang_thai(); break;
            case 4: xoa_don_hang(); break;
            case 5: sap_xep(1); break;
            case 6: sap_xep(0); break;
            case 7: tim_kiem(); break;
            case 0: printf("Thoat chuong trinh!\n"); break;
            default: printf("Lua chon khong hop le!\n");
        }
    } while (chon != 0);

    return 0;
}

