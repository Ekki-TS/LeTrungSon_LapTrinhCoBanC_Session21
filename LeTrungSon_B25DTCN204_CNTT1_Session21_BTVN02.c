#include <stdio.h>
#include <string.h>

typedef struct {
    char name[50];
    int age;
    float grade;
} Student;

int main() {
    Student student1;

    printf("Nhap ten: ");
    fgets(student1.name, sizeof(student1.name), stdin);
    student1.name[strcspn(student1.name, "\n")] = '\0';

    printf("Nhap tuoi: ");
    scanf("%d", &student1.age);

    printf("Nhap diem trung binh: ");
    scanf("%f", &student1.grade);

    printf("\nThong tin hoc sinh vua nhap:\n");
    printf("Ten: %s\n", student1.name);
    printf("Tuoi: %d\n", student1.age);
    printf("Diem trung binh: %.2f\n", student1.grade);

    return 0;
}
