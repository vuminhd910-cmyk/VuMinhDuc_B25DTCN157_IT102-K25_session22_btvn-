#include <stdio.h>
#include<stdlib.h>
#include<string.h>
#define MAX 100

typedef struct day{
	int day,month,year; 
}day; 

struct product{
	char code[50];
	char nameCustomer[50];
	day day;
	float price;
	char trangThai[50]; 
};

int validateBirthday(int day, int month, int year){
	int success = 1;
	if(month==1 || month==3 || month==5 || month==7 || month==8 || month==10 || month==12){
		if(day<1 || day>31){
			success = 0;
			printf("\nNgay sinh khong hop le!");
		}
	}
	if(month==4 || month==6 || month==9 || month==11){
		if(day<1 || day>30){
			success = 0;
			printf("\nNgay sinh khong hop le!");
		}
	}
	
	if(month==2){
		if((year%4==0 && !year%100==0) || year%400==0){
			if(day<1 || day>29){
				success = 0;
				printf("\nNgay sinh khong hop le!");
			}
		}else{
			if(day<1 || day>28){
				success = 0;
				printf("\nNgay sinh khong hop le!");
			}
		}
		
	}
	if(month<1 || month>12){
		success = 0;
		printf("\nThang sinh khong hop le!");
	}
	if(year<1900 || year>2025){
		success = 0;
		printf("\nNam sinh khong hop le");
	}
	return success;
}

void nhap(struct product arr[],int *n){
	do{
		printf("\nNhap so luong don hang: ");
		scanf("%d",n);
		getchar();
		if(*n<1 || *n>MAX){
			printf("\nLoi-So phan tu nhap khong hop le!");
		}
	}while(*n<1 || *n>MAX);
	
	for(int i=0;i<*n;i++){
		printf("Nhap ma don hang: ");
		fgets(arr[i].code,50,stdin);
		arr[i].code[strcspn(arr[i].code,"\n")] = '\0';
		
		printf("Nhap ten Khach Hang: ");
		fgets(arr[i].nameCustomer,50,stdin);
		arr[i].nameCustomer[strcspn(arr[i].nameCustomer,"\n")] = '\0';		
		
		printf("Ngay dat hang (dd mm yy): ");
		scanf("%d %d %d",&arr[i].day.day,&arr[i].day.month,&arr[i].day.year);
		getchar();
		
		printf("Tong tien: ");
		scanf("%f",&arr[i].price);
		getchar();
		
		printf("trang thai (Dang xu ly/ Da giao/ Huy): ");
		fgets(arr[i].trangThai,50,stdin);
		arr[i].trangThai[strcspn(arr[i].trangThai,"\n")] = '\0';
	}
}

void outProduct(struct product arr[],int n){
	for(int i=0;i<n;i++){
		printf("\n----------Don hang %d---------",i+1);
		printf("\nMa don hang: %s",arr[i].code);
		printf("\nTen Khach Hang: %s",arr[i].nameCustomer);
		printf("\nNgay dat hang: %d/%d/%d ",arr[i].day.day,arr[i].day.month,arr[i].day.year);
		printf("\nTrang thai: %s",arr[i].trangThai);
		printf("\nTong tien: %.2f",arr[i].price);
	}
}

void update(struct product arr[],int n){
	char code[50];
	printf("\nNhap MA don hang can update: ");
	fgets(code,50,stdin);
	code[strcspn(code,"\n")] = '\0';
	
	int index = -1;
	for(int i=0;i<n;i++){
		if(strcmp(arr[i].code,code)==0){
			index = i;
			break;
		}
	}
	if(index==-1){
		printf("\nKhong tim thay don hang do!");
	}else{
		printf("Nhap Trang Thai can update(Dang xu ly/ Da giao/ Huy): ");
		fgets(arr[index].trangThai,50,stdin);
		arr[index].trangThai[strcspn(arr[index].trangThai,"\n")]='\0';
	}
}

void codeDelete(struct product arr[],int *n){
	char code[50];
	printf("Nhap vao ma don hang can xoa: ");
	fgets(code,50,stdin);
	code[strcspn(code,"\n")] = '\0';
	
	int index = -1;
	for(int i=0;i<*n;i++){
		if(strcmp(arr[i].code,code)==0){
			index = i;
			break;
		}
	}
	if(index==-1){
		printf("\nMA khong ton tai!");
	}else{
		for(int i=index;i<*n-1;i++){
			arr[i] = arr[i+1];
		}
	(*n)--;	
	}	 
} 

