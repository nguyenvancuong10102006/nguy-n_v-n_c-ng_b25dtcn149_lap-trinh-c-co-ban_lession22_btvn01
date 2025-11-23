#include <stdio.h>
#include <string.h>


struct sinh {
    int ngay;
    int thang;
    int nam;
};

struct sinh_vien {
    char ma_sinh_vien[50];
    char ten_sinh_vien[50];
    struct sinh sinh;
    char dia_chi[100];
    char dien_thoai[20];
};

struct sinh_vien nhap_sinh_vien(struct sinh_vien sv) {
    printf("nhap ma sinh vien: ");
    fgets(sv.ma_sinh_vien, sizeof(sv.ma_sinh_vien), stdin);

    printf("nhap ten sinh vien: ");
    fgets(sv.ten_sinh_vien, sizeof(sv.ten_sinh_vien), stdin);

    printf("nhap ngay/thang/nam sinh vien: ");
    scanf("%d %d %d", &sv.sinh.ngay, &sv.sinh.thang, &sv.sinh.nam);
    getchar();

    printf("nhap dia chi sinh vien: ");
    fgets(sv.dia_chi, sizeof(sv.dia_chi), stdin);

    printf("nhap so dien thoai sinh vien: ");
    fgets(sv.dien_thoai, sizeof(sv.dien_thoai), stdin);

    return sv;
}

void hien_thi(struct sinh_vien sv) {
    printf("\n----- THONG TIN SINH VIEN -----\n");
    printf("Ma sinh vien: %s\n", sv.ma_sinh_vien);
    printf("Ten sinh vien: %s\n", sv.ten_sinh_vien);
    printf("Ngay sinh: %02d/%02d/%04d\n", sv.sinh.ngay, sv.sinh.thang, sv.sinh.nam);
    printf("Dia chi: %s\n", sv.dia_chi);
    printf("Dien thoai: %s\n", sv.dien_thoai);
}

void hien_thi_danh_sach(struct sinh_vien ds[], int n) {
    for (int i = 0; i < n; i++) {
        hien_thi(ds[i]);
    }
}

int tim_theo_ma(struct sinh_vien ds[], int n, char ma[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].ma_sinh_vien, ma) == 0)
            return i;
    }
    return -1;
}

void them_sinh_vien(struct sinh_vien ds[], int *n) {
    getchar();
    printf("\n--- Them sinh vien ---\n");
    ds[*n] = nhap_sinh_vien(ds[*n]);
    (*n)++;
}

void xoa_sinh_vien(struct sinh_vien ds[], int *n) {
    char ma[50];
    getchar();
    printf("Nhap ma sinh vien can xoa: ");
    fgets(ma, sizeof(ma), stdin);

    int vt = tim_theo_ma(ds, *n, ma);
    if (vt == -1) {
        printf("Khong tim thay!\n");
        return;
    }

    for (int i = vt; i < *n - 1; i++) {
        ds[i] = ds[i + 1];
    }

    (*n)--;

    printf("Da xoa thanh cong!\n");
}

void cap_nhat(struct sinh_vien ds[], int n) {
    char ma[50];
    getchar();
    printf("Nhap ma sinh vien can cap nhat: ");
    fgets(ma, sizeof(ma), stdin);

    int vt = tim_theo_ma(ds, n, ma);
    if (vt == -1) {
        printf("Khong tim thay!\n");
        return;
    }

    printf("Nhap thong tin moi:\n");
    ds[vt] = nhap_sinh_vien(ds[vt]);
}

void sap_xep(struct sinh_vien ds[], int n) {
    struct sinh_vien temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(ds[i].ten_sinh_vien, ds[j].ten_sinh_vien) > 0) {
                temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
    printf("Da sap xep theo ten!\n");
}

void tim_kiem(struct sinh_vien ds[], int n) {
    char ma[50];
    getchar();
    printf("Nhap ma sinh vien can tim: ");
    fgets(ma, sizeof(ma), stdin);

    int vt = tim_theo_ma(ds, n, ma);
    if (vt == -1) {
        printf("Khong tim thay!\n");
        return;
    }

    hien_thi(ds[vt]);
}

int main() {
    struct sinh_vien ds[100];
    int n = 0;
    int choice;

    while (1) {
        printf("\n-------------------------------\n");
        printf("1. nhap thong tin sinh vien\n");
        printf("2. hien thi thong tin sinh vien\n");
        printf("3. them sinh vien vao cuoi danh sach\n");
        printf("4. xoa sinh vien theo ma sinh vien\n");
        printf("5. cap nhat thong tin sinh vien theo ma sinh vien\n");
        printf("6. sap xep sinh vien theo ho ten\n");
        printf("7. tim kiem theo ma sinh vien\n");
        printf("8. thoat\n");
        printf("--------------------------------\n");
        printf("nhap lua chon: ");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                getchar();
                printf("Nhap so sinh vien: \n");
                scanf("%d", &n);
                for (int i = 0; i < n; i++) {
                    printf("\nNhap sinh vien thu %d:\n", i + 1);
                    ds[i] = nhap_sinh_vien(ds[i]);
                }
                break;

            case 2:
                hien_thi_danh_sach(ds, n);
                break;

            case 3:
                them_sinh_vien(ds, &n);
                break;

            case 4:
                xoa_sinh_vien(ds, &n);
                break;

            case 5:
                cap_nhat(ds, n);
                break;

            case 6:
                sap_xep(ds, n);
                break;

            case 7:
                tim_kiem(ds, n);
                break;

            case 8:
                return 0;

            default:
                printf("Lua chon khong hop le!\n");
        }
    }
}

