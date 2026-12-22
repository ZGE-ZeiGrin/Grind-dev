#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

void Nhaphoten(char *s) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
    fgets(s, 200, stdin);
    s[strcspn(s, "\r\n")] = '\0';
}

void Xoakytu_duthua(char *s) {
    int n = (int)strlen(s), i = 0, j = 0, sp = 0;
    while (i < n && isspace((unsigned char)s[i])) i++;
    while (i < n) {
        if (isspace((unsigned char)s[i])) sp = 1;
        else {
            if (sp && j > 0) s[j++] = ' ';
            s[j++] = s[i];
            sp = 0;
        }
        i++;
    }
    s[j] = '\0';
}

void Doi_in_hoa(char *s) {
    for (int i = 0; s[i]; i++) s[i] = (char)toupper((unsigned char)s[i]);
}

void Doi_in_thuong(char *s) {
    for (int i = 0; s[i]; i++) s[i] = (char)tolower((unsigned char)s[i]);
}

void Doi_in_hoa_dt(char *s) {
    int dau = 1;
    for (int i = 0; s[i]; i++) {
        if (isspace((unsigned char)s[i])) dau = 1;
        else if (dau) { s[i] = (char)toupper((unsigned char)s[i]); dau = 0; }
        else s[i] = (char)tolower((unsigned char)s[i]);
    }
}

void Tachho(char *s, char *ho) {
    char tmp[200]; strcpy(tmp, s); Xoakytu_duthua(tmp);
    char *p = strchr(tmp, ' ');
    if (!p) strcpy(ho, tmp);
    else { size_t len = (size_t)(p - tmp); strncpy(ho, tmp, len); ho[len] = '\0'; }
}

void Tachten(char *s, char *ten) {
    char tmp[200]; strcpy(tmp, s); Xoakytu_duthua(tmp);
    char *p = strrchr(tmp, ' ');
    strcpy(ten, p ? p + 1 : tmp);
}

void Tachchulot(char *s, char *lot) {
    char tmp[200]; strcpy(tmp, s); Xoakytu_duthua(tmp);
    char *first = strchr(tmp, ' ');
    char *last = strrchr(tmp, ' ');
    if (!first || first == last) lot[0] = '\0';
    else {
        size_t len = (size_t)(last - (first + 1));
        strncpy(lot, first + 1, len);
        lot[len] = '\0';
    }
}

int Demsotu(char *s) {
    int dem = 0, in_word = 0;
    for (int i = 0; s[i]; i++) {
        if (!isspace((unsigned char)s[i]) && !in_word) { dem++; in_word = 1; }
        else if (isspace((unsigned char)s[i])) in_word = 0;
    }
    return dem;
}

int main(void) {
char hoten[200] = "", out[200];
    int chon;
    do {
        system("cls");
        printf("\nCHUONG TRINH QUAN LY CHUOI\n");
        printf("1. Nhap ho ten\n");
        printf("2. Xoa ky tu du thua trong ho ten\n");
        printf("3. Doi ho ten thanh chu in hoa\n");
        printf("4. Doi ho ten thanh chu in thuong\n");
        printf("5. Doi cac ky tu dau tien cua ho ten thanh chu hoa\n");
        printf("6. Tach ho\n");
        printf("7. Tach ten\n");
        printf("8. Tach chu lot\n");
        printf("9. Dem so tu cua ho ten\n");
        printf("10. Thoat\n");
        printf("Ban chon muc nao: ");
        scanf("%d", &chon);

        switch (chon) {
            case 1:
                printf("Nhap ho ten: ");
                Nhaphoten(hoten);
                break;
            case 2:
                if (hoten[0] == '\0') printf("Chua nhap ho ten! Vui long chon muc 1 truoc.\n");
                else { Xoakytu_duthua(hoten); printf("Ket qua: \"%s\"\n", hoten); }
                break;
            case 3:
                if (hoten[0] == '\0') printf("Chua nhap ho ten! Vui long chon muc 1 truoc.\n");
                else { Doi_in_hoa(hoten); printf("Ket qua: \"%s\"\n", hoten); }
                break;
            case 4:
                if (hoten[0] == '\0') printf("Chua nhap ho ten! Vui long chon muc 1 truoc.\n");
                else { Doi_in_thuong(hoten); printf("Ket qua: \"%s\"\n", hoten); }
                break;
            case 5:
                if (hoten[0] == '\0') printf("Chua nhap ho ten! Vui long chon muc 1 truoc.\n");
                else { Doi_in_hoa_dt(hoten); printf("Ket qua: \"%s\"\n", hoten); }
                break;
            case 6:
                if (hoten[0] == '\0') printf("Chua nhap ho ten! Vui long chon muc 1 truoc.\n");
                else { Tachho(hoten, out); printf("Ho: \"%s\"\n", out); }
                break;
            case 7:
                if (hoten[0] == '\0') printf("Chua nhap ho ten! Vui long chon muc 1 truoc.\n");
                else { Tachten(hoten, out); printf("Ten: \"%s\"\n", out); }
                break;
            case 8:
                if (hoten[0] == '\0') printf("Chua nhap ho ten! Vui long chon muc 1 truoc.\n");
                else { Tachchulot(hoten, out); printf("Chu lot: \"%s\"\n", out); }
                break;
            case 9:
                if (hoten[0] == '\0') printf("Chua nhap ho ten! Vui long chon muc 1 truoc.\n");
                else printf("So tu: %d\n", Demsotu(hoten));
                break;
            case 10: break;
            default: printf("Lua chon khong hop le!\n");
        }
        if (chon != 10 && chon != 1) {
            printf("An Enter de quay lai menu...");
            int c; while ((c = getchar()) != '\n' && c != EOF) {} getchar();
        }
    } while (chon != 10);
    return 0;
}
