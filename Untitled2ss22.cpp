#include <stdio.h>
#include<stdlib.h>
#include<string.h>
#define MAX 100

typedef struct{
	char name[50];
	char phoneNumber[15];
	char email[50];
}cont;

void contact(cont cont[],int *n){
	do{
		printf("\nNhap so lien he da co san: ");
		scanf("%d",n);
		getchar();
		if(*n<1 || *n>MAX){
			printf("Khong hop le!");
		}
	}while(*n<1 || *n>MAX);
	
	for(int i=0;i<*n;i++){
		printf("\nNhap Name %d: ",i+1);
		fgets(cont[i].name,50,stdin);
		cont[i].name[strcspn(cont[i].name,"\n")] = '\0';
		
		printf("Nhap phoneNumber %d: ",i+1);
		fgets(cont[i].phoneNumber,15,stdin);
		cont[i].phoneNumber[strcspn(cont[i].phoneNumber,"\n")] = '\0';
		
		printf("Nhap email %d: ",i+1);
		fgets(cont[i].email,15,stdin);
		cont[i].email[strcspn(cont[i].email,"\n")] = '\0';				
	}
}

void addContact(cont cont[],int *n){
	int pos;
	do{
	printf("\nNhap vi tri can them: ");
	scanf("%d",&pos);
	getchar();
	if(pos<1 || pos > *n){
		printf("\nVi tri them khong hop le!");
	}		
	}while(pos<1 || pos>*n);
    
    for(int i=*n-1;i>pos;i--){
    	cont[i] = cont[i-1];
	}
		printf("\nNhap new Name : ");
		fgets(cont[pos].name,50,stdin);
		cont[pos].name[strcspn(cont[pos].name,"\n")] = '\0';
		
		printf("Nhap phoneNumber : ");
		fgets(cont[pos].phoneNumber,15,stdin);
		cont[pos].phoneNumber[strcspn(cont[pos].phoneNumber,"\n")] = '\0';
		
		printf("Nhap email : ");
		fgets(cont[pos].email,15,stdin);
		cont[pos].email[strcspn(cont[pos].email,"\n")] = '\0';

	(*n)++;
	printf("\nDa them thanh cong!");
}

void outContact(cont cont[],int n){
	for(int i=0;i<n;i++){
		printf("\n-------Thong tin Contact %d------",i+1);
		printf("\nName Contact: %s",cont[i].name);
		printf("\nPhone: %s",cont[i].phoneNumber);
		printf("\nEmail: %s",cont[i].email);
	}
}

int linearSearch(cont cont[],int n,char name[]){
	for(int i=0;i<n;i++){
		if(strcmp(cont[i].name, name) == 0){
			return i;
		}
	}
	return -1;
}

int deleteContact(cont cont[],int *n){
	char name[50];
	getchar();
	printf("\nNhap TEN ban muon xoa: ");
	fgets(name,50,stdin);
	name[strcspn(name,"\n")] = '\0';
	
	int pos=-1;
	for(int i=0;i<*n;i++){
		if(strcmp(cont[i].name,name) == 0){
			pos = i;
			break;
		}
	}
	if(pos==-1){
		printf("\nKhong tim thay TEN can xoa!");
	}else{
		for(int i=pos;i<*n-1;i++){
			cont[i] = cont[i+1];
		}
		(*n)--;
	}
}

int main(){

	int n=0;
	cont cont[MAX];
	int choice;
	
	do{
	printf("\n-------MENU--------");
	printf("\n1.Them lien he moi");
	printf("\n2.Hien thi tat ca lien he");
	printf("\n3.Tim kiem theo ten");
	printf("\n4.Xoa lien he theo ten");
	printf("\n5.Thoat");
	printf("\nMoi ban nhap lua chon: ");
	scanf("%d",&choice);
	
	switch(choice){
		case 1:{
			contact(cont,&n);
			if(n==0){
				printf("Can nhap Contact: ");
			}else{
		    	addContact(cont,&n);				
			}

			break;
		}
		case 2:{
				outContact(cont,n);						
			break;
		}
		case 3:{
			char searchName[50];
			printf("\nNhap ten can tim kiem: ");
			getchar();
			fgets(searchName,50,stdin);
			searchName[strcspn(searchName,"\n")] = '\0';
			
		    int index = linearSearch(cont,n,searchName);
				if(index==-1){
				   	printf("\nKhong tim thay sach do!");
				}else{
    				printf("\nTim thay Contact:");
					printf("\nName: %s",cont[index].name);
					printf("\nPhone: %s",cont[index].phoneNumber);
					printf("\nEmail: %s",cont[index].email);
			    }		
			break;
		}
		case 4:{
			deleteContact(cont,&n);
			break;
		}
		case 5:{
			printf("\nThoat chuong trinh!");
			exit(0);
			break;
		}
		default:{
			printf("\nlua chon khong hop le!");
			break;
		}
	}

}while(1);
return 0;
}

