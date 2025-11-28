#include<stdio.h>
#include<string.h>
#include<ctype.h>
typedef struct{
	char name[50];
	char phoneNumber[11];
	double balance;
	int status;
}GuestInfo;
// ham check khoang trong va nhap chu cai cho nhap xuat
int checkNull(){
	char str[20];
	int isDigit;
	int i;
	int number;
	do{
		isDigit=1;
		fgets(str,sizeof(str),stdin);
		str[strcspn(str,"\n")]=0;
		if(str[0]=='\0'){
			printf("Vui long khong de trong.\n");
		}
		else{
			// check nhap chu hay so 
			for(i=0;i<strlen(str);i++){
				if(!isdigit(str[i])){
					isDigit=0;
					break;
				}
			}
			if(isDigit){
				number= atoi(str);
				return number;
			}
			else{
				printf("Vui long nhap mot so.\n");
			}
		}
	}while(1);
}
// ham check khoang trong va nhap chu cai cho lua chon
int checkToEnter(int maxChoice){
	char str[20];
	int isDigit;
	int i;
	int number;
	do{
		isDigit=1;
		fgets(str,sizeof(str),stdin);
		str[strcspn(str,"\n")]=0;
		if(str[0]=='\0'){
			printf("Vui long khong de trong.\n");
		}
		else{
			// check nhap chu hay so 
			for(i=0;i<strlen(str);i++){
				if(!isdigit(str[i])){
					isDigit=0;
					break;
				}
			}
			if(isDigit){
				number= atoi(str);
				if(number<1||number>maxChoice){
					printf("Vui long nhap trong khoang tu 1 den %d.\n",maxChoice);
				}
				else{
					return number;
				}
			}
			else{
				printf("Vui long nhap mot so.\n");
			}
		}
	}while(1);
}


// ham nhap chuoi

void inputInfo(char*suggest,char str[],int size){
	printf("%s",suggest);
	fgets(str,size+1,stdin);
	str[strcspn(str,"\n")]=0;
	if(str[0]==' '){
		str[strcspn(str," ")]=0;
	}
}

//1. ham nhap them thong tin khach hang     

void addNewGuestInfo(GuestInfo guestList[],int*lenght){
	int n;
	int i;
	printf("Nhap vao so thong tin khach hang muon them: ");
	n=checkNull();
		for(i=*lenght;i<*lenght+n;i++){	
			do{
				printf("ID: %d\n",i+1);
				
				inputInfo("Name: ",guestList[i].name,sizeof(guestList[i].name));
				
				inputInfo("Phone number: ",guestList[i].phoneNumber,sizeof(guestList[i].phoneNumber));	
				
				if (guestList[i].phoneNumber[0] == '\0' ||guestList[i].name[0] == '\0'){
					printf("Nguoi dung nhap thong tin sai. Xin moi nhap lai!\n");
				}
				if(isdigit(guestList[i].name[0])){
					printf("Nguoi dung nhap thong tin sai. Xin moi nhap lai!\n");
					printf("Ten nguoi dung phai la cac chu cai.\n");
				}
				if(!isdigit(guestList[i].phoneNumber[0])){
					printf("Nguoi dung nhap thong tin sai. Xin moi nhap lai!\n");
					printf("So dien thoai phai la cac chu so.\n");
				}
			}while(guestList[i].phoneNumber[0] == '\0' ||guestList[i].name[0] == '\0'||isdigit(guestList[i].name[0])||!isdigit(guestList[i].phoneNumber[0]));
			guestList[i].balance=0;
			guestList[i].status=1;
		}
	*lenght+=n;
	
}
// ham nhap ID

void idInput(int*id,int lenght){
	do{
		printf("moi nguoi dung nhap vao ID: ");
		*id=checkNull();
		if(*id<1||*id>lenght){
			printf("Loi khong tim thay tai khoan.\nVui long Nhap Lai.\n");
		}
	}while(*id<1||*id>lenght);	
	(*id)--;
}

//2. ham update thong tin khach hang

void updateGuestInfo(GuestInfo guestList[],int lenght){
	int i;
	int isValid;
	int id;
	idInput(&id,lenght);
	char newInfo[50];
	
	//update name
	
	inputInfo("New name: ",newInfo,sizeof(newInfo));
	if(newInfo[0]!='\0'){
		strcpy(guestList[id].name,newInfo);
	}
	
	//update phone number
	
	do{
		isValid=0;
		inputInfo("New phone number: ",newInfo,sizeof(newInfo));
		for(i=0;i<lenght;i++){
			if(strlen(guestList[i].phoneNumber)==0){
				continue;
			}
			if(strcmp(guestList[i].phoneNumber,newInfo)==0){
				printf("So dien thoai da bi trung.\nVui long nhap lai so dien thoai.\n");
				isValid=1;
				break;
			}
		}
	}while(isValid);
	if(newInfo[0]!='\0'){
		strcpy(guestList[id].phoneNumber,newInfo);
	}
	printf("Update thanh cong.\n");
}


//3. Khoa/xoa tai khoan


