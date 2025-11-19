#include <stdio.h>
#include <string.h>

typedef struct {
    char name[50];
    int age;
    float grade;
}Student;

int main(){
    Student students[5];

    for(int i = 0; i < 5; i++){
        printf("Nhap thong tin sinh vien thu %d \n", i + 1);
        printf("Nhap ten: ");
        fgets(students[i].name, sizeof(students[i].name), stdin);
        students[i].name[strcspn(students[i].name, "\n")] = 0;

        printf("Nhap tuoi: ");
        scanf("%d", &students[i].age);
        getchar();

        printf("Nhap diem trung binh: ");
        scanf("%f", &students[i].grade);
        getchar();
    }

        printf("Nhap sinh vien ban muon tim kiem: ");
        char searchName[50];
        fgets(searchName, sizeof(searchName), stdin);
        searchName[strcspn(searchName, "\n")] = 0;

        int found = 0;
        for(int i = 0; i < 5; i++){
            if(strcmp(students[i].name, searchName) == 0){
                printf("Tim thay sinh vien: %s, Tuoi: %d, Diem trung binh: %.2f\n", students[i].name, students[i].age, students[i].grade);
                found = 1;
                break;
            }
        }
        if(!found){
            printf("Khong tim thay sinh vien co ten %s\n", searchName);
    }
    return 0;
}