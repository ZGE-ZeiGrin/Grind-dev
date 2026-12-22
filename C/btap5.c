#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

void Nhapchuoi(char *s) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
    fgets(s, 500, stdin);
    s[strcspn(s, "\r\n")] = '\0';
}

void Xoakytu_duthua(char *s) {
    int n = (int)strlen(s), i = 0, j = 0;
    while (i < n && isspace((unsigned char)s[i])) i++;
    int space_flag = 0;
    while (i < n) {
        if (isspace((unsigned char)s[i])) {
            space_flag = 1;
        } else {
            if (space_flag && j > 0) s[j++] = ' ';
            s[j++] = s[i];
            space_flag = 0;
        }
        i++;
    }
    s[j] = '\0';
}

void Doi_kytudau(char *s) {
    int dau_tu = 1;
    for (int i = 0; s[i]; i++) {
        if (isspace((unsigned char)s[i])) {
            dau_tu = 1;
        } else if (dau_tu) {
            s[i] = (char)toupper((unsigned char)s[i]);
            dau_tu = 0;
        } else {
            s[i] = (char)tolower((unsigned char)s[i]);
        }
    }
}

void Xoakytu(char *s, int k) {
    int n = (int)strlen(s);
    if (k < 0 || k >= n) return;
    memmove(s + k, s + k + 1, (size_t)(n - k));
}

int Dem_tu(char *s) {
    int dem = 0, trong_tu = 0;
    for (int i = 0; s[i]; i++) {
        if (!isspace((unsigned char)s[i]) && !trong_tu) {
            dem++;
            trong_tu = 1;
        } else if (isspace((unsigned char)s[i])) {
            trong_tu = 0;
        }
    }
    return dem;
}

int Dem_kytu(char *s) {
    int seen[256] = {0}, dem = 0;
    for (int i = 0; s[i]; i++) {
        unsigned char ch = (unsigned char)s[i];
        if (!isspace(ch) && !seen[ch]) {
            seen[ch] = 1;
            dem++;
        }
    }
    return dem;
}

int Doixung(char *s) {
    int l = 0, r = (int)strlen(s) - 1;
    while (l < r) {
        if (s[l] != s[r]) return 0;
        l++; r--;
    }
    return 1;
}

void Copy_chuoi(char *s, char *s1, int n, int m) {
    int len = (int)strlen(s);
    if (n < 0 || n >= len || m <= 0) {
        s1[0] = '\0';
        return;
    }
    int k = 0;
    for (int i = n; i < len && k < m; i++) {
        s1[k++] = s[i];
    }
    s1[k] = '\0';
}

void Tachtu(char *s, char *s1) {
    char tmp[500];
    strcpy(tmp, s);
    Xoakytu_duthua(tmp);
    char *last_space = strrchr(tmp, ' ');
    if (last_space) strcpy(s1, last_space + 1);
    else strcpy(s1, tmp);
}

void Doiso_3cs(int so, char *s) {
    const char *cs[] = {"khong", "mot", "hai", "ba", "bon", "nam", "sau", "bay", "tam", "chin"};
    if (so < 100 || so > 999) {
        strcpy(s, "Khong phai so 3 chu so");
        return;
    }
    int tram = so / 100, chuc = (so / 10) % 10, donvi = so % 10;
    sprintf(s, "%s tram", cs[tram]);
    if (chuc == 0 && donvi == 0) return;
    if (chuc == 0) sprintf(s + strlen(s), " le %s", cs[donvi]);
    else if (chuc == 1) strcat(s, " muoi");
    else sprintf(s + strlen(s), " %s muoi", cs[chuc]);

    if (donvi == 1 && chuc > 1) strcat(s, " mot");
    else if (donvi == 5 && chuc >= 1) strcat(s, " lam");
    else if (donvi > 0 && !(chuc == 1 && donvi == 0)) sprintf(s + strlen(s), " %s", cs[donvi]);
}

