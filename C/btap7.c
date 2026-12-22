#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char ma[20];
    char ten[100];
    char linhvuc[50];
    int ngay, thang, nam;
} SACH;

void read_line(char *s, int size) {
    fgets(s, size, stdin);
    s[strcspn(s, "\r\n")] = '\0';
}

void NhapSach(SACH S[], int *n) {
    do {
        printf("Nhap so luong sach (1-1000): ");
        scanf("%d", n);
        if (*n <= 0 || *n > 1000) {
            printf("So luong khong hop le! Vui long nhap lai.\n");
        }
    } while (*n <= 0 || *n > 1000);
    getchar();
    for (int i = 0; i < *n; i++) {
        printf("\n--- Sach %d ---\n", i + 1);
        printf("Ma sach: "); read_line(S[i].ma, 20);
        printf("Ten sach: "); read_line(S[i].ten, 100);
        printf("Linh vuc: "); read_line(S[i].linhvuc, 50);
        printf("Ngay thang nam XB (d m y): ");
        scanf("%d%d%d", &S[i].ngay, &S[i].thang, &S[i].nam);
        getchar();
    }
}

void InSach(SACH S[], int n) {
    printf("\n%-10s | %-25s | %-15s | %s\n", "MA SACH", "TEN SACH", "LINH VUC", "NGAY XB");
    for (int i = 0; i < n; i++) {
        printf("%-10s | %-25s | %-15s | %02d/%02d/%04d\n",
               S[i].ma, S[i].ten, S[i].linhvuc, S[i].ngay, S[i].thang, S[i].nam);
    }
}

void Sapxep(SACH S[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(S[i].ma, S[j].ma) > 0) {
                SACH tmp = S[i]; S[i] = S[j]; S[j] = tmp;
            }
        }
    }
}

int Timkiem(SACH S[], int n, const char *ma) {
    for (int i = 0; i < n; i++) {
        if (strcmp(S[i].ma, ma) == 0) return i;
    }
    return -1;
}

void Chinhsua(SACH S[], int n, const char *ma) {
    int idx = Timkiem(S, n, ma);
    if (idx == -1) { printf("Khong tim thay sach!\n"); return; }
    printf("Ten sach moi: "); read_line(S[idx].ten, 100);
    printf("Linh vuc moi: "); read_line(S[idx].linhvuc, 50);
    printf("Ngay thang nam XB moi: ");
    scanf("%d%d%d", &S[idx].ngay, &S[idx].thang, &S[idx].nam);
    getchar();
    printf("Da cap nhat!\n");
}

void Xoasach(SACH S[], int *n, const char *ma) {
    int idx = Timkiem(S, *n, ma);
    if (idx == -1) { printf("Khong tim thay sach!\n"); return; }
    for (int i = idx; i < *n - 1; i++) S[i] = S[i + 1];
    (*n)--;
    printf("Da xoa sach!\n");
}

int main(void) {
SACH S[1000];
    int n = 0, chon;
    char ma[20];
    do {
        system("cls");
        printf("\nCHUONG TRINH QUAN LY SACH\n");
        printf("1. Nhap thong tin sach\n");
        printf("2. Sap xep sach theo ma sach\n");
        printf("3. In thong tin sach theo ma sach\n");
        printf("4. Tim kiem sach theo ma sach\n");
        printf("5. Chinh sua thong tin sach\n");
        printf("6. Xoa sach\n");
        printf("7. Thoat khoi chuong trinh\n");
        printf("Ban chon muc nao: ");
        scanf("%d", &chon);
        getchar();

        switch (chon) {
            case 1: NhapSach(S, &n); break;
            case 2:
                if (n <= 0) printf("Danh sach rong! Vui long nhap sach truoc.\n");
                else { Sapxep(S, n); printf("Da sap xep!\n"); }
                break;
            case 3:
                if (n <= 0) printf("Danh sach rong! Vui long nhap sach truoc.\n");
                else { Sapxep(S, n); InSach(S, n); }
                break;
            case 4:
                if (n <= 0) printf("Danh sach rong! Vui long nhap sach truoc.\n");
                else {
                    printf("Nhap ma can tim: "); read_line(ma, 20);
                    int idx = Timkiem(S, n, ma);
                    if (idx != -1) {
                        printf("Tim thay: %s - %s - %s - %02d/%02d/%04d\n",
                               S[idx].ma, S[idx].ten, S[idx].linhvuc,
                               S[idx].ngay, S[idx].thang, S[idx].nam);
                    } else printf("Khong tim thay!\n");
                }
                break;
            case 5:
                if (n <= 0) printf("Danh sach rong! Vui long nhap sach truoc.\n");
                else { printf("Nhap ma can sua: "); read_line(ma, 20); Chinhsua(S, n, ma); }
                break;
            case 6:
                if (n <= 0) printf("Danh sach rong! Vui long nhap sach truoc.\n");
                else { printf("Nhap ma can xoa: "); read_line(ma, 20); Xoasach(S, &n, ma); }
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