void giamBubbleSort(struct product arr[],int *n){
	for(int i=0;i<*n-1;i++){
		for(int j=0;j<*n-i-1;j++){
			if(arr[j].price < arr[j+1].price){
				struct product temp = arr[j];
				arr[j] = arr[j+1];
				arr[j+1] = temp;
			}
		}
	}
}

void tangBubble(struct product arr[],int *n){
	for(int i=0;i<*n-1;i++){
		for(int j=0;j<*n-i-1;j++){
			if(arr[j].price > arr[j+1].price){
				struct product temp = arr[j];
				arr[j] = arr[j+1];
				arr[j+1] = temp;
			}
		}
	}
}

int linearSearch(struct product arr[], int n){
	char code[50];
	printf("Nhap MA don hang ban muon tim: ");
	fgets(code,50,stdin);
	code[strcspn(code,"\n")] = '\0';
	
	for(int i=0;i<n;i++){
		if(strcmp(arr[i].code,code)==0){
			return i;
		}
	}
	return -1;
}

int main(){
	int choice;
	int n=0;
	struct product product[MAX];
	
	do{
		system("cls");
		printf("\n----------MENU----------");
		printf("\n1.Nhap thong tin don hang");
		printf("\n2.Hien thi thong tin don hang");
		printf("\n3.Cap nhat trang thai don hang");
		printf("\n4.Xoa don hang theo ma don hang");
		printf("\n5.Sap xep don hang theo tong tien");
		printf("\n6.Tim kiem don hang theo ma don hang");
		printf("\n7.Thoat");
		printf("\nXin moi nhap lua chon cua ban: ");
		scanf("%d",&choice);
		getchar();
		
		switch(choice){
			case 1:{
				nhap(product,&n);
				printf("\nNhan Enter de tiep tuc...");
				getchar();
				break;
			}
			case 2:{
				if(n==0){
					printf("\nChua co don hang nao trong kho!");
				}else{
					outProduct(product,n);
				}
				printf("\nNhan Enter de tiep tuc...");
				getchar();
				break;
			}
			case 3:{
				if(n==0){
					printf("\nChua co don hang nao trong kho!");
				}else{
					update(product,n);
					outProduct(product,n);
				}	
				printf("\nNhan Enter de tiep tuc...");
				getchar();							
				break;
			}
			case 4:{
				if(n==0){
					printf("\nChua co don hang nao trong kho!");
				}else{
				    codeDelete(product,&n);					
				}				
				printf("\nNhan Enter de tiep tuc...");
				getchar();	
				break;
			}
			case 5:{
				if(n==0){
					printf("\nChua co don hang nao trong kho!");
				}else{
					char ch;
					printf("\na.Giam dan theo tong tien!");
					printf("\nb.Tang dan theo tong tien!");
					printf("\nNhap lua chon cua ban: ");
					scanf("%c",&ch);
					getchar();
					
					switch(ch){
						case 'a':{
							giamBubbleSort(product,&n);
							outProduct(product,n);
							break;
						}
						case 'b':{
							tangBubble(product,&n);
							outProduct(product,n);
							break;
						}
						default:
							printf("\nLua chon khong hop le!");
					}					
				}				
				printf("\nNhan Enter de tiep tuc...");
				getchar();				
				break;
			}
			case 6:{
				int index = linearSearch(product,n);
				if(index==-1){
					printf("\nKhong tim thay don hang do!");
				}else{
					printf("\nDa tim thay san pham do o MA: %s !",product[index].code);
					printf("\nTen khach hang: %s",product[index].nameCustomer);
					printf("\nNgay dat hang: %d/%d/%d",product[index].day.day,product[index].day.month,product[index].day.year);
					printf("\nTong tien: %.2f",product[index].price);
					printf("\nTrang thai: %s",product[index].trangThai);
				}
				printf("\nNhan Enter de tiep tuc...");
				getchar();				
				break;
			}
			case 7:{
				printf("\nCam on ban da su dung dich vu!");
				exit(0);
				break;
			}
			default:{
				printf("\nLua chon cua ban khong hop le!");
				break;
			}
		}
		
	} while(1);
return 0;
}

