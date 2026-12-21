#pragma once
#include "words.h"
#include "live_state.h"
#include <stdint.h>
#include <stdio.h>
using U8 = unsigned char;
using U32 = unsigned int;
static U8 *pixels=nullptr;
// Four transitions: pet, feed, play, rest. Each row predicts a next action.
struct Memory {
 U8 food=61, joy=73, power=82, asleep=0, previous=0;
 U8 counts[4][4]={};
} pet;
static int pose=0, msg=5, ballX=0, ballY=0, hits=0;
static U32 nowMs=0, startMs=0, lastAction=0, lastTick=0;
static bool playing=false;
int limit(int n){return n<0?0:n>100?100:n;}
int triangle(U32 n,int span){int p=n%(2*span);return p>span?2*span-p:p;}
void learn(int action){
 U8* row=pet.counts[pet.previous];
 if(row[action]>=32)for(int i=0;i<4;i++)row[i]/=2;
 ++row[action]; pet.previous=action;
}
int suggestion(){
 if(pet.power<22)return 12;
 if(pet.food<25)return 11;
 if(pet.joy<25)return 13;
 U8* row=pet.counts[pet.previous];int best=0;
 for(int i=1;i<4;++i)if(row[i]>row[best])best=i;
 const int hints[]={14,15,13,16};
 if(row[best]>=2 && !(best==1 && pet.food>=96)) return hints[best];
 return (nowMs/11000)%2?30:5;
}
void act(int p,int m){pose=p;msg=m;lastAction=nowMs;}
void moveBall(){
 U32 t=nowMs-startMs;
 ballX=hits%2?50:190;
 ballY=72+triangle(t/28,32)-16;
}
void touchAt(int x,int y){
 x/=2;y/=2;
 if(pet.asleep){pet.asleep=0;act(1,10);return;}
 if(playing && y<127){
  int dx=x-ballX,dy=y-ballY;
  if(dx*dx+dy*dy<22*22){
   ++hits;pet.joy=limit(pet.joy+9);pet.power=limit(pet.power-2);
   if(hits==3){playing=false;act(1,21);}
   else{act(3,19);moveBall();}
  }else act(3,20);
  return;
 }
 if(y>=127){
  if(x<82){
   playing=false;
   if(pet.food>=96){act(1,17);return;}
   pet.food=limit(pet.food+22);pet.joy=limit(pet.joy+3);learn(1);act(2,7);
  }else if(x<158){
   if(playing){playing=false;act(0,10);return;}
   if(pet.power<8||pet.food<5){act(0,pet.power<8?12:11);return;}
   learn(2);hits=0;playing=true;startMs=nowMs;moveBall();act(3,18);
   pet.food=limit(pet.food-4);
  }else{playing=false;learn(3);pet.asleep=1;act(0,9);}
 }else if(x>=62&&x<=174&&y>40){
  if(pose==1 && nowMs-lastAction<280)return;
  pet.joy=limit(pet.joy+5);learn(0);act(1,6);
 }
}
void advance(U32 ms){
 nowMs=ms;
 while(ms-lastTick>=10000){
  lastTick+=10000;
  if(pet.asleep)pet.power=limit(pet.power+3);
  else if(lastTick%60000<10000){
    pet.food=limit(pet.food-2);pet.joy=limit(pet.joy-1);pet.power=limit(pet.power-1);
  }
 }
 if(playing){
  moveBall();
  if(ms-startMs>25000){playing=false;act(0,20);}
 }else if(ms-lastAction>2300)pose=0;
}
const U32 palette[]={
0x37263d,0xfff8df,0xfffbef,0xc2a695,0x70526a,0x995445,0xffac49,0xeb7730,
0xffd078,0xff8894,0xf04b69,0xb63259,0xfcdb73,0x54b993,0x226668,0x94e46d,
0x7acdeb,0x92dbf7,0xabeafa,0xc9f4ef,0xe1f1d7,0x8dc3cb,0x67b4be,0x50a99c,
0x3a897e,0x6bc88e,0xa3df76,0xd7ed88,0x78bf69,0x3e9865,0x367159,0xfff2b5,
0xe6b868,0xe08f51,0x984961,0x684976,0xffbaa8,0xf97f92,0x468ecc,0x86d6ef,
0x242346,0x373867,0x4b5386,0x746994,0x9881a4,0x544978,0x403f69,0x313558,
0x293052,0x495780,0x546391,0x6278a5,0x435078,0x323860,0x212942,0xe7ecfa,
0x9e7c66,0xeec588,0x674953,0x3685a5,0xfc72a0,0x84ddb4,0xf6bf64,0xff9e80
};
void box(int x,int y,int w,int h,int c){
 int a=x<0?0:x,b=x+w>240?240:x+w;
 int end=y+h>160?160:y+h;
 if(b<=a)return;
 for(int j=y<0?0:y;j<end;j++){
  U8* d=pixels+960*j+2*a;
  for(int i=0;i<2*(b-a);++i)d[i]=d[i+480]=c;
 }
}
void oval(int x,int y,int a,int b,int c){
 int w=a;
 for(int j=0;j<=b;++j){
  while(w>0 && w*w*b*b+j*j*a*a>a*a*b*b)--w;
  box(x-w,y+j,2*w+1,1,c);if(j)box(x-w,y-j,2*w+1,1,c);
 }
}
void panel(int x,int y,int w,int h,int c,int r=4){
 box(x+r,y,w-2*r,h,c);box(x,y+r,w,h-2*r,c);
 box(x+2,y+1,w-4,h-2,c);box(x+1,y+2,w-2,h-4,c);
}
void word(int n,int x,int y,int ink=0){
 Word f=words[n];int l=x*2-f.w/2,t=y*2-f.h/2;
 for(int j=0,k=0;j<f.h;j++)for(int i=0;i<f.w;i++,k++){
  int a=(f.data[k/4]>>(2*(k%4)))&3;
  if(a&&l+i>=0&&l+i<480&&t+j>=0&&t+j<320)
   pixels[(t+j)*480+l+i]=a==3?ink:a==2?4:3;
 }
}
void heart(int x,int y,int c){
 box(x-4,y-3,4,1,c);box(x+1,y-3,4,1,c);box(x-5,y-2,11,4,c);
 for(int i=0;i<5;i++)box(x-4+i,y+2+i,9-2*i,1,c);
 box(x-3,y-2,2,2,2);
}
void star(int x,int y,int c){
 box(x,y-3,1,7,c);box(x-3,y,7,1,c);box(x-1,y-1,3,3,c);
}
void fish(int x,int y){
 for(int i=0;i<5;++i)box(x-8+i,y-4+i,1,9-2*i,0);
 oval(x+1,y,6,5,0);oval(x+1,y,5,4,38);box(x-7,y-2,1,5,39);
 box(x-6,y-1,2,3,39);box(x-2,y-3,4,1,2);box(x+3,y-1,2,2,0);box(x-1,y+2,4,1,39);
}
void ball(int x,int y,int r){
 oval(x,y,r,r,0);oval(x,y,r-1,r-1,10);
 for(int j=1-r;j<r;j++)for(int i=1-r;i<r;i++){
  if(i*i+j*j>(r-1)*(r-1))continue;
  if(i+j>=-r/2&&i+j<=r/3)box(x+i,y+j,1,1,1);
  if(i+j>r/3)box(x+i,y+j,1,1,38);
 }
 box(x-r/2,y-r/2,2,2,2);
}
#include "pet31.h"
#include "scenes.h"
int land(int i){
 if(nightSky)return i+24;
 if(wet||weatherLabel==65){
  const int overcast[]={50,51,21,39,19,51,59,14,14,23,25,22,24,14,30};
  return overcast[i-16];
 }
 if(twilight){
  const int amber[]={35,34,37,36,57,44,43,42,46,49,50,43,49,47,48};
  return amber[i-16];
 }
 if(phase==NOON&&i==16)return 17;
 if(phase==AFTERNOON&&i==19)return 31;
 return i;
}
void background(){
 if(phase==BEDROOM){room();return;}
 bool night=nightSky;
 box(0,0,240,90,land(16));
 for(int j=1;j<5;j++)box(0,17+13*j,240,14,land(16+j));if(night)box(0,24,240,39,land(18));
 int s=nowMs/90;
 if(night&&!wet&&!cloudy){
  oval(203,58,11,11,31);oval(199,54,9,9,land(18));
  for(int i=0;i<27;i++)star((i*83)%238,24+(i*31)%53,(s/6+i)%4?55:12);
 }else{
  if(!wet&&!night&&weatherLabel!=65){
   int sunx=phase==NOON?154:hourNow>=12?202:36;
   oval(sunx,60,12,12,31);oval(sunx,60,10,10,twilight?63:12);
  }
  int cloudInk=night?49:wet?21:2;
  if(cloudy||wet)for(int i=0;i<9;i++){
    int x=(30*i+s/5)%270-15;
    oval(x,38+i%3*5,24,10,night?50:wet?51:19);
  }
  for(int i=0;i<4;i++){
   int x=(s/7+24+72*i)%300-30,y=42+i%3*11;
   box(x-20,y+1,40,2,land(19));oval(x-8,y-3,9,5,cloudInk);oval(x+2,y-5,10,8,cloudInk);
   oval(x+12,y-2,7,4,cloudInk);box(x-19,y-2,38,4,cloudInk);box(x+22,y,6,2,cloudInk);
  }
 }
 for(int i=0;i<3;i++)for(int x=0;x<240;x+=2){
  int y=56+9*i+triangle(x+32*i,32+i*4)/2+triangle(x*3,11)/4;
  box(x,y,2,96-y,land(21+i));
 }
 box(0,82,240,20,land(17));box(0,82,240,2,land(19));
 for(int i=0;i<31;i++)box((i*43+s/4)%240,86+(i*7)%14,3+i%10,1,land(19));
 for(int k=0;k<2;k++)for(int i=0;i<10;i++){
  int x=k?240-7*i:7*i,y=81+i*3+(i*7)%5;
  oval(x,y,11,13,land(24));oval(x,y,10,10,land(25));box(x-6,y-5,3,2,land(26));
 }
 box(0,99,240,61,land(26));box(0,100,240,3,land(27));
 for(int i=0;i<95;i++){
  int x=i*69%239, y=104+(i*17)%39;
  box(x,y,2+i%5,1,land(i%3?28:27));if(i%2)box(x+1,y-1,1,1,land(28));
 }
 for(int i=0;i<10;i++){
  int x=i<5?6+i*12:235-(i-5)*12,y=102+(i*13)%21;
  box(x,y,1,5,land(30));box(x-2,y+2,2,1,land(29));
  int c=night?51:i%2?2:37;
  box(x-1,y-3,3,7,c);box(x-3,y-1,7,3,c);box(x-1,y-1,3,3,12);
 }
 if(wet){
  for(int i=0;i<55;i++){
   int r=(i*43+s*(weatherLabel==67?2:6))%87;
   int x=(290+i*137-r/4)%240, y=37+r;
   if(weatherLabel==67)box(x,y,2,2,55);
   else{box(x,y,1,3,night?51:39);box(x-1,y+3,1,2,night?39:55);}
  }
  if(weatherLabel!=67)for(int j=0;j<7;j++){
   int x=10+j*35,h=109+(j*3)%14,r=(s+j*4)%9;
   box(x-r,h,r*2,1,night?51:39);box(x-1,h-1,3,1,55);
  }
 }
 oval(121,116,55,8,land(28));oval(120,114,51,8,land(29));
}
void cat(){
 if(pet.asleep){sleepingPet();return;}
 if(actionMove==ROLL){rollPet();return;}
 bool sleep=false,happy=expression==JOY;
 int t=nowMs/100,breathe=triangle(t/3,2),hop=playing?triangle(t*2,7):0;
 int X=118+(playing?(ballX<100?-6:6):0),Y=84+breathe-hop+(sleep?7:0);
 int look=playing?(ballX<100?-3:3):((t/17)%3-1);
 if(finger||nowMs-touchedAt<450)look=gazeX;
 if(expression==CURIOUS)X+=triangle(t/2,5)-2;
 if(actionMove==STRETCH)Y-=triangle((nowMs-lastSeen-25800)/175,8);
 if(actionMove==TICKLE)Y-=triangle(nowMs/45,4);
 // striped curved tail
 if(actionMove!=TURN)for(int pass=0;pass<2;pass++)for(int i=0;i<17;i++){
  int x=X+20+i*2-(i>11?(i-11)*2:0)+i*(triangle(t/2,6)-3)/13;
  int y=109-hop-(i>7?(i-7)*(i-7)/4:0);
  oval(x,y,pass?5:7,pass?5:7,pass?(i>=15?1:i%6<3?7:6):0);
 }
 oval(X,100-hop,28,19,0);oval(X,100-hop,26,17,6);oval(X,103-hop,17,14,1);
 for(int a=-1;a<=1;a+=2){
  int x=X+17*a,y=114-hop;
  oval(x,y,10,6,0);oval(x,y,8,4,1);box(x-3,y+1,1,3,3);box(x+2,y+1,1,3,3);
 }
 if(actionMove==STRETCH)for(int d=-1;d<=1;d+=2){
  oval(X+d*25,107,8,15,0);oval(X+d*25,107,6,13,1);
 }
 // ears
 for(int d=-1;d<=1;d+=2){
  int ex=X+24*d,ey=Y-32+(d==1&&t%42<2?3:0);
  for(int i=0;i<24;++i){
   int w=3+i*3/5,x=ex-d*(i/4);
   box(x-w,ey+i,2*w+1,1,0);
   if(i>=2)box(x-w+2,ey+i,2*w-3,1,6);
   if(i>=6)box(x-i/3+1,ey+i,2*i/3-1,1,37);
  }
 }
 oval(X,Y,35,24,0);oval(X,Y+5,37,20,0);
 oval(X,Y,33,22,6);oval(X,Y+5,35,18,6);
 for(int d=-1;d<=1;d+=2){
  for(int i=0;i<8;i++)box(X+d*(32-i)-(d<0?1:0),Y-2+i/3,2,5-i/2,7);
  oval(X+13*d,Y+10,19,11,1);
 }
 oval(X,Y+12,23,11,1);oval(X,Y+6,12,9,1);
 for(int j=-1;j<=1;j++)oval(X+j*8,Y-17,2,j?4:6,7);
 // sprout
 int tilt=triangle(t/2,4)-2;
 box(X-1,Y-32,3,10,14);
 oval(X-5+tilt,Y-30,6,4,14);oval(X-5+tilt,Y-30,5,3,15);
 oval(X+5+tilt,Y-33,6,4,14);oval(X+5+tilt,Y-33,5,3,15);
 box(X+4+tilt,Y-34,5,1,27);box(X-7+tilt,Y-31,4,1,27);
 if(actionMove==TURN){
  oval(X,Y+5,35,18,6);oval(X,Y+2,33,18,6);
  for(int j=-1;j<=1;j++)oval(X+j*8,Y-13,2,6,7);
  oval(X,109,19,10,6);
  for(int i=0;i<22;i++){int u=X+i/2-6+triangle((i+t)/3,4);oval(u,115-i,5,4,0);}
  for(int i=0;i<22;i++){int u=X+i/2-6+triangle((i+t)/3,4);oval(u,115-i,3,3,i>17?1:i%8<4?7:6);}
  star(X+39,Y-20,11);star(X+45,Y-25,10);return;
 }
 for(int a=-1;a<=1;a+=2){
  int x=X+15*a+look,y=Y+1+gazeY;
  if(happy||t%37<2||expression==DROWSY||actionMove==LICK){
   int d=happy?1:-1;
   box(x-4,y,9,2,0);box(x-5,y+d*2,2,2,0);box(x+4,y+d*2,2,2,0);
  }else{
   int r=expression==SURPRISE?7:expression==CURIOUS?5:4;
   oval(x,y,r,6,0);box(x-2,y-4,3,3,2);box(x+1,y+2,2,2,3);
   if(expression==SAD||expression==ANGRY)for(int j=0;j<10;j++)box(x+a*(j-4),y-7+(expression==SAD?j/3:-j/3),1,2,0);
   if(expression==SAD&&a<0)oval(x-2,y+7,2,4,39);
   if(expression==CURIOUS&&a>0)box(x-5,y-10,8,2,0);
  }
  oval(X+23*a,Y+7,expression==SHY?9:5,expression==SHY?4:2,9);
  if(expression==SHY)for(int i=-1;i<=1;i++)box(X+23*a+i*4,Y+5,1,5,10);
  box(X+(a>0?29:-40),Y+3,12,1,0);box(X+(a>0?31:-39),Y+8,9,1,0);
  box(X+(a>0?36:-40),Y+9,5,1,0);
 }
 int m=X+look;
 box(m-2,Y+3,5,2,5);box(m-1,Y+5,3,2,0);
 if(live&&voiceStage==4){int h=1+limit(level/68)/20;oval(m,Y+8,5,h,0);oval(m,Y+8+h/2,3,h/2,9);}
 else if((happy||playing)&&!sleep){
  int h=(pose==2&&t%4<2)?2:5;oval(m,Y+8,5,h,0);oval(m,Y+8+h/2,3,h/2,9);
 }
 for(int a=-1;a<=1;a+=2){
  box(m+(a>0?1:-5),Y+7,5,2,0);box(m+(a>0?5:-6),Y+5,2,2,0);
 }
 if(!live&&(actionMove==YAWN||expression==SURPRISE)){
  int r=actionMove==YAWN?3+triangle((nowMs-lastSeen-13500)/185,5):4;
  oval(m,Y+10,6,r,0);oval(m,Y+11+r/2,3,2,9);
 }
 if(expression==SAD||expression==ANGRY){
  if(!live||voiceStage!=4){box(m-6,Y+6,13,4,1);box(m-3,Y+7,7,2,0);box(m-5,Y+9,2,2,0);box(m+4,Y+9,2,2,0);}
 }
 accessories(X,Y);
 if(actionMove==LICK||actionMove==TICKLE){
  int px=X+(actionMove==LICK?8:17),py=Y+17+triangle(t,3);
  oval(px,py,8,9,0);oval(px,py,6,7,1);oval(px,py+2,3,3,9);
  if(actionMove==LICK)oval(m+2,Y+10+triangle(t,4),3,4,9);
 }
 if(pose==2&&!sleep)snack(m,Y+11+(t%3));
 if(happy&&!sleep){
  heart(X-42,Y-15-t%12,10);heart(X+41,Y-12-(t+6)%12,60);star(X+48,Y-31,1);
 }
 if(sleep){word(27,X+41,Y-8-t%10,1);word(26,X+50,Y-20-t%10,1);}
}
#include "settings_ui.h"
void hud(){
 panel(5,4,49,18,0);panel(6,5,47,16,1);
 oval(15,15,4,3,11);oval(11,11,1,2,11);oval(15,9,1,2,11);oval(19,11,1,2,11);word(0,36,13);
 panel(60,4,175,18,0);panel(61,5,173,16,1);
 int bars[]={pet.food,pet.joy,pet.power},colors[]={62,10,13};
 for(int i=0;i<3;i++){
  int x=71+i*57;
  if(!i)fish(x,13);
  if(i==1)heart(x,12,10);
  if(i==2){for(int j=0;j<6;j++){box(x+1-j,7+j,3+j/2,1,14);box(x-j/2,13+j,5-j*2/3,1,14);}box(x-4,12,9,2,14);box(x-1,11,2,4,15);}
  panel(x+10,10,36,7,3,3);int w=(34*bars[i]+50)/100;
  box(x+11,11,w,5,colors[i]);box(x+11,11,w,1,i==0?12:i==1?9:61);
 }
 int n=pet.asleep?9:playing?(nowMs-lastAction<750?msg:18):nowMs-lastAction<2300?msg:suggestion();
 if(!playing&&pose==0){
  if(holiday)n=holiday==1?L_XMAS:holiday==2?L_TET:L_HALLO;
  if(birthday)n=L_BIRTH;
  if(expression==CURIOUS)n=L_ASK;
  if(expression==SHY)n=L_SHY;
  if(expression==SURPRISE)n=L_OH;
  if(actionMove==YAWN)n=12;
  if(pet.asleep)n=phase==NOON?L_NAP:9;
 }
 if(actionMove==TURN)n=L_SULK;
 if(actionMove==PETHEAD)n=L_LOVE;
 if(live)n=voiceStage==4?37:micOff?38:voiceStage==3?36:voiceStage==2?35:34;
 if(voiceStage==5&&live)n=47;
 if(notedAt&&nowMs-notedAt<2500)n=L_NOTE;
 if(failure)n=failure;
 if(!configured&&!live&&!pet.asleep&&!playing&&!failure&&nowMs-lastAction>3000)n=49;
 int w=words[n].w/2+17;
 panel(120-w/2,26,w,17,0);panel(121-w/2,27,w-2,15,2);
 for(int i=0;i<4;i++){box(116+i,42+i,9-2*i,1,0);if(i<3)box(118+i,41+i,5-2*i,1,2);}
 word(n,120,34);
 if(!playing)clockCard();
 if(failure){panel(52,130,136,24,0);panel(53,131,134,21,1);word(46,120,141);return;}
 if(live){
  panel(5,4,49,18,0);panel(6,5,47,16,61);word(33,29,13);
  for(int i=0;i<7;i++){
   int h=2+(level>500?1:0)+((int)triangle(i+nowMs/100,5)+2)*limit(level/60)/65;
   if(voiceStage==3||voiceStage==1)h=2+triangle(i+nowMs/150,5);
   if(micOff&&voiceStage!=4)h=1;
   box(14+5*i,81-h,3,2*h,0);box(14+5*i,81-h,2,h,1);
  }
  for(int i=0;i<5;i++)box(193+6*i,90-4*i,4,4*i+3,i<volume?14:1);
  for(int i=0;i<3;i++){
   int x=6+i*77;panel(x,128,73,27,0);panel(x+1,129,71,23,i==2?36:1);
   word(i==0?(micOff?40:39):i==1?((voiceStage==4||thinking)?48:41):42,x+36,140);
  }
  return;
 }
 if(!pet.asleep&&!playing){
  panel(183,26,52,21,0);panel(184,27,50,18,61);
  oval(194,34,2,4,0);box(190,35,1,4,0);box(198,35,1,4,0);box(191,39,7,1,0);box(194,39,1,3,0);
  if(lockedMic){panel(184,27,50,18,36);word(L_MUTED,209,36);}
  else word(33,215,36);
 }
 if(playing){toyIcon(ballX,ballY,13);for(int i=0;i<3;i++){oval(174+i*9,34,3,3,0);oval(174+i*9,34,2,2,i<hits?12:1);}}
 for(int i=0;i<3;i++){
  if(pet.asleep&&i!=2)continue;
  int x=6+i*77,y=128;
  int c=i==0?62:i==1?61:39;
  panel(x,y,73,27,0);panel(x+1,y+1,71,24,c);panel(x+1,y+1,71,21,1);
  if(i==0)snack(x+14,y+12);
  if(i==1)toyIcon(x+17,y+12,7);
  if(i==2){oval(x+17,y+12,7,7,35);if(!pet.asleep){oval(x+20,y+9,6,6,1);star(x+22,y+9,62);}else oval(x+17,y+12,6,6,12);}
  word(i==2&&pet.asleep?4:i+1,x+45,y+12);
 }
}
void render(){behaviour();background();airDetails();cat();comfort();hud();if(page)settingsUI();if(alert>=0)noticeUI();}
