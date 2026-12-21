#pragma once
void digits(const char* s,int x,int y,bool big,int ink=0){
 int n=0;
 for(const char *t=s;*t;t++) n+=(*t==':'||*t=='/')?(big?7:5):(big?15:10);
 int a=x*2-n/2;
 for(;*s;s++){
  int d=(*s==':')?10:*s=='/'?11:*s=='-'?12:*s-'0';
  int w=(d==10||d==11)?(big?7:5):(big?15:10);
  if(d>=0&&d<=12)word((big?NUMBIG:NUMSM)+d,(a+w/2+1)/2,y,ink);
  a+=w;
 }
}
void clockCard(){
 panel(5,25,54,26,0);panel(6,26,52,23,1);
 char tm[24]="--:--",dt[24]="--/--/----";
 if(hasTime){
  snprintf(tm,sizeof(tm),"%02d:%02d",hourNow,minuteNow);
  snprintf(dt,sizeof(dt),"%02d/%02d/%04d",dayNow,monthNow,yearNow);
 }
 digits(tm,29,33,true);digits(dt,32,44,false,14);
 for(int n=0;n<3;n++)box(49+n*2,35-n*2,1,2+2*n,online?13:10);
}
void uiBtn(int x,int y,int w,int name,int col=1){
 panel(x,y,w,23,0);panel(x+1,y+1,w-2,19,col);word(name,x+w/2,y+10);
}
void tempValue(int val,int x,int y){
 char text[15]="--";
 if(fresh&&val!=999)snprintf(text,sizeof text,"%d",val);
 digits(text,x,y,true);word(L_CELSIUS,x+20,y);
}
void forecastLine(int y){
 if(!forecastValid()){word(L_NOFORE,120,y);return;}
 word(tempLabel(forecastCode),120,y-5,14);
 tempValue(lowTemp,84,y+10);tempValue(highTemp,147,y+10);box(116,y+10,8,1,0);
}
void settingsUI(){
 panel(8,6,224,149,0);panel(10,8,220,145,1);
 panel(14,12,212,21,61);word(55,120,22);
 if(page==2){
  if(saving)word(79,120,75);
  else if(!portalOpen)word(portalError?83:78,120,75);
  else{
   word(73,120,45);word(74,120,61,14);
   panel(24,71,192,20,2);word(75,66,81);
   char pin[16];snprintf(pin,sizeof(pin),"%010lu",(unsigned long)accessPIN);
   digits(pin,159,81,true);
   word(76,120,100);word(77,120,115,14);
  }
  uiBtn(64,126,112,72,36);
  return;
 }
 if(page==4){
  box(0,0,240,160,40);panel(9,8,222,144,41);
  char txt[30]="--:--",d[20]="--/--/----";
  if(hasTime){snprintf(txt,sizeof txt,"%02d:%02d",hourNow,minuteNow);snprintf(d,sizeof d,"%02d/%02d/%04d",dayNow,monthNow,yearNow);}
  // Draw seven-segment digits directly on the clock face.
  static int seg[]={63,6,91,79,102,109,125,7,127,111};
  for(int i=0;i<5;i++){
   int x=33+i*37;
   if(i==2){if(secondNow%2==0){oval(x+13,54,3,3,61);oval(x+13,76,3,3,61);}continue;}
   int v=txt[i]=='-'?64:seg[txt[i]-'0'];
   for(int j=0;j<7;j++)if(v&(1<<j)){
    if(j==0||j==3||j==6)box(x+3,j==0?38:j==3?88:63,23,5,1);
    else box(x+(j<=2?24:0),j==1||j==5?41:66,5,24,1);
   }
  }
  panel(62,104,116,20,61);digits(d,120,114,true);
  panel(49,128,142,15,1);word(L_PRESS,120,136);
  panel(65,12,110,16,1);word(weatherLabel,120,20);
  return;
 }
 auto title=[](int n){panel(14,12,212,21,61);word(n,120,22);};
 if(page==7){
  title(pinBusy?L_BUSY:pinBlocked?L_BLOCK:pinErr?L_PINERR:pinModeUI==0?L_PIN:pinModeUI==1?L_NEWPIN:L_CONFIRM);
  for(int i=0;i<8;i++)oval(78+12*i,41,3,3,i<pinN?14:3);
  for(int i=0;i<10;i++){
   int u=18+(i%5)*41,v=50+i/5*29;
   panel(u,v,37,25,0);panel(u+1,v+1,35,22,2);word(NUMBIG+(i+1)%10,u+18,v+12);
  }
  uiBtn(18,110,68,L_REMOVE);uiBtn(91,110,126,L_RESETKEY,36);
  if(askingReset)word(L_CLEARALL,120,142,11);
  return;
 }
 if(page==1){
  title(online?L_MAM:configured?59:60);
  for(int i=0;i<5;i++)panel(49+i*16,40,13,11,i<volume?13:3,2);
  word(70,30,45);uiBtn(137,36,83,L_AUDIO,12);
  uiBtn(17,61,99,L_TOOLS,61);uiBtn(123,61,99,L_CLOCK);
  uiBtn(17,85,99,L_DRESS);uiBtn(123,85,99,L_NET);
  uiBtn(17,109,110,lockedMic?L_PRIVATE:L_FREE,lockedMic?36:61);uiBtn(132,109,90,57);
  word(audioOK?weatherLabel:45,120,142,14);return;
 }
 if(page==3){
  title(L_TOOLS);
  uiBtn(17,39,99,timerMode==1||timerMode==2?L_CANCEL:L_POMO,61);
  uiBtn(123,39,99,L_TIMER,12);
  uiBtn(17,65,99,ambient==1?L_QUIET:L_RAIN,ambient==1?61:1);
  uiBtn(123,65,99,ambient==2?L_OFF:L_BREEZE,ambient==2?61:1);
  uiBtn(17,91,99,L_WEATHER);uiBtn(123,91,99,L_ALERT);
  uiBtn(140,121,82,57);
  if(timerMode){
   int rem=remainingSec(nowMs);char txt[16];snprintf(txt,sizeof txt,"%02d:%02d",rem/60,rem%60);
   word(timerMode==1?L_FOCUS:timerMode==2?L_BREAK:L_TIMER,46,132);digits(txt,101,132,true);
  }else word(L_MAM,69,132,14);
  return;
 }
 if(page==5){
  title(L_DRESS);int labels[]={L_HAT,L_GLASS,L_COLLAR,L_FOOD,L_TOY,L_DECOR};
  for(int i=0;i<6;i++)uiBtn(17+i%2*106,39+i/2*26,99,labels[i],(clothes&(1<<i))?61:2);
  uiBtn(66,121,108,57,12);return;
 }
 if(page==6){
  title(L_TIMER);uiBtn(24,51,45,L_MINUS);uiBtn(170,51,45,L_PLUS);
  char txt[18];snprintf(txt,sizeof txt,"%d",customMinutes);digits(txt,119,58,true);word(L_MINUTE,119,76);
  uiBtn(18,98,97,timerMode?L_CANCEL:L_START,61);uiBtn(124,98,97,57);return;
 }
 if(page==8){
  title(L_WEATHER);
  word(L_TEMP,65,48);tempValue(temperature,158,48);
  word(weatherLabel,120,66,14);
  forecastLine(88);uiBtn(70,121,100,57);return;
 }
 if(page==9){
  title(L_ALERT);
  int labels[]={L_WAKE,L_STUDY,L_WORK,L_FORE};
  for(int i=0;i<4;i++){
   int t=profile.schedule[i],y=44+15*i;char txt[24]="--:--";
   if(t>=0)snprintf(txt,sizeof txt,"%02d:%02d",t/60,t%60);
   word(labels[i],76,y);digits(txt,175,y,true,14);
  }
  char txt[20];snprintf(txt,sizeof txt,"%d",profile.drink);word(L_WATER,76,105);digits(txt,164,105,true,14);word(L_MINUTE,194,105);
  uiBtn(17,124,99,L_NET,61);uiBtn(123,124,99,57);
 }
}
void noticeUI(){
 static const int lab[]={L_ALARM,L_WATER,L_STUDY,L_WORK,L_REST,L_GO,L_END31,L_FORE};
 panel(17,33,206,99,0);panel(19,35,202,95,1);
 panel(24,40,192,20,12);word(lab[alert],120,50);
 if(alert==7)forecastLine(76);
 else{char txt[18];snprintf(txt,sizeof txt,"%02d:%02d",hourNow,minuteNow);
 if(hasTime)digits(txt,120,83,true);else heart(120,82,10);}
 uiBtn(52,103,136,L_TOSTOP,61);
}