// khoa tai khoan
void lockAccount(GuestInfo guestList[],int lenght){
	int id;
	char confirm;
	idInput(&id,lenght);
	printf("ID: %d||Name: %s||Phone number: %s||Balance: %f||Status: %d\n",id+1,guestList[id].name,guestList[id].phoneNumber,guestList[id].balance,guestList[id].status);
	printf("Ban chac chan muon khoa tai khoan khong ?.\nY/N: ");
	scanf("%c",&confirm);
	getchar();
	if(confirm=='y'||confirm=='n'){
		confirm-=32;
	}
	switch(confirm){
		case 'Y':
			guestList[id].status=0;
			printf("Khoa tai khoan thanh cong.\n");
			break;
		case 'N':
			printf("Xac nhan khong khoa tai khoan.\n");
			break;
		default:
			printf("Chi khi ban nhap 'Y' hoac 'y' tai khoan moi khoa.\nXin cam on.\n");
			break;
	}
}
// xoa tai khoan 
void deleteAccount(GuestInfo guestList[],int*lenght){
	int id;
	char confirm;
	int i;
	idInput(&id,*lenght);
	printf("ID: %d||Name: %s||Phone number: %s||Balance: %f||Status: %d\n",id+1,guestList[id].name,guestList[id].phoneNumber,guestList[id].balance,guestList[id].status);
	printf("Ban chac chan muon xoa tai khoan khong ?.\nY/N: ");
	scanf("%c",&confirm);
	getchar();
	if(confirm=='y'||confirm=='n'){
		confirm-=32;
	}
	switch(confirm){
		case 'Y':
			for(i=id;i<*lenght;i++){
				guestList[i]=guestList[i+1];
			}
			(*lenght)--;
			printf("Xoa tai khoan thanh cong.\n");
			break;
		case 'N':
			printf("Xac nhan khong xoa tai khoan.\n");
			break;
		default:
			printf("Chi khi ban nhap 'Y' hoac 'y' tai khoan moi xoa.\nXin cam on.\n");
			break;
		}
}
// 4. Tim kiem tai khoan

// tim theo id
void searchAccountById(GuestInfo guestList[],int lenght){
	int id;
	idInput(&id,lenght);
	printf("ID: %d||Name: %s||Phone number: %s||Balance: %f||Status: %d\n",id+1,guestList[id].name,guestList[id].phoneNumber,guestList[id].balance,guestList[id].status);
}
// tim theo ten

int searchAccountByName(GuestInfo guestList[],int lenght){
	char nameToSearch[50];
	int i;
	inputInfo("Name want search: ",nameToSearch,sizeof(nameToSearch));
	for(i=0;i<lenght;i++){
		if(strcmp(guestList[i].name,nameToSearch)==0){
			return i;
		}
	}
	return -1;
}
// 5. Hien thi thong tin theo trang;

// show menu
void menuShowAccount(GuestInfo guestList[],int lenght){
	printf("Moi nguoi dung nhap vao so tai khoan tren 1 trang: ");
	int accountPerPage;
	while(1){
		accountPerPage=checkNull();
		if(accountPerPage>lenght){
			printf("So tai Khoan tren mot trang can phai bang do dai danh sach.\nVui long nhap lai.\n");
		}
		else{
			break;
		}
	}
	int maxPage=(lenght/accountPerPage);
	if(lenght%accountPerPage!=0){
		maxPage++;
	}
	int i;
	int maxAccountPerPage;
	int currentIndex;
	int choice;
	do{
		printf("\n----------SHOW ACCOUNT MENU---------\n");
		for(i=1;i<=maxPage;i++){
			printf("%d. Trang thu %d.\n",i,i);
		}
		printf("%d. Thoat.\n",maxPage+1);
		printf("lua chon cua ban la: ");
		choice=checkToEnter(maxPage+1);
		if(choice!=maxPage+1){
			maxAccountPerPage=choice*accountPerPage;
			currentIndex=(choice-1)*accountPerPage;
			if(maxAccountPerPage>lenght){
				maxAccountPerPage=lenght;
			}
			for(i=currentIndex;i<maxAccountPerPage;i++){
				printf("ID: %d||Name: %s||Phone number: %s||Balance: %f||Status: %d\n",i+1,guestList[i].name,guestList[i].phoneNumber,guestList[i].balance,guestList[i].status);
			}
		}
			
	}while(choice!=maxPage+1);
}
 //6. sap xep danh sach
 
 // sap xep giam dan theo so du
