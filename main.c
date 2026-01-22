#include <stdio.h>
#include <string.h>

#define MAX 10

typedef struct {
    char id[6];
    char name[50];
    char phone[15];
} Student;

Student students[MAX];
int count = 0;

// Hàm thêm sinh viên
void addStudent() {
    if (count == MAX) {
        printf("Danh sach sinh vien da day!\n");
        return;
    }

    Student s;

    // Nhập mã sinh viên (đủ 5 ký tự)
    do {
        printf("Nhap ma sinh vien (5 ky tu): ");
        scanf("%s", s.id);

        if (strlen(s.id) != 5) {
            printf("Ma sinh vien phai du 5 ky tu! Nhap lai.\n");
        }
    } while (strlen(s.id) != 5);

    getchar(); // clear buffer

    printf("Nhap ten sinh vien: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = 0;

    printf("Nhap so dien thoai: ");
    scanf("%s", s.phone);

    students[count] = s;
    count++;

    printf("Them sinh vien thanh cong!\n");
}

// Hiển thị danh sách
void showStudents() {
    if (count == 0) {
        printf("Chua co sinh vien nao!\n");
        return;
    }

    printf("\nMa SV  | Ten              | So dien thoai\n");
    printf("----------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%s | %s | %s\n", students[i].id, students[i].name, students[i].phone);
    }
}

// Lưu file
void saveToFile() {
    FILE *file = fopen("danhsachsinhvien.txt", "w");

    if (file == NULL) {
        printf("Loi mo file!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s | %s | %s\n",
                students[i].id,
                students[i].name,
                students[i].phone);
    }

    fclose(file);
    printf("Luu file thanh cong!\n");
}

// Đọc file
void readFromFile() {
    FILE *file = fopen("danhsachsinhvien.txt", "r");

    if (file == NULL) {
        printf("Chua co file de doc!\n");
        return;
    }

    char line[200];
    printf("\nDu lieu tu file:\n");

    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }

    fclose(file);
}

// Tìm theo mã sinh viên
void searchByID() {
    char searchID[6];
    printf("Nhap ma sinh vien can tim: ");
    scanf("%s", searchID);

    int found = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(students[i].id, searchID) == 0) {
            printf("Tim thay: %s | %s | %s\n",
                   students[i].id,
                   students[i].name,
                   students[i].phone);
            found = 1;
        }
    }

    if (!found) {
        printf("Khong tim thay sinh vien!\n");
    }
}

// Tìm theo tên
void searchByName() {
    char keyword[50];
    getchar();
    printf("Nhap ten sinh vien can tim: ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = 0;

    int found = 0;

    for (int i = 0; i < count; i++) {
        if (strstr(students[i].name, keyword)) {
            printf("Tim thay: %s | %s | %s\n",
                   students[i].id,
                   students[i].name,
                   students[i].phone);
            found = 1;
        }
    }

    if (!found) {
        printf("Khong tim thay sinh vien!\n");
    }
}

// Menu
void menu() {
    int choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Them sinh vien\n");
        printf("2. Hien thi danh sach\n");
        printf("3. Luu ra file\n");
        printf("4. Doc file\n");
        printf("5. Thoat\n");
        printf("6. Tim theo ma SV\n");
        printf("7. Tim theo ten SV\n");
        printf("Chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: showStudents(); break;
            case 3: saveToFile(); break;
            case 4: readFromFile(); break;
            case 5: printf("Thoat chuong trinh!\n"); break;
            case 6: searchByID(); break;
            case 7: searchByName(); break;
            default: printf("Lua chon khong hop le!\n");
        }

    } while (choice != 5);
}

int main() {
    menu();
    return 0;
}
