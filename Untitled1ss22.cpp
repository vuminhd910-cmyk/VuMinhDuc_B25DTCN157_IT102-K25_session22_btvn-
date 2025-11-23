#include <stdio.h>
#include<stdlib.h>
#include<string.h>
#define MAX 100
    typedef struct student{
    	char name[50];
    	int age;
    	float grade;
	}stu;

float average(struct student stu[],int n){
	float sum = 0;
	for(int i=0;i<n;i++){
		sum = sum + stu[i].grade;
	}
	return sum/n;
}

int main(){
	int n=0;
	stu stu[MAX];
	int choice;
	float sum=0;
	
	do{
	system("cls");
	printf("\n-------MENU--------");
	printf("\n1.Nhap thong tin hoc sinh");
	printf("\n2.Hien thi thong tin cua hoc sinh");
	printf("\n3.Diem trung binh cua tat ca hoc sinh");
	printf("\n4.Thoat");
	printf("\nMoi ban nhap lua chon: ");
	scanf("%d",&choice);		
	
	switch(choice){
		case 1:{
			do{
			printf("\nNhap so luong hoc sinh: ");
			scanf("%d",&n);
			getchar();
			if(n<1 || n>100){
				printf("\nSo hoc sinh nhap khong hop le!");
			}				
			}while(n<1 || n>100);
			
			for(int i=0;i<n;i++){
				printf("\nNhap ten sinh vien %d: ",i+1);
				fgets(stu[i].name,50,stdin);
				stu[i].name[strcspn(stu[i].name,"\n")] = '\0';
				
				printf("Nhap tuoi sinh vien %d: ",i+1);
				scanf("%d",&stu[i].age);
				getchar();
				
				printf("Nhap Diem sinh vien %d: ",i+1);
				scanf("%f",&stu[i].grade);
				getchar();
			}
			break;
		}
		case 2:{
			if(n==0){
				printf("\nLoi.Can chon case 1 de nhap truoc");
				getchar();
			}else{
				for(int i=0;i<n;i++){
            	printf("\n------Hoc sinh %d-----",i+1);
            	printf("\nName: %s",stu[i].name);
            	printf("\nAge: %d",stu[i].age);
            	printf("\nGrade: %.2f",stu[i].grade);
 			    getchar();           	
			}
			}	
			printf("\nNhan Enter de tiep tuc...");	
			getchar();
			break;
		}
		case 3:{
			if(n==0){
				printf("\nLoi.Can chon case 1 de nhap truoc");
				getchar();
			}else{
				average(stu,n);
				printf("\nDiem trung binh cua tat ca sinh vien: %.2f",average(stu,n));
				getchar();
			}
			printf("\nNhan Enter de tiep tuc...");		
			getchar();	
			break;
		}
		case 4:{
			printf("\nThoat chuong trinh");
			exit(0);
			break;
		}
		default:
			printf("\nLua chon khong hop le!");
	}
	
	
	}while(1);
return 0;
}