void sortGuestListByBalance(GuestInfo guestList[],int lenght){
	int i,j;
	GuestInfo temp;
	for(i=0;i<lenght;i++){
		for(j=0;j<lenght-1-i;j++){
			if(guestList[j].balance<guestList[j+1].balance){
				temp=guestList[j];
				guestList[j]=guestList[j+1];
				guestList[j+1]=temp;
			}
		}
	}
	printf("Da sap xep thanh cong.\n");
}
// Sap xep theo thu tu tu A-Z
void sortGuestListByName(GuestInfo guestList[], int lenght) {
    int i, j;
    GuestInfo temp;
    for(i = 0; i < lenght - 1; i++) {
        for(j = i + 1; j < lenght; j++) {
            if(strcmp(guestList[i].name, guestList[j].name) > 0) {
                temp = guestList[i];
                guestList[i] = guestList[j];
                guestList[j] = temp;
            }
        }
    }
    printf("Da sap xep theo ten tu A-Z.\n");
}
int main(){
	int choice,choice_2,choice_3,choice_4;
	int lenght;
	GuestInfo guestList[100]={{"Nguyen Van A", "0123456789", 1000000, 1},
    {"Tran Thi B", "0987654321", 250000, 1},
    {"Le Van C", "0912345678", 500000, 1},
    {"Pham Thi D", "0933557799", 1200000, 1},
    {"Hoang Van E", "0901122334", 300000, 1},

    {"Nguyen Thi F", "0922334455", 750000, 1},
    {"Vo Van G",    "0945566778", 2000000, 1},
    {"Do Thi H",    "0977889900", 650000, 1},
    {"Bui Van I",   "0966677889", 820000, 1},
    {"Dang Thi J",  "0955544332", 910000, 1},

    {"Pham Van K",  "0933445566", 400000, 1},
    {"Tran Thi L",  "0911002200", 1700000, 1},
    {"Le Van M",    "0944221100", 200000, 1},
    {"Nguyen Thi N","0977445566", 630000, 1},
    {"Vo Van O",    "0988112233", 450000, 1},

    {"Do Thi P",    "0998877665", 2300000, 1},
    {"Bui Van Q",   "0932114455", 150000, 1},
    {"Dang Thi R",  "0912998877", 470000, 1},
    {"Le Van S",    "0909090909", 910000, 1},
    {"Nguyen Thi T","0989988776", 720000, 1}
	};
	lenght=20;
	int isEnter=0;
	int resultOfSearch;
	int maxChoice;
	do{
		printf("\n----------MAIN MENU---------\n");
		printf("1. Them mot tai khoan\n");
		printf("2. Cap nhat thong tin\n");
		printf("3. Khoa/xoa tai khoan\n");
		printf("4. Tim kiem tai khoan(ID/Ten).\n");
		printf("5. Hien thi.\n");
		printf("6. Sap Xep.\n");
		printf("7. Thoat.\n");
		printf("Lua chon cua ban la: \n");
		maxChoice=7;
		choice=checkToEnter(maxChoice);
		switch(choice){
			case 1:
				addNewGuestInfo(guestList,&lenght);
				isEnter=1;
				break;
			case 2:
				if(!isEnter){
					printf("vui long nhap thong tin khach hang truoc khi dung cac chuc nang khac.\n");
					break;
				}
				updateGuestInfo(guestList,lenght);
				break;
			case 3:
				if(!isEnter){
					printf("vui long nhap thong tin khach hang truoc khi dung cac chuc nang khac.\n");
					break;
				}
				do{
					printf("\n----------ACCOUNT OPERATION MENU---------\n");
					printf("1. Khoa tai khoan\n");
					printf("2. Xoa tai khoan\n");
					printf("3. Thoat\n");
					printf("Lua chon cua ban la: ");
					maxChoice=3;
					choice_3=checkToEnter(maxChoice);
					switch(choice_3){
						case 1:
							lockAccount(guestList,lenght);
							break;
						case 2: 
							deleteAccount(guestList,&lenght);
							break; 
					}			
				}while(choice_3!=3);
				break;
			case 4:
				if(!isEnter){
					printf("vui long nhap thong tin khach hang truoc khi dung cac chuc nang khac.\n");
					break;
				}
				do{
					printf("\n----------SEARCH MENU---------\n");
					printf("1. Tim kiem theo id.\n");
					printf("2. Tim kiem theo ten.\n");
					printf("3. Thoat.\n");
					printf("Lua chon cua ban la: ");
					maxChoice=3;
					choice_2=checkToEnter(maxChoice);
					switch(choice_2){
						case 1:
							searchAccountById(guestList,lenght);
							break;
						case 2:
							resultOfSearch=searchAccountByName(guestList,lenght);
							if(resultOfSearch==-1){
								printf("Khong tim thay tai khoan co ten phu hop.\n");
							}
							else{
								printf("ID: %d||Name: %s||Phone number: %s||Balance: %f||Status: %d\n",resultOfSearch+1,guestList[resultOfSearch].name,guestList[resultOfSearch].phoneNumber,guestList[resultOfSearch].balance,guestList[resultOfSearch].status);
							
							}
							break;
					}
				}while(choice_2!=3);
				break;
			case 5:
				menuShowAccount(guestList,lenght);
				break;
			case 6: 
				do{
					printf("\n----------SORT MENU---------\n");
					printf("1. Sap xep theo so du giam dan.\n");
					printf("2. Sap xep theo ten tu A-Z.\n");
					printf("3. Thoat.\n");
					printf("Lua chon cua ban la: ");
					maxChoice=3;
					choice_4=checkToEnter(maxChoice);
					switch(choice_4){
						case 1: 
							sortGuestListByBalance(guestList,lenght);
							break;
						case 2:
							sortGuestListByName(guestList,lenght);
							break;
					}
				}while(choice_4!=3);
			
				break;
		}
	}while(choice!=7);
	return 0;
}
