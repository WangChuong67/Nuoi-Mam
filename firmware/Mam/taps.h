#pragma once
static void nav(int n){
 page=n;
 if(n==2){portalError=false;portalWanted=true;}
}
static void pinTouch(int u,int v){
 if(pinBlocked||pinBusy)return;
 if(v>=109&&v<=135&&u>90){
  if(!askingReset){askingReset=true;deleteHold=0;return;}
  deleteHold=millis();return;
 }
 askingReset=false;deleteHold=0;
 if(v>=109&&u<90){
  if(pinN)enteredPIN[--pinN]=0;
  else if(pinModeUI==2){pinModeUI=1;memset(firstPIN,0,sizeof firstPIN);}
  pinErr=false;return;
 }
 if(v<50||v>104||u<18||u>=223)return;
 int k=(u-18)/41+(v>=78?5:0);
 if(k>=10||pinN>=8)return;
 enteredPIN[pinN++]='0'+(k+1)%10;
 pinErr=false;
 if(pinN<8)return;
 if(pinModeUI==1){
  memcpy(firstPIN,enteredPIN,9);pinModeUI=2;memset(enteredPIN,0,9);pinN=0;
 }else if(pinModeUI==2&&memcmp(enteredPIN,firstPIN,8)){
  memset(firstPIN,0,9);memset(enteredPIN,0,9);pinN=0;pinModeUI=1;pinErr=true;
 }else pinBusy=true;
}
static void menuTouch(int u,int v){
 if(page==7){pinTouch(u,v);return;}
 if(page==2){if(v>120&&!saving){page=1;portalWanted=false;}return;}
 if(page==4){page=0;return;}
 if(page==1){
  if(v>=35&&v<=58){
   if(u<137)volume=constrain((u-45)/16+1,1,5);
   else beep(PLAY);
  }else if(v>=60&&v<84)nav(u<120?3:4);
  else if(v>=84&&v<108)nav(u<120?5:2);
  else if(v>=108&&v<137){
   if(u<130){
    lockedMic=!lockedMic;
    prefs.putBool("lockmic",lockedMic);
    if(audioOK){writeES(0x18,lockedMic?0x40:0);xQueueReset(micQ);}
   }else page=0;
  }
 }else if(page==3){
  if(v<37)return;
  if(v<64){
   if(u<120){
    if(timerMode==3)nav(6);
    else setTimer(timerMode?0:1,nowMs);
   }else nav(6);
  }else if(v<90){int a=u<120?1:2;ambient=ambient==a?0:a;}
  else if(v<117)nav(u<120?8:9);
  else if(u>125)page=1;
 }else if(page==5){
  if(v>=36&&v<116){
   int i=constrain((v-37)/26,0,2)*2+(u>=120);
   clothes^=1<<i;
  }else if(v>=118)page=0;
 }else if(page==6){
  if(v>=42&&v<86){
   if(u<90)customMinutes=customMinutes==1?99:customMinutes-1;
   if(u>150)customMinutes=customMinutes==99?1:customMinutes+1;
  }else if(v>=90){
   if(u<120)setTimer(timerMode?0:3,nowMs);
   page=3;
  }
 }else if(page==8){if(v>=110)page=3;}
 else if(page==9){if(v>=116)nav(u<120?2:3);}
}
