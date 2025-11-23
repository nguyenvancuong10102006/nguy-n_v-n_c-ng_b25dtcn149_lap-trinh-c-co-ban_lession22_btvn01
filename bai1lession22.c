#include <stdio.h>

struct Student {
    char name[50];
    int age;
    float grade;
};

int main() {
    struct Student students[100];
    int n = 0, choice;
    float sum = 0;

    do {
        printf("1. Nhap thong tin hoc sinh\n");
        printf("2. Hien thi thong tin hoc sinh\n");
        printf("3. Tinh diem trung binh\n");
        printf("0. Thoat\n");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Nhap ten: \n, Nhap tuoi: \n, Nhap diem: \n");
            scanf("%s, %d, %f", students[n].name, &students[n].age, &students[n].grade);
            sum += students[n].grade;
            n++;
        } else if (choice == 2) {
            for (int i = 0; i < n; i++) {
                printf("%s - %d tuoi - Diem: %.2f\n",
                       students[i].name, students[i].age, students[i].grade);
            }
        } else if (choice == 3) {
            printf("Diem trung binh: %.2f\n", sum / n);
        }
    } while (choice != 0);

    return 0;
}

