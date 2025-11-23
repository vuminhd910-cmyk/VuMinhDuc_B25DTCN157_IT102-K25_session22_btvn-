#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#define MAX 100
typedef struct BirthdayStruct{
	int day,month,year;
}Birthday;

typedef struct StudentStruct{
	char stuId[10],fullName[50];
	Birthday birthday;
	char address[100],phone[15];
}Student;

Student listStudent[MAX];
int n_students = 0;

void addStudent();
int studentExisted(char stuId[]);
int validateBirthday(int day, int month, int year);

void displayStudents();
void deleteStudent();
void updateStudent();
void sortingStudents(int orderType);
void function5();
void findStudent();

int main(){
	int choose;		
	while(1){
		system("cls");
		printf("------ MENU --------");
		printf("\n1. Them moi 1 sinh vien");
		printf("\n2. Hien thi thong tin sinh vien");
		printf("\n3. Xoa sinh vien theo ma");
		printf("\n4. Cap nhat thong tin sinh vien theo ma");
		printf("\n5. Sap xep sinh vien theo ho ten");
		printf("\n6. Tim kiem sinh vien");
		printf("\n7. Thoat");
		printf("\nMoi chon: ");
		scanf("%d",&choose);
		switch(choose){
			case 1:
				addStudent();
				break;
			case 2:
				displayStudents();
				break;
			case 3:
				deleteStudent();
				break;
			case 4:
				updateStudent();
				break;
			case 5:
				function5();
				break;
			case 6:
				findStudent();
				break;
			case 7:
				printf("\nXin chao, hen gap lai!");
				fflush(stdin);
				getchar();
				exit(0);
			default:
				printf("\nLoi - Khong chon tu 1 den 7");
		}
	}
}

void addStudent(){
	if(n_students>MAX){
		printf("\nDanh sach da day!");
		return;
	}
	Student s;
	fflush(stdin);
	do{
		printf("Nhap ma sinh vien: ");
		gets(s.stuId);
		if(strcmp(s.stuId," ")==0){
			printf("\nMa sinh vien khong duoc de trong!");
		}
		if(studentExisted(s.stuId)==1){
			printf("\nMa sinh vien da ton tai!");
		}
	}while(strcmp(s.stuId," ")==0 || studentExisted(s.stuId)==1);
	
	do{
		printf("Nhap ho ten sinh vien: ");
		gets(s.fullName);
		if(strcmp(s.fullName," ")==0){
			printf("\nHo ten sinh vien khong duoc de trong!");
		}
	}while(strcmp(s.fullName," ")==0);	
	
	do{
		printf("Nhap ngay sinh: ");
		scanf("%d",&s.birthday.day);
		printf("Nhap thang sinh: ");
		scanf("%d",&s.birthday.month);
		printf("Nhap nam sinh: ");
		scanf("%d",&s.birthday.year);
		if(validateBirthday(s.birthday.day,s.birthday.month,s.birthday.year)==0){
			printf("\nNhap lai ngay sinh\n");
		}
	}while(validateBirthday(s.birthday.day,s.birthday.month,s.birthday.year)==0);
	
	do{
		printf("Nhap dia chi sinh vien: ");
		fflush(stdin);
		gets(s.address);
		if(strcmp(s.address," ")==0){
			printf("\nDia chi sinh vien khong duoc de trong!");
		}
	}while(strcmp(s.address," ")==0);
	
	do{
		printf("Nhap so dien thoai cua sinh vien: ");
		gets(s.phone);
		if(strcmp(s.phone," ")==0){
			printf("\nSo dien thoai cua sinh vien khong duoc de trong!");
		}
	}while(strcmp(s.phone," ")==0);
	
	listStudent[n_students] = s;
	n_students++;
	printf("\nDa them moi sinh vien vao danh sach!");
	fflush(stdin);
	getchar();
}

int studentExisted(char stuId[]){
	for(int i=0;i<n_students;i++){
		if(strcmp(listStudent[i].stuId,stuId)==0){
			return 1;
		}
	}
	return 0;
}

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

void displayStudents(){
	printf("\nDanh sach sinh vien!\n");
	for(int i=1;i<=98;i++){
		printf("-");
	}
	printf("\n|%-7s|%-25s|%-15s|%-30s|%-15s|\n","Ma SV","Ho va ten","Ngay sinh","Dia chi","So DT");
	for(int i=1;i<=98;i++){
		printf("-");
	}
	for(int i=0;i<n_students;i++){
		Student s = listStudent[i];
		printf("\n|%-7s|%-25s|%-2d/%-2d/%-9d|%-30s|%-15s|\n",s.stuId,s.fullName,s.birthday.day,s.birthday.month,s.birthday.year,s.address,s.phone);
		for(int i=1;i<=98;i++){
			printf("-");
		}
	}
	fflush(stdin);
	getchar();
}

