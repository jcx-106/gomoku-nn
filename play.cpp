#include"nn.h"
#include<conio.h>
#include<string.h>
#ifdef _WIN32
#define cls() system("cls")
#else
#define cls() system("clear")
#endif
const int N=15;
const int BLACK=1,WHITE=2;
int bd[N*N];
char msg[128];
int winp(int p,int r,int c){
	int dr[4]={0,1,1,1},dc[4]={1,0,1,-1};
	for(int d=0;d<4;d++){
		int cnt=1;
		for(int s=-1;s<=1;s+=2){
			for(int k=1;;k++){
				int nr=r+dr[d]*k*s,nc=c+dc[d]*k*s;
				if(nr<0 || nr>=N || nc<0 || nc>=N || bd[nr*N+nc]!=p)
					break;
				cnt++;
			}
		}
		if(cnt>=5) return 1;
	}
	return 0;
}
void encode(){
	for(int i=0;i<IN;i++)
		x[i]=0;
	for(int i=0;i<N*N;i++){
		if(bd[i]==BLACK) x[i]=1;
		else if(bd[i]==WHITE) x[N*N+i]=1;
	}
}
int argmax(){
	int b=0;
	for(int i=1;i<OUT;i++)
		if(p[i]>p[b])
			b=i;
	return b;
}
int pickmove(int *il){
	encode();
	fwd();
	int k=argmax();
	if(bd[k]){
		(*il)++;
	}
	setmask(bd);
	fwdm2();
	int i;
	double s=0,r=rand()*1.0/RAND_MAX,c=0;
	for(i=0;i<OUT;i++)
		if(bd[i]==0) s+=p[i];
	if(s<=0) return -1;
	r*=s;
	for(i=0;i<OUT;i++)
		if(bd[i]==0){
			c+=p[i];
			if(r<c) return i;
		}
	return -1;
}
void show(){
	cls();
	printf("五子棋  你执黑  棋盘 %d*%d\n\n",N,N);
	printf("%s\n\n    ",msg);
	for(int j=0;j<N;j++)
		printf("%-3d",j+1);
	printf("\n");
	for(int i=0;i<N;i++){
		printf("%2d  ",i+1);
		for(int j=0;j<N;j++){
			if(bd[i*N+j]==BLACK) printf(" X ");
			else if(bd[i*N+j]==WHITE) printf(" O ");
			else printf("＋ ");
		}
		printf("\n");
	}
	printf("\n输入 行 列（1-%d）；X 你，O 网络\n",N);
}
int main(){
	int i,r,c;
	srand((unsigned)time(0));
	init();
	if(!loadw()){
		printf("没找到 nn.w，先运行 cycle.exe 训练\n");
		system("pause");
		exit(0);
	}
	for(i=0;i<N*N;i++) bd[i]=0;
	strcpy(msg,"开局");
	while(1){
		show();
		printf("\n你下：");
		scanf("%d %d",&r,&c);
		if(r<1 || r>N || c<1 || c>N){
			strcpy(msg,"坐标越界，重输");
			continue;
		}
		r--,c--;
		if(bd[r*N+c]){
			strcpy(msg,"这里有棋子，重输");
			continue;
		}
		bd[r*N+c]=BLACK;
		if(winp(BLACK,r,c)){
			sprintf(msg,"你下 %d,%d，五子连珠",r+1,c+1);
			show();
			printf("\n你赢了\n");
			break;
		}
		int il=0,pos=pickmove(&il);
		if(pos<0){
			strcpy(msg,"棋盘满了，平局");
			show();
			printf("\n棋盘满了，平局\n");
			break;
		}
		bd[pos]=WHITE;
		if(il)
			sprintf(msg,"你下 %d,%d；网络首选踩了已有棋子，改下 %d,%d",r+1,c+1,pos/N+1,pos%N+1);
		else
			sprintf(msg,"你下 %d,%d；网络下 %d,%d",r+1,c+1,pos/N+1,pos%N+1);
		if(winp(WHITE,pos/N,pos%N)){
			show();
			printf("\n网络五子连珠，你输了\n");
			break;
		}
	}
	system("pause");
}
