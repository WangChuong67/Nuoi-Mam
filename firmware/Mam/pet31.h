#pragma once
static void gesture(int move,int face,int len){
 actionMove=move;expression=face;gestureAt=nowMs;gestureLen=len;
}
static void strokeCat(int x,int y,bool first){
 if(first){
  tapCount=(nowMs-lastTap<470)?tapCount+1:1;lastTap=nowMs;
  if(tapCount>=5){gesture(TURN,ANGRY,4400);tapCount=0;return;}
 }
 if(actionMove==TURN&&nowMs-gestureAt<gestureLen)return;
 if(y<182)gesture(PETHEAD,JOY,1300);
 else gesture(TICKLE,first?SURPRISE:SHY,1200);
}
static void behaviour(){
 if(!finger&&nowMs-touchedAt>450){gazeX=0;gazeY=0;}
 uint32_t idle=nowMs-lastSeen;
 if(autoSleep&&!hot&&(phase!=NOON&&phase!=BEDROOM)&&idle<300000UL){pet.asleep=0;autoSleep=false;}
 if(!live&&!page&&!playing&&!pet.asleep&&alert<0&&idle>=(phase==NOON||phase==BEDROOM?30000UL:hot?90000UL:300000UL)){
  pet.asleep=1;autoSleep=true;pose=0;
 }
 if(gestureLen&&nowMs-gestureAt<gestureLen&&!live&&!pet.asleep&&!playing)return;
 gestureLen=0;actionMove=STILL;
 expression=pet.asleep?DROWSY:live?(moodAt&&nowMs-moodAt<8500?aiMood:CURIOUS):
            pose==1||pose==2||playing?JOY:pet.joy<25||pet.food<20?SAD:pet.power<22?DROWSY:CALM;
 if(live||pet.asleep||playing||idle<3500)return;
 int k=idle%43000;
 if(k>4600&&k<7200){actionMove=LICK;expression=SHY;}
 else if(k>9000&&k<11300)expression=CURIOUS;
 else if(k>13500&&k<15400){actionMove=YAWN;expression=DROWSY;}
 else if(k>19200&&k<21000){actionMove=ROLL;expression=JOY;}
 else if(k>25800&&k<28600){actionMove=STRETCH;expression=JOY;}
 else if(k>32000&&k<34000)expression=SURPRISE;
 else if(k>37600&&k<40400)expression=SHY;
}
static void toyIcon(int x,int y,int r){
 if(!(clothes&16)){ball(x,y,r);return;}
 for(int i=0;i<4;i++)oval(x+(i%2?1:-1)*r/2,y+(i/2?1:-1)*r/2,r/2,r/2,0);
 for(int i=0;i<4;i++)oval(x+(i%2?1:-1)*r/2,y+(i/2?1:-1)*r/2,r/2-1,r/2-1,i<2?60:37);
 box(x-1,y-r/2,3,r+2,0);box(x-3,y-r+1,1,r/2,0);box(x+3,y-r+1,1,r/2,0);
}
static void snack(int x,int y){
 if(!(clothes&8)){fish(x,y);return;}
 oval(x,y,6,6,0);oval(x,y,5,5,32);oval(x-2,y-2,1,1,5);oval(x+2,y+1,1,1,5);box(x-3,y+2,2,1,5);
}
static void sleepingPet(){
 int x=119,y=100+triangle(nowMs/420,2);
 oval(x+3,y,44,20,0);oval(x+3,y,42,18,6);
 for(int i=0;i<3;i++)oval(x+13+i*7,y-13+i,2,5,7);
 for(int i=0;i<14;i++){int w=2+i/2;for(int d=-1;d<=1;d+=2){
  int u=x-14+d*17;box(u-w, y-26+i,2*w+1,1,0);if(i>1)box(u-w+2,y-26+i,2*w-3,1,i>6?37:6);
 }}
 x-=14;oval(x,y-2,28,18,0);oval(x,y-2,26,16,6);
 for(int d=-1;d<=1;d+=2){
  oval(x+8*d,y+4,13,8,1);oval(x+16*d,y+2,4,2,9);
  box(x+11*d-5,y-3,10,2,0);box(x+11*d-6,y-5,2,2,0);box(x+11*d+4,y-5,2,2,0);
 }
 box(x-2,y,5,2,5);box(x,y+2,1,2,0);box(x-3,y+4,7,1,0);
 box(x,y-24,2,6,14);oval(x+5,y-25,5,3,15);oval(x-4,y-23,4,2,15);
 oval(x+26,y+14,27,7,0);oval(x+26,y+14,25,5,7);oval(x+7,y+14,7,5,1);
 for(int i=0;i<3;i++)oval(x+17+i*7,y+14,2,4,6);
 word(27,155,78-(nowMs/150)%8,1);word(26,164,65-(nowMs/150)%8,1);
}
static void rollPet(){
 float q=((nowMs-lastSeen)%43000-19200)/1800.f;
 float a=-3.141593f*2*q;
 int x=119-30*sin(a),y=92-7*sin(q*3.14159f);
 float co=cosf(a),si=sinf(a);
 auto spot=[&](int u,int v,int r,int c){oval(x+int(u*co-v*si),y+int(u*si+v*co),r,r,c);};
 spot(0,0,26,0);spot(0,0,24,6);
 for(int d=-1;d<=1;d+=2){
  spot(d*15,-20,8,0);spot(d*15,-20,6,6);spot(d*15,-20,4,37);
  spot(d*13,20,7,0);spot(d*13,20,5,1);
  spot(d*6,0,11,1);
  for(int k=-3;k<=3;k++)spot(d*10+k,-6+abs(k)/2,1,0);
  spot(d*16,1,3,9);
 }
 spot(0,-1,2,5);spot(0,4,3,0);spot(1,5,1,9);
 spot(0,-26,2,14);spot(3,-29,4,15);spot(-3,-28,3,15);
}
static void accessories(int x,int y){
 if(clothes&4){
  panel(x-16,y+22,33,4,11,2);oval(x,y+26,4,4,0);oval(x,y+26,3,3,12);box(x-1,y+26,3,1,5);
 }
 if(clothes&2){
  for(int d=-1;d<=1;d+=2){
   int a=x+15*d;
   for(int j=-8;j<=8;j++){int w=abs(j)>6?7:10;box(a-w,y+1+j,2,1,40);box(a+w-1,y+1+j,2,1,40);}
   box(a-7,y-8,15,2,40);box(a-7,y+9,15,2,40);box(a+4,y-5,3,1,1);
  }
  box(x-5,y,11,2,40);
 }
 if(clothes&1){
  panel(x-17,y-25,35,5,0,2);panel(x-16,y-24,33,3,32,2);
  panel(x-12,y-33,25,9,0,2);box(x-10,y-31,21,7,57);box(x-10,y-27,21,3,11);
  star(x+8,y-26,1);
 }
}
static void comfort(){
 if(cold||(pet.asleep&&(nightMode||phase==NOON))){
  if(pet.asleep){
   for(int i=0;i<28;i++){
    int w=i<10?i*2:20;
    box(144-w/2,84+i,w+4,1,0);
    if(i>1)box(146-w/2,84+i,w,1,i%8<2?55:nightMode?42:38);
   }
   for(int i=0;i<4;i++)box(138+i*6,98,2,13,55);
  }
  int y=pet.asleep?109:112;
  panel(75,y,89,14,0);panel(76,y+1,87,12,nightMode?42:38);
  for(int i=0;i<8;i++){int x=80+i*11;box(x,y+2,4,10,nightMode?43:39);box(x+1,y+2,1,10,55);}
  box(77,y+2,85,2,55);box(77,y+8,85,1,55);
 }
 if(hot){
  int x=195,y=91;
  panel(x-10,115,21,5,0);box(x-2,101,5,16,0);box(x,101,2,16,2);
  oval(x,y,17,17,0);oval(x,y,15,15,55);oval(x,y,13,13,39);
  for(int i=0;i<3;i++){
   float a=(nowMs%1200)*.005236f+i*2.0944f;
   oval(x+int(8*cosf(a)),y+int(8*sinf(a)),5,5,59);
  }
  oval(x,y,4,4,2);oval(x,y,2,2,14);
  for(int i=0;i<3;i++)box(161+triangle(nowMs/75+i*7,7),84+i*6,9,1,55);
 }
}