void deleteStudent(){
	char stuId[10];
	printf("Nhap ma sinh vien can xoa: ");
	fflush(stdin);
	gets(stuId);
	
	if(studentExisted(stuId)==0){
		printf("\nMa sinh vien khong ton tai!");
	}else{
		for(int i=0;i<n_students;i++){
			if(strcmp(listStudent[i].stuId,stuId)==0){
				for(int j=i;j<n_students-1;j++){
					listStudent[j] = listStudent[j+1];
				}
				n_students--;
				printf("\nDa xoa sinh vien co ma: %s",stuId);
			}
		}
	}
	fflush(stdin);
	getchar();
}

void updateStudent(){
	Student s;
	fflush(stdin);
	printf("Nhap ma sinh vien can cap nhat: ");
	gets(s.stuId);
	if(studentExisted(s.stuId)==0){
		printf("\nMa sinh vien khong ton tai!");
	}else{
		do{
			printf("Nhap ho ten sinh vien cap nhat: ");
			gets(s.fullName);
			if(strcmp(s.fullName," ")==0){
				printf("\nHo ten sinh vien khong duoc de trong!");
			}
		}while(strcmp(s.fullName," ")==0);	
		
		do{
			printf("Nhap ngay sinh sinh vien cap nhat: ");
			scanf("%d",&s.birthday.day);
			printf("Nhap thang sinh sinh vien cap nhat: ");
			scanf("%d",&s.birthday.month);
			printf("Nhap nam sinh sinh vien cap nhat: ");
			scanf("%d",&s.birthday.year);
			if(validateBirthday(s.birthday.day,s.birthday.month,s.birthday.year)==0){
				printf("\nNhap lai ngay sinh\n");
			}
		}while(validateBirthday(s.birthday.day,s.birthday.month,s.birthday.year)==0);
		
		do{
			printf("Nhap dia chi sinh vien cap nhat: ");
			fflush(stdin);
			gets(s.address);
			if(strcmp(s.address," ")==0){
				printf("\nDia chi sinh vien khong duoc de trong!");
			}
		}while(strcmp(s.address," ")==0);
		
		do{
			printf("Nhap so dien thoai cua sinh vien cap nhat: ");
			gets(s.phone);
			if(strcmp(s.phone," ")==0){
				printf("\nSo dien thoai cua sinh vien khong duoc de trong!");
			}
		}while(strcmp(s.phone," ")==0);
		
		int success = 0;
		for(int i=0;i<n_students;i++){
			if(strcmp(listStudent[i].stuId,s.stuId)==0){
				success = 1;
				listStudent[i] = s;
				break;
			}
		}
		if(success==1){
			printf("\nDa cap nhat sinh vien co ma: %s",s.stuId);
		}else{
			printf("\nKhong cap nhat sinh vien co ma: %s",s.stuId);
		}
	}
	fflush(stdin);
	getchar();
}

void function5(){
	int noBack = 1;
	int chooseSorting;
	while(noBack){
		printf("\nChon kieu sap xep");
		printf("\n1. Tang dan");
		printf("\n2. Giam dan");
		printf("\n3. Tro lai");
		printf("\nHay chon: ");
		scanf("%d",&chooseSorting);
		switch(chooseSorting){
			case 1:
				sortingStudents(1);
				break;
			case 2:
				sortingStudents(2);
				break;
			case 3:
				noBack = 0;
				break;
			default:
				printf("\nLoi - Khong chon tu 1 den 3");
							
		}
	}
}

void sortingStudents(int orderType){
	Student s;
	for(int i=0;i<n_students;i++){
		for(int j=0;j<n_students-1-i;j++){
			switch(orderType){
				case 1:
					if(strcmp(listStudent[j].fullName,listStudent[j+1].fullName)>0){
						s = listStudent[j];
						listStudent[j] = listStudent[j+1];
						listStudent[j+1] = s;
					}
					break;
				case 2:
					if(strcmp(listStudent[j].fullName,listStudent[j+1].fullName)<0){
						s = listStudent[j];
						listStudent[j] = listStudent[j+1];
						listStudent[j+1] = s;
					}
					break;
			}
		}
	}
	printf("\nDanh sach sap xep:\n");
	displayStudents();
}

void findStudent(){
	Student s;
	printf("\nNhap ma sinh vien can tim: ");
	fflush(stdin);
	gets(s.stuId);
	if(studentExisted(s.stuId)==0){
		printf("\nSinh vien khong co trong danh sach!");
	}else{
		for(int i=0;i<n_students;i++){
			if(strcmp(listStudent[i].stuId,s.stuId)==0){
				s = listStudent[i];
				break;
			}
		}
		printf("\nTim thay sinh vien co ma: %s",s.stuId);
		printf("\nHo ten: %s",s.fullName);
		printf("\nNgay sinh: %d/%d/%d",s.birthday.day,s.birthday.month,s.birthday.year);
		printf("\nDia chi: %s",s.address);
		printf("\nSo dien thoai: %s",s.phone);
	}
	fflush(stdin);
	getchar();
}
