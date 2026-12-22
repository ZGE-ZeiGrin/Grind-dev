#include <stdio.h>
#include <stdlib.h>

#define MAX_R 100
#define MAX_C 100

void Nhap_Array(int A[][MAX_C], int n, int m) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("A[%d][%d] = ", i, j);
            scanf("%d", &A[i][j]);
        }
    }
}

void In_Array(int A[][MAX_C], int n, int m) {
    if (n <= 0 || m <= 0){
        printf("Mang rong!\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("%5d", A[i][j]);
        }
        printf("\n");
    }
}

double Trungbinh_Array(int A[][MAX_C], int n, int m) {
    long long tong = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) tong += A[i][j];
    return (n * m > 0) ? (double)tong / (n * m) : 0.0;
}

int Max_Array(int A[][MAX_C], int n, int m) {
    int mx = A[0][0];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (A[i][j] > mx) mx = A[i][j];
    return mx;
}

int Min_Array(int A[][MAX_C], int n, int m) {
    int mn = A[0][0];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (A[i][j] < mn) mn = A[i][j];
    return mn;
}

int Timkiem(int A[][MAX_C], int n, int m, int x) {
    int dem = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (A[i][j] == x) dem++;
    return dem;
}

long long Tong_hc(int A[][MAX_C], int n, int m) {
    long long tong = 0;
    for (int i = 0; i < n; i += 2)
        for (int j = 0; j < m; j++) tong += A[i][j];
    return tong;
}

long long Tong_cl(int A[][MAX_C], int n, int m) {
    long long tong = 0;
    for (int i = 0; i < n; i++)
        for (int j = 1; j < m; j += 2) tong += A[i][j];
    return tong;
}

int dem_sc(int A[][MAX_C], int n, int m) {
    int dem = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (A[i][j] % 2 == 0) dem++;
    return dem;
}

int dem_sl(int A[][MAX_C], int n, int m) {
    int dem = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (A[i][j] % 2 != 0) dem++;
    return dem;
}

void pause_menu(void) {
    printf("\nAn phim bat ky (Enter) de quay lai menu...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
    getchar();
}

int main(void) {
    int A[MAX_R][MAX_C], n = 0, m = 0, chon;
    do {
        system("cls");
        printf("\nCHUONG TRINH QUAN LY MANG HAI CHIEU\n");
        printf("1. Nhap mang hai chieu (ma tran)\n");
        printf("2. In mang hai chieu (ma tran)\n");
        printf("3. Tinh trung binh cac phan tu cua ma tran\n");
        printf("4. Xuat phan tu lon nhat cua ma tran\n");
        printf("5. Xuat phan tu nho nhat cua ma tran\n");
        printf("6. Dem so lan xuat hien cua mot phan tu x trong ma tran\n");
        printf("7. Tong gia tri cac phan tu o hang chan cua ma tran\n");
        printf("8. Tong gia tri cac phan tu o cot le cua ma tran\n");
        printf("9. So cac so chan cua ma tran\n");
        printf("10. So cac so le cua ma tran\n");
        printf("11. Thoat\n");
        printf("Ban chon muc nao: ");
        scanf("%d", &chon);

        switch (chon) {
            case 1:
                do {
                    printf("Nhap so hang n: ");
                    scanf("%d", &n);

                    if (n <= 0 || n > MAX_R){
                        printf("So hang khong hop le! vui long nhap lai (1-%d).\n", MAX_R);
                    }
                } while (n <= 0 || n > MAX_R);

                do {
                    printf("Nhap so cot m: ");
                    scanf("%d", &m);

                    if (m <= 0 || m > MAX_C){
                        printf("So cot khong hop le! vui long nhap lai (1-%d).\n");
                    }
                } while (m <= 0 || m > MAX_C);
                break;
            case 2:
                if (n <= 0 || m <= 0) printf("Mang rong! Vui long nhap mang truoc.\n");               
                else In_Array(A, n, m);
                break;
            case 3:                  
                if (n <= 0 || m <= 0) printf("Mang rong! Vui long nhap mang truoc.\n");
                else printf("Trung binh = %.4lf\n", Trungbinh_Array(A, n, m));   
                break;
            case 4:
                if (n <= 0 || m <= 0) printf("Mang rong! Vui long nhap mang truoc.\n");
                else printf("Max = %d\n", Max_Array(A, n, m));
                break;
            case 5:
                if (n <= 0 || m <= 0) printf("Mang rong! Vui long nhap mang truoc.\n");
                else printf("Min = %d\n", Min_Array(A, n, m));
                break;
            case 6: {
                if (n <= 0 || m <= 0) printf("Mang rong! Vui long nhap mang truoc.\n");
                else {
                int x;
                printf("Nhap x: ");
                scanf("%d", &x);
                printf("So lan xuat hien = %d\n", Timkiem(A, n, m, x));
                }
                break;
                }
            case 7:
                if (n <= 0 || m <= 0) printf("Mang rong! Vui long nhap mang truoc.\n");
                else printf("Tong hang chan = %lld\n", Tong_hc(A, n, m));
                break;
            case 8:
                if (n <= 0 || m <= 0) printf("Mang rong! Vui long nhap mang truoc.\n");
                else printf("Tong cot le = %lld\n", Tong_cl(A, n, m));
                break;
            case 9:
                if (n <= 0 || m <= 0) printf("Mang rong! Vui long nhap mang truoc.\n");
                else printf("So chan = %d\n", dem_sc(A, n, m));
                break;
            case 10:
                if (n <= 0 || m <= 0) printf("Mang rong! Vui long nhap mang truoc.\n");
                else printf("So le = %d\n", dem_sl(A, n, m));
                break;
            case 11: break;
            default: printf("Lua chon khong hop le!\n");
        }
        if (chon != 11) pause_menu();
    } while (chon != 11);
    return 0;
}