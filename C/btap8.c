#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char ma[20];
    char hoten[60];
    char phai[10];
    char ngaysinh[15];
    char noisinh[40];
    char madv[10];
    char tendv[40];
    double luongcb;
    char macv[10];
    char tencv[30];
    double phucap;
    double thuclanh;
} NHANVIEN;

void read_line(char *s, int size) {
    fgets(s, size, stdin);
    s[strcspn(s, "\r\n")] = '\0';
}

void tinh_truong_nv(NHANVIEN *nv) {
    if (strcmp(nv->madv, "HC") == 0) strcpy(nv->tendv, "Phong Hanh Chinh");
    else if (strcmp(nv->madv, "TV") == 0) strcpy(nv->tendv, "Phong Tai vu");
    else if (strcmp(nv->madv, "TC") == 0) strcpy(nv->tendv, "Phong To chuc");
    else strcpy(nv->tendv, "Phong Kinh Doanh");

    if (strcmp(nv->macv, "TP") == 0) {
        strcpy(nv->tencv, "Truong phong");
        nv->phucap = 0.10 * nv->luongcb;
    } else if (strcmp(nv->macv, "PP") == 0) {
        strcpy(nv->tencv, "Pho phong");
        nv->phucap = 0.05 * nv->luongcb;
    } else {
        strcpy(nv->tencv, "Nhan vien");
        nv->phucap = 0.0;
    }
    nv->thuclanh = nv->luongcb + nv->phucap;
}

void NhapNhanvien(NHANVIEN S[], int *n) {
    do {
        printf("Nhap so luong nhan vien (1-1000): ");
        scanf("%d", n);
        if (*n <= 0 || *n > 1000) {
            printf("So luong khong hop le! Vui long nhap lai.\n");
        }
    } while (*n <= 0 || *n > 1000);
    getchar();
    for (int i = 0; i < *n; i++) {
        printf("\n--- Nhan vien %d ---\n", i + 1);
        printf("Ma NV: "); read_line(S[i].ma, 20);
        printf("Ho ten: "); read_line(S[i].hoten, 60);
        printf("Phai: "); read_line(S[i].phai, 10);
        printf("Ngay sinh: "); read_line(S[i].ngaysinh, 15);
        printf("Noi sinh: "); read_line(S[i].noisinh, 40);
        printf("Ma don vi (HC/TV/TC/...): "); read_line(S[i].madv, 10);
        do {
            printf("Luong can ban: ");
            scanf("%lf", &S[i].luongcb);
            if (S[i].luongcb < 0) printf("Luong khong duoc am! Vui long nhap lai.\n");
        } while (S[i].luongcb < 0);
        getchar();
        printf("Ma chuc vu (TP/PP/...): "); read_line(S[i].macv, 10);
        tinh_truong_nv(&S[i]);
    }
}

void InDanhsach(NHANVIEN S[], int n) {
    printf("\nDANH SACH NHAN VIEN\n");
    printf("--------------------------------------------------------------------------------------------------------\n");
    printf("| %-3s | %-8s | %-20s | %-5s | %-10s | %-12s | %-18s | %-10s | %-10s |\n",
           "STT", "MA NV", "HO TEN NV", "PHAI", "NGAY SINH", "NOI SINH", "TEN DON VI", "PHU CAP", "THUC LANH");
    printf("--------------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("| %-3d | %-8s | %-20s | %-5s | %-10s | %-12s | %-18s | %10.0f | %10.0f |\n",
               i + 1, S[i].ma, S[i].hoten, S[i].phai, S[i].ngaysinh,
               S[i].noisinh, S[i].tendv, S[i].phucap, S[i].thuclanh);
    }
    printf("--------------------------------------------------------------------------------------------------------\n");
}

void SapxepDS(NHANVIEN S[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(S[i].tendv, S[j].tendv) > 0) {
                NHANVIEN tmp = S[i]; S[i] = S[j]; S[j] = tmp;
            }
        }
    }
}

