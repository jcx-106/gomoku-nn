#include"train.h"
#include"legal.h"
int lastround(){
	FILE*f=fopen("nn_log.csv","r");
	if(!f) return 0;
	int r=-1,m;
	char b[256];
	while(fgets(b,256,f))
		if(sscanf(b,"%d,",&m)==1)
			r=m;
	fclose(f);
	return r<0? 0:r;
}
int main(){
	srand((unsigned)time(0));
	init();
	if(loadw()) printf("已读入 nn.w\n");
	else printf("没找到 nn.w，随机初始化\n");
	if(!check()){
		printf("梯度自检没过，不训练\n");
		exit(1);
	}
	printf("梯度自检过了，开始训练\n");
	char buf[64];
	double lr=.05;
	int G=50,E1=100,E2=20,L1=5,L2=5,CY=0;
	printf("学习率 [默认0.05]：");
	if(fgets(buf,64,stdin) && atof(buf)>0)
		lr=atof(buf);
	printf("每轮自对弈局数 [默认50]：");
	if(fgets(buf,64,stdin) && atoi(buf)>0)
		G=atoi(buf);
	printf("随机对手评估局数 [默认100]：");
	if(fgets(buf,64,stdin) && atoi(buf)>0)
		E1=atoi(buf);
	printf("贪心/AB2/AB3 各评估局数 [默认20]：");
	if(fgets(buf,64,stdin) && atoi(buf)>0)
		E2=atoi(buf);
	printf("每周期 legal 轮数 [默认5]：");
	if(fgets(buf,64,stdin) && atoi(buf)>=0)
		L1=atoi(buf);
	printf("每周期 train 轮数 [默认5]：");
	if(fgets(buf,64,stdin) && atoi(buf)>=0)
		L2=atoi(buf);
	printf("跑几个周期（0 = 一直跑）：");
	if(fgets(buf,64,stdin))
		CY=atoi(buf);
	if(L1+L2<=0){
		printf("legal 和 train 都是 0 轮，没得跑\n");
		exit(1);
	}
	printf("自对弈：先选网络首选，已占格就压一下，再从空格里按概率抽；legal 只修首选，train 胜方 +lr、负方 -lr\n");
	printf("评估：随机 %d 局，贪心/AB2/AB3 各 %d 局，黑白交替\n",E1,E2);
	printf("周期：先 %d 轮 legal，再 %d 轮 train，",L1,L2);
	printf(CY>0? "跑完就停\n":"一直跑，按 Esc 停\n");
	printf("Esc 停，+ 加 lr，- 减 lr\n");
	int r=lastround(),stop=0,cy=0;
	FILE *lg=fopen("nn_log.csv",(r? "a":"w"));
	if(!r)
		fprintf(lg,"round,prog,black,white,draw,evalwin,evallose,evaldraw,evalill,steps,ill,rate,gwin,glose,gdraw,awin2,alose2,adraw2,awin3,alose3,adraw3\n");
	while(!stop){
		int i;
		cy++;
		for(i=0;i<L1 && !stop;i++)
			stop=leg::round1(lr,G,E1,E2,2,r,lg);
		for(i=0;i<L2 && !stop;i++)
			stop=tra::round1(lr,G,E1,E2,1,r,lg);
		if(CY>0 && cy>=CY) break;
	}
	fclose(lg);
	printf("停了，当前第 %d 轮\n",r);
	printf("nn.w 已保存，可以接着跑\n");
	system("pause");
}
