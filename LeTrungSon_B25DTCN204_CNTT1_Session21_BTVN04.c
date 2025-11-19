#include <stdio.h>
#include <string.h>

typedef struct{
    char title[100];
    char author[50];
    float price;
}Book;

int main(){
    Book books[3];
    for (int i = 0; i < 3; i++){
    printf("Nhap thong tin cuon sach thu %d: \n",i + 1);
    printf("Tieu de cuon sach: ");
    fgets(books[i].title,sizeof(books[i].title),stdin);
    books[i].title[strcspn(books[i].title, "\n")] = 0;

    printf("Tac gia: ");
    fgets(books[i].author,sizeof(books[i].author),stdin);
    books[i].author[strcspn(books[i].author, "\n")] = 0;

    printf("Gia tien: ");
    scanf("%f",&books[i].price);
    getchar();
    }
    printf("Thong tin cac cuon sach \n");
    for(int i = 0; i < 3; i++){
        printf("Sach: %d\n", i + 1);
        printf("Tieu de cuon sach: %s\n", books[i].title);
        printf("Tac gia: %s\n", books[i].author);
        printf("Gia tien: %.2f\n", books[i].price);
    }
    return 0;
}