int TimKiemNV(NHANVIEN S[], int n, const char *ma) {
    for (int i = 0; i < n; i++) {
        if (strcmp(S[i].ma, ma) == 0) return i;
    }
    return -1;
}

void ChinhsuaNV(NHANVIEN S[], int n, const char *ma) {
    int idx = TimKiemNV(S, n, ma);
    if (idx == -1) { printf("Khong tim thay NV!\n"); return; }
    printf("Ho ten moi: "); read_line(S[idx].hoten, 60);
    printf("Phai moi: "); read_line(S[idx].phai, 10);
    printf("Ngay sinh moi: "); read_line(S[idx].ngaysinh, 15);
    printf("Noi sinh moi: "); read_line(S[idx].noisinh, 40);
    printf("Ma don vi moi: "); read_line(S[idx].madv, 10);
    printf("Luong can ban moi: "); scanf("%lf", &S[idx].luongcb); getchar();
    printf("Ma chuc vu moi: "); read_line(S[idx].macv, 10);
    tinh_truong_nv(&S[idx]);
    printf("Da cap nhat!\n");
}

void XoaNV(NHANVIEN S[], int *n, const char *ma) {
    int idx = TimKiemNV(S, *n, ma);
    if (idx == -1) { printf("Khong tim thay NV!\n"); return; }
    for (int i = idx; i < *n - 1; i++) S[i] = S[i + 1];
    (*n)--;
    printf("Da xoa NV!\n");
}

int main(void) {
NHANVIEN S[1000];
    int n = 0, chon;
    char ma[20];
    do {
        system("cls");
        printf("\nCHUONG TRINH QUAN LY NHAN SU\n");
        printf("1. Nhap thong tin nhan vien\n");
        printf("2. Sap xep nhan vien theo Don vi\n");
        printf("3. In thong tin nhan vien theo don vi\n");
        printf("4. Tim kiem Thong tin nhan vien theo Ma nhan vien\n");
        printf("5. Chinh sua thong tin Nhan vien\n");
        printf("6. Xoa thong tin nhan vien\n");
        printf("7. Thoat khoi chuong trinh\n");
        printf("Ban chon muc nao: ");
        scanf("%d", &chon);
        getchar();

        switch (chon) {
            case 1: NhapNhanvien(S, &n); break;
            case 2:
                if (n <= 0) printf("Danh sach rong! Vui long nhap nhan vien truoc.\n");
                else { SapxepDS(S, n); printf("Da sap xep theo don vi!\n"); }
                break;
            case 3:
                if (n <= 0) printf("Danh sach rong! Vui long nhap nhan vien truoc.\n");
                else { SapxepDS(S, n); InDanhsach(S, n); }
                break;
            case 4:
                if (n <= 0) printf("Danh sach rong! Vui long nhap nhan vien truoc.\n");
                else {
                    printf("Nhap ma NV: "); read_line(ma, 20);
                    int idx = TimKiemNV(S, n, ma);
                    if (idx != -1) {
                        printf("Tim thay: %s - %s (%s) | Phu cap: %.0f | Thuc lanh: %.0f\n",
                               S[idx].ma, S[idx].hoten, S[idx].tendv, S[idx].phucap, S[idx].thuclanh);
                    } else printf("Khong tim thay!\n");
                }
                break;
            case 5:
                if (n <= 0) printf("Danh sach rong! Vui long nhap nhan vien truoc.\n");
                else { printf("Nhap ma NV can sua: "); read_line(ma, 20); ChinhsuaNV(S, n, ma); }
                break;
            case 6:
                if (n <= 0) printf("Danh sach rong! Vui long nhap nhan vien truoc.\n");
                else { printf("Nhap ma NV can xoa: "); read_line(ma, 20); XoaNV(S, &n, ma); }
                break;
            case 7: break;
            default: printf("Lua chon khong hop le!\n");
        }
        if (chon != 7) {
            printf("An Enter de quay lai menu...");
            getchar();
        }
    } while (chon != 7);
    return 0;
}
