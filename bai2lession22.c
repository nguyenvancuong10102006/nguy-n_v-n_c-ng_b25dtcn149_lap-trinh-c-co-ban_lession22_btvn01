#include <stdio.h>
#include <string.h>

void xoa_xuong_dong(char s[]) {
    s[strcspn(s, "\n")] = '\0';
}
struct Contact{
	char name[50];
	char phoneNumber[15];
	char email[50]; 
};  

struct Contact nhap_so_can_lien_he(struct Contact contact){
	printf("nhap name thanh vien: ");
	fgets(contact.name,sizeof(contact.name), stdin);
	xoa_xuong_dong(contact.name);
	
	printf("nhap phoneNumber thanh vien: ");
	fgets(contact.phoneNumber,sizeof(contact.phoneNumber), stdin);
    xoa_xuong_dong(contact.phoneNumber);
	 
	printf("nhap email thanh vien: ");
	fgets(contact.email,sizeof(contact.email), stdin);
    xoa_xuong_dong(contact.email);
	return contact; 
}

void them_lien_he_Contact(struct Contact contact){
	printf("\n==========them lien he==========\n");
	printf("ten: %s\n", contact.name);
	printf("so dien thoai: %s\n", contact.phoneNumber);
	printf("email: %s", contact.email); 
} 


void hien_thi_contact(struct Contact contact) {
    printf("\n----- THONG TIN LIEN HE -----\n");
    printf("Ten: %s\n", contact.name);
    printf("So dien thoai: %s\n", contact.phoneNumber);
    printf("Email: %s\n", contact.email);
}

void hien_thi_danh_sach(struct Contact menu[], int n) {
    for (int i = 0; i < n; i++) {
        hien_thi_contact(menu[i]);
    }
}

int tim_theo_ten(struct Contact menu[], int n, char name[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(menu[i].name, name) == 0)
            return i;
    }
    return -1;
}

void xoa_contact(struct Contact menu[], int *n) {
    char name[50];
    getchar();
    printf("Nhap ten lien he can xoa: ");
    fgets(name, sizeof(name), stdin);

    int vt = tim_theo_ten(menu, *n, name);
    if (vt == -1) {
        printf("Khong tim thay!\n");
        return;
    }

    for (int i = vt; i < *n - 1; i++) {
        menu[i] = menu[i + 1];
    }

    (*n)--;

    printf("Da xoa thanh cong!\n");
}

void tim_kiem(struct Contact menu[], int n) {
    char name[50];
    getchar();
    printf("Nhap ten lien he can tim: ");
    fgets(name, sizeof(name), stdin);

    int vt = tim_theo_ten(menu, n, name);
    if (vt == -1) {
        printf("Khong tim thay!\n");
        return;
    }

    hien_thi_contact(menu[vt]);
}


int main() {
	struct Contact menu[100] = {
		{"nguyen van cuong", "0327819546", "cuongca6789@gmail.com"}, 
		{"truong thi quynh giao", "04367623849", "quynhgiao072007@gmail.com"},
	};
	int n = 2;
	int choice;
	
	while(1) {
		printf("\n==============MENU===============\n");
		printf("1. them lien he moi\n");
		printf("2. hien thi tat ca lien he\n");
		printf("3. tim kiem theo ten\n");
		printf("4. xoa lien he theo ten\n");
		printf("\n=================================\n");
		printf("HAY NHAP LUA CHON\n");
		
		 if (scanf("%d", &choice) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF); // clear buffer
            printf("Lua chon khong hop le!\n");
            continue;
        }
        
        int c;
        while ((c = getchar()) != '\n' && c != EOF);

		
		switch(choice){
			case 1:
				 menu[n] = nhap_so_can_lien_he(menu[n]);
                them_lien_he_Contact(menu[n]);
                n++;
				break;
			
			case 2:
				hien_thi_danh_sach(menu, n);
				break; 
			
			case 3:
				tim_kiem(menu, n);
				break; 
			
			case 4:
				xoa_contact(menu, n); 
				break;
							
			case 5:
				return 0; 
				break; 
			
			default:
				printf("lua chon khong hop le!\n"); 
			 
		}
    }
} 
