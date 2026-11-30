#include "stdio.h"
#include "stdlib.h"
#include "string.h"
typedef struct {
	char hoten[30];
	int masv;
	float diemtb;
}Data;

typedef struct tagNode{
	Data infor;
	struct tagNode *next,*prev;
}Node;

typedef struct{
	Node *pHead;
	Node *pTail;
	int spt;
}DList;

void initList(DList *L){
	L->pHead = NULL;
	L->pTail = NULL;
	L->spt = 0;
}
void nhap(Data *x){
    printf("Nhap ma sv: ");
    scanf("%d", &(x->masv));
    if(x->masv > 0){
        printf("Nhap họ và tên: ");
        scanf("%s", (x->hoten));
        printf("Nhap diem mon tb: ");
        scanf("%f", &(x->diemtb));
    }
}
void in(Data x){
    printf("Ten: %s, Ma: %d, Diem trung binh: %.2f\n", 
            x.hoten, x.masv, x.diemtb);
}

int emptyList(DList L){
	return(L.spt==0);
}

void insert_Head(DList *L,Data x){
	Node *pp;
	pp = (Node*)malloc(sizeof(Node));
	if(pp==NULL) return;	
	pp->infor = x;
	pp->next = NULL;
	pp->prev = NULL;
	if(emptyList(*L)){
		L->pHead = pp;
		L->pTail = pp;
	}else{
		L->pHead->prev = pp;
		pp->next = L->pHead;
		L->pHead = pp;
	}
	L->spt++;
}

void insert_Tail(DList *L,Data x){
	Node *pp;
	pp = (Node*)malloc(sizeof(Node));
	if(pp==NULL) return;
	pp->infor = x;
	pp->next = NULL;
	pp->prev = NULL;
	if(emptyList(*L)){
		L->pHead =pp;
		L->pTail = pp;
	}else{
		L->pTail->next = pp;
		pp->prev = L->pTail;
		L->pTail = pp;
	}
	L->spt++;	
}

void insert_After(DList *L,Node *q,Data x){
	if(q==NULL) return;
	Node *pp = (Node*)malloc(sizeof(Node));
	if(pp==NULL) return;
	pp->infor = x;
	pp->prev = q;
	pp->next = q->next;
	if(q->next != NULL) q->next->prev = pp;
	q->next = pp;
	if(L->pTail == q) L->pTail = pp;
	L->spt++;
}

void del_Head(DList *L){
	if(emptyList(*L)) return;
	else{
		if(L->pHead == L->pTail){
			L->pHead = NULL;
			L->pTail = NULL;
		}
		L->pHead = L->pHead->next;
		L->pHead->next->prev = NULL;
	}
	L->spt--;
} 
void del_After(DList *L , Node *q){
	Node *pp;
	if(q==NULL) return;
	else{
		pp=q->next;
		q->next = pp->next;
		if(pp->next != NULL) pp->next->prev = q;
		free(pp);
		L->spt--;
		if(L->pTail==NULL || pp ==L->pTail){
			L->pTail = q;
		}
	}
}

void del_K(DList *L , char K[30]){
	Node *pp = L->pHead, *q;
	while(pp!=NULL && !strstr(pp->infor.hoten,K)){
		q=pp;
		pp=pp->next;
	}
	if(pp==NULL) return;
	else{
		if(pp==L->pHead) del_Head(L);
		else{
			q=pp->prev;
			del_After(L,q);
		}
	}
}
void processList(DList L){
    Node *pp = L.pHead;
    while( pp != NULL ){
        	in(pp->infor); //in dữ liệu trong node 
        	pp = pp->next;
    }
}
Node* timNut(DList L,int masv)
{
    Node *pp = L.pHead;
    while(pp!=NULL){
        if(pp->infor.masv == masv) return pp;  
        pp=pp->next;
    }
    return NULL;
}
int main(){
    DList L;
	int kt = 0;
	Data x;
	initList(&L); //tao ra 1 ds rong
	do{
	    printf("\nChuong trinh lam viec voi DSLK kep SV\n");
	    printf("\n1: Them nut vao dau danh sach");
	    printf("\n2: Them nut vao cuoi danh sach");
	    printf("\n3: Them nut vao sau mot nut khac trong danh sach");
	    printf("\n9: Duyet ds");
	    printf("\n0: Thoat");
	    printf("\nMoi ban chon: ");
	    int chon;
	    scanf("%d", &chon);
	    switch(chon){
	        case 1: 
	            printf("Nhap so thông tin sv can them\n");
	            nhap(&x);
	            if(x.masv > 0) 
                	insert_Head(&L, x);
            	break;
            case 2:	
	            printf("Nhap thong tin sinh vien can them\n");
				nhap(&x);
				if(x.masv>0){
					insert_Tail(&L,x);
				}
            	break;
            case 3:
			{
	            int ma;
				printf("Nhap mã sv của nút cần chèn phía sau: ");
				scanf("%d",&ma);
				Node *q = timNut(L,ma);
				if(q==NULL) printf("Khong tim thay sinh vien trong danh sach");
				else{
					printf("Nhap thong tin sinh vien can them\n");
					nhap(&x);
					if(x.masv>0){
						insert_After(&L,q,x);
					}
				}
				break;
			}
            case 9: 
                processList(L);
                break;    
            case 0: 
                printf("Bye bye\n");
	            kt = 1;
        }
	}while(kt==0); 
}