void Doiso_Thanhchu(long so) {
    if (so < 0) {
        printf("am ");
        so = -so;
    }
    if (so == 0) {
        printf("khong");
        return;
    }
    const char *cs[] = {"khong", "mot", "hai", "ba", "bon", "nam", "sau", "bay", "tam", "chin"};
    long nhom[4];
    const char *donvi_nhom[] = {"", " nghin", " trieu", " ty"};
    int idx = 0;
    while (so > 0 && idx < 4) {
        nhom[idx++] = so % 1000;
        so /= 1000;
    }
    char buf[200];
    for (int i = idx - 1; i >= 0; i--) {
        if (nhom[i] > 0) {
            if (nhom[i] >= 100) {
                Doiso_3cs((int)nhom[i], buf);
                printf("%s%s ", buf, donvi_nhom[i]);
            } else {
                int chuc = (int)(nhom[i] / 10);
                int donvi = (int)(nhom[i] % 10);
                if (chuc == 0) {
                    printf("%s%s ", cs[donvi], donvi_nhom[i]);
                } else {
                    if (chuc == 1) printf("muoi");
                    else printf("%s muoi", cs[chuc]);

                    if (donvi == 1 && chuc > 1) printf(" mot");
                    else if (donvi == 5) printf(" lam");
                    else if (donvi > 0) printf(" %s", cs[donvi]);

                    printf("%s ", donvi_nhom[i]);
                }
            }
        }
    }
}
void pause_menu(void) {
    printf("\nAn phim bat ky (Enter) de quay lai menu...");
    getchar();
}

int main(void) {
    system("cls");
    char s[500] = "", s1[500] = "";
    int chon;
    do {
        printf("\nCHUONG TRINH QUAN LY CHUOI\n");
        printf("1. Nhap chuoi\n");
        printf("2. Xoa ky tu du thua trong chuoi\n");
        printf("3. Dem so tu trong chuoi\n");
        printf("4. Dem so ky tu co trong chuoi\n");
        printf("5. Doi cac ky tu dau tien cua chuoi thanh chu hoa\n");
        printf("6. Kiem tra xem chuoi co doi xung hay khong\n");
        printf("7. Tra ve chuoi s1 lay tu s bat dau tu n, lay m ky tu\n");
        printf("8. Tach tu cuoi cung cua chuoi\n");
        printf("9. Doi mot so co 3 chu so thanh chu gan cho s\n");
        printf("10. Doi mot so bat ky thanh chu\n");
        printf("11. Thoat\n");	
        printf("Ban chon muc nao: ");
        scanf("%d", &chon);

        switch (chon) {
            case 1:
                printf("Nhap chuoi: ");
                Nhapchuoi(s);
                break;
            case 2:
                Xoakytu_duthua(s);
                printf("Sau xoa du thua: \"%s\"\n", s);
                getchar();
                break;
            case 3:
                printf("So tu: %d\n", Dem_tu(s));
                getchar();
                break;
            case 4:
                printf("So ky tu khac nhau: %d\n", Dem_kytu(s));
                getchar();
                break;
            case 5:
                Doi_kytudau(s);
                printf("Ket qua: \"%s\"\n", s);
                getchar();
                break;
            case 6:
                printf("%s\n", Doixung(s) ? "Doi xung (1)" : "Khong doi xung (0)");
                getchar();
                break;
            case 7: {
                int n, m;
                printf("Nhap n, m: ");
                scanf("%d%d", &n, &m);
                Copy_chuoi(s, s1, n, m);
                printf("s1 = \"%s\"\n", s1);
                getchar();
                break;
            }
            case 8:
                Tachtu(s, s1);
                printf("Tu cuoi: \"%s\"\n", s1);
                getchar();
                break;
            case 9: {
                int so;
                printf("Nhap so 3 chu so: ");
                scanf("%d", &so);
                Doiso_3cs(so, s1);
                printf("Chu: %s\n", s1);
                getchar();
                break;
            }
            case 10: {
                long so;
                printf("Nhap so nguyen: ");
                scanf("%ld", &so);
                Doiso_Thanhchu(so);
                printf("\n");
                getchar();
                break;
            }
            case 11: break;
            default: printf("Lua chon khong hop le!\n"); getchar();
        }
        if (chon != 11) pause_menu();
    } while (chon != 11);
    return 0;
}