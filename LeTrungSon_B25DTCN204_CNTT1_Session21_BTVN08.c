#include <stdio.h>
#include <string.h>

struct Product {
    char id[20];
    char name[50];
    int importPrice;
    int salePrice;
    int quantity;
};

void inputProducts(struct Product arr[], int *size) {
    printf("Nhap so luong san pham ban dau: ");
    scanf("%d", size);
    getchar();

    for (int i = 0; i < *size; i++) {
        printf("\n--- San pham %d ---\n", i + 1);
        printf("Ma SP: ");
        fgets(arr[i].id, sizeof(arr[i].id), stdin);
        arr[i].id[strcspn(arr[i].id, "\n")] = 0;

        printf("Ten SP: ");
        fgets(arr[i].name, sizeof(arr[i].name), stdin);
        arr[i].name[strcspn(arr[i].name, "\n")] = 0;

        printf("Gia nhap: ");
        scanf("%d", &arr[i].importPrice);

        printf("Gia ban: ");
        scanf("%d", &arr[i].salePrice);

        printf("So luong: ");
        scanf("%d", &arr[i].quantity);
        getchar();
    }
}

void displayProducts(struct Product arr[], int size) {
    printf("\n********DANH SACH SAN PHAM*********\n");
    for (int i = 0; i < size; i++) {
        printf("Ma: %s | Ten: %s | Gia nhap: %d | Gia ban: %d | SL: %d\n",
               arr[i].id, arr[i].name, arr[i].importPrice, arr[i].salePrice, arr[i].quantity);
    }
}

int findProduct(struct Product arr[], int size, char id[]) {
    for (int i = 0; i < size; i++) {
        if (strcmp(arr[i].id, id) == 0)
            return i;
    }
    return -1;
}

void importNewProduct(struct Product arr[], int *size, int *revenue) {
    struct Product p;
    printf("Nhap ma san pham: ");
    getchar();
    fgets(p.id, sizeof(p.id), stdin);
    p.id[strcspn(p.id, "\n")] = 0;

    int index = findProduct(arr, *size, p.id);

    printf("Nhap so luong nhap: ");
    scanf("%d", &p.quantity);

    if (index != -1) {
        printf("San pham da ton tai, chi cap nhat so luong!\n");
        arr[index].quantity += p.quantity;
        *revenue -= p.quantity * arr[index].importPrice;
        return;
    }

    printf("Ten san pham: ");
    getchar();
    fgets(p.name, sizeof(p.name), stdin);
    p.name[strcspn(p.name, "\n")] = 0;

    printf("Gia nhap: ");
    scanf("%d", &p.importPrice);

    printf("Gia ban: ");
    scanf("%d", &p.salePrice);

    arr[*size] = p;
    *size += 1;

    *revenue -= p.quantity * p.importPrice;
}

void updateProduct(struct Product arr[], int size) {
    char id[20];
    printf("Nhap ma san pham can cap nhat: ");
    getchar();
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int idx = findProduct(arr, size, id);
    if (idx == -1) {
        printf("Khong tim thay san pham!\n");
        return;
    }

    printf("Ten moi: ");
    fgets(arr[idx].name, sizeof(arr[idx].name), stdin);
    arr[idx].name[strcspn(arr[idx].name, "\n")] = 0;

    printf("Gia nhap moi: ");
    scanf("%d", &arr[idx].importPrice);

    printf("Gia ban moi: ");
    scanf("%d", &arr[idx].salePrice);

    printf("Cap nhat thanh cong!\n");
}

void sortProducts(struct Product arr[], int size, int choice) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            int condition = (choice == 1)
                                ? arr[i].salePrice > arr[j].salePrice
                                : arr[i].salePrice < arr[j].salePrice;

            if (condition) {
                struct Product temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
    printf("Da sap xep xong!\n");
}

void searchByName(struct Product arr[], int size) {
    char name[50];
    printf("Nhap ten san pham can tim: ");
    getchar();
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    printf("\nKet qua tim kiem:\n");
    for (int i = 0; i < size; i++) {
        if (strstr(arr[i].name, name)) {
            printf("Ma: %s | Ten: %s | SL: %d\n",
                   arr[i].id, arr[i].name, arr[i].quantity);
        }
    }
}

void sellProduct(struct Product arr[], int size, int *revenue) {
    char id[20];
    printf("Nhap ma san pham muon ban: ");
    getchar();
    fgets(id, sizeof(id), stdin);
    id[strcspn(id, "\n")] = 0;

    int idx = findProduct(arr, size, id);
    if (idx == -1) {
        printf("Khong tim thay san pham!\n");
        return;
    }

    int amount;
    printf("Nhap so luong muon ban: ");
    scanf("%d", &amount);

    if (arr[idx].quantity == 0) {
        printf("San pham da het hang!\n");
        return;
    }
    if (amount > arr[idx].quantity) {
        printf("Khong du so luong de ban!\n");
        return;
    }

    arr[idx].quantity -= amount;
    *revenue += amount * arr[idx].salePrice;

    printf("Ban thanh cong!\n");
}

int main() {
    struct Product products[100];
    int size = 0;
    int revenue = 0;

    int choice;
    do {
        printf("\n\n========== MENU ==========\n");
        printf("1. Nhap danh sach san pham\n");
        printf("2. Hien thi san pham\n");
        printf("3. Nhap them san pham (cap nhat so luong)\n");
        printf("4. Cap nhat san pham\n");
        printf("5. Sap xep san pham (1: tang, 2: giam)\n");
        printf("6. Tim kiem san pham theo ten\n");
        printf("7. Ban san pham\n");
        printf("8. Doanh thu hien tai\n");
        printf(". Thoat\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: inputProducts(products, &size); 
                break;
            case 2: displayProducts(products, size); 
                break;
            case 3: importNewProduct(products, &size, &revenue); 
                break;
            case 4: updateProduct(products, size); 
                break;
            case 5: {
                int type;
                printf("1. Tang dan | 2. Giam dan\nChon: ");
                scanf("%d", &type);
                sortProducts(products, size, type);
                break;
            }
            case 6: searchByName(products, size);
                break;
            case 7: sellProduct(products, size, &revenue);
                break;
            case 8: printf("Doanh thu: %d\n", revenue); 
                break;
            case 9: printf("Thoat chuong trinh!\n"); 
                break;
            default: 
                printf("Lua chon khong hop le!\n");
        }

    } while (choice != 9);

    return 0;
}