#include<iostream>
#include<cmath>
#include<cstdio>
#include<cstring>
#include<string>
#include<vector>
#include<map>
#include<algorithm>
#include<queue>
#include<windows.h> 
#include<time.h> 
using namespace std;
int n,cnt=0,sum=0,x1=0,language;
bool flag;
long long sj;
int h,ch,cch,s,x;
int c[4][6];
int symbolScore(char ch) {
    switch(ch){
        case 'X': case '+': return 2;
        case 'O': case '@': return 3;
        case '#': case '$': return 5;
        case '7':           return 7;
        default: return 0;
    }
}int H(){
	int cnt=0,a,maxx=0,b,ans=0;
	for(int i=1;i<=3;i++){
		for(int j=1;j<=3;j++){
			a=c[i][j];
			int k=j;
			while(c[i][k]==a&&k<=5){
				k++;
				cnt++;
			}if(cnt>=3){
				maxx=max(maxx,cnt);
				b=a;
			}cnt=0;
		}if(maxx==3){
			h+=1;
			ans+=symbolScore(b);
		}if(maxx==4){
			ch+=1;
			ans+=2*symbolScore(b);
		}if(maxx==5){
			cch+=1;
			ans+=3*symbolScore(b);
		}maxx=0;
	}return ans;
}int S(){
	int a,ans=0;
	for(int i=1;i<=5;i++){
		a=c[1][i];
		bool f=0;
		for(int j=2;j<=3;j++){
			if(c[j][i]!=a){
				f=1;
				break;
			}
		}if(!f){
			s+=1;
			ans+=symbolScore(a);
		}
	}return ans;
}int X(){
	int cnt=0,a,ans=0;
	for(int i=1;i<=3;i++){
		if((c[1][i]==c[2][i+1])&&(c[2][i+1]==c[3][i+2])){
			x+=1;
			a=c[i][1];
			ans+=symbolScore(a);
		}
	}for(int i=3;i<=5;i++){
		if((c[1][i]==c[2][i-1])&&(c[2][i-1]==c[3][i-2])){
			x+=1;
			a=c[i][1];
			ans+=symbolScore(a);
		}
	}return ans;
}
int main(){
	srand(time(0));
	printf("language/语言:1.English   2.简体中文\n");
	scanf("%d",&language);
	if(language==1){
		flag=1;
		printf("Slot game\n");
		printf("Enter spins count:");
	}
	else{
		flag=0;
		printf("老虎机游戏\n");
		printf("输入游戏次数:");
	}
	scanf("%d",&n);
	while(n--){
		cout<<"\n\n\n\n\n";
		x1=0;
		bool f=0,d=0;
		int a=0;
		for(int i=1;i<=3;i++){
			for(int j=1;j<=5;j++){
				sj=rand()%1000+1;
				if(sj<0){
					sj=-sj;
				}if(sj<=194){
					c[i][j]='X';cout<<"X  ";
				}else if(sj<=388){
					c[i][j]='+';cout<<"+  ";
				}else if(sj<=537){
					c[i][j]='O';cout<<"O  ";
				}else if(sj<=686){
					c[i][j]='@';cout<<"@  ";
				}else if(sj<=805){
					c[i][j]='#';cout<<"#  ";
				}else if(sj<=924){
					c[i][j]='$';cout<<"$  ";
				}else{
					c[i][j]='7';cout<<"7  ";
				}if((a!=0&&a!=c[i][j])){
					d=1;
				}a=c[i][j];
			}cout<<"\n\n";
		}if(!d){
			int b=c[1][1];
			if(!flag)printf("头奖!\n");
			else printf("Jackpot!\n");
			if(b=='|'||b=='+')cnt+=400;
			else if(b=='O'||b=='@')cnt+=600;
			else if(b=='#'||b=='$')cnt+=800;
			else cnt+=1200;
			sum+=cnt;
			if(!flag)printf("本次得分: %d  总分: %d  剩余次数: %d\n",cnt,sum,n);
			else printf("Round score: %d  Total: %d  Spins left: %d\n",cnt,sum,n);
			cnt=0;
			continue;
		}else cnt=H()+S()+X();
		sum+=cnt;
		if(!flag) printf("横: %d  长横: %d  超长横: %d  竖: %d  斜: %d\n",h,ch,cch,s,x);
		else printf("HOR: %d  HOR-L: %d  HOR-XL: %d  VERT: %d  DIAG: %d\n",h,ch,cch,s,x);
		h=ch=cch=s=x=0;
		if(!flag)printf("本次得分: %d  总分: %d  剩余次数: %d\n",cnt,sum,n);
		else printf("Round score: %d  Total: %d  Spins left: %d\n",cnt,sum,n);
		printf("--------------------------------\n");
		system("pause");
		system("cls");
	}return 0;
}