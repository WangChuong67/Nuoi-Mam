#pragma once
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
static volatile bool live=false,micOff=false,skipVoice=false,thinking=false,online=false;
static volatile int voiceStage=0,failure=0,volume=3,level=0;
static bool audioOK=false,configured=false;
static volatile bool portalWanted=false,portalOpen=false,saving=false,portalError=false;
static volatile uint32_t accessPIN=0,lastWeather=0,netPulse=0;
static volatile int weatherCode=-1,temperature=999,forecastCode=-1,lowTemp=999,highTemp=999,forecastDate=0;
static bool nightSky=false,wet=false,cloudy=false,twilight=false,hasTime=false;
static int hourNow=0,minuteNow=0,secondNow=0,monthNow=0,dayNow=0,yearNow=0,page=0,weatherLabel=69;
struct Profile {
 char name[49]={},likes[133]={},birthday[11]={},persona[256]={},important[256]={},notes[4][172]={};
 int16_t schedule[4]={-1,-1,-1,420}; // alarm, study, work, forecast
 uint16_t drink=0;
 uint8_t remember=0,barge=0;
} profile;
enum Mood{CALM,JOY,SAD,ANGRY,SHY,SURPRISE,DROWSY,CURIOUS};
enum Move{STILL,LICK,YAWN,ROLL,STRETCH,TURN,PETHEAD,TICKLE};
enum Phase{DAWN,MORNING,NOON,AFTERNOON,SUNSET,EVENING,BEDROOM};
static int phase=MORNING,holiday=0,minutesToday=0,dayKey=0;
static bool hot=false,cold=false,fresh=false,birthday=false;
static volatile bool nightMode=false,lockedMic=false;
static volatile int ambient=0,sayClip=-1,aiMood=CALM;
static volatile uint32_t moodAt=0,notedAt=0;
static int gazeX=0,gazeY=0,tapCount=0,actionMove=STILL,expression=CALM;
static uint32_t lastSeen=0,touchedAt=0,gestureAt=0,gestureLen=0,lastTap=0,wokeAt=0;
static int clothes=0;
static bool finger=false,autoSleep=false;
static int tempLabel(int c){
 return c<0?69:c>=95?66:((c>=71&&c<=77)||c==85||c==86)?67:c>=51?63:c>=45?65:c>=2?62:c==0?61:68;
}
static int festival(int yr,int m,int d){
 if(m==12&&d>=20&&d<=26)return 1;
 if(m==10&&d>=27)return 3;
 // Vietnamese New Year from 2026 through 2035. Four days of decoration.
 static const int dates[]={217,206,126,213,203,123,211,131,219,208};
 if(yr>=2026&&yr<=2035&&m<=2){
  int md=(m==1?d:d+31),l=dates[yr-2026],a=(l/100==1?0:31)+l%100;
  if(md>=a-1&&md<=a+2)return 2;
 }
 return 0;
}
static bool forecastValid(){return fresh&&dayKey==forecastDate&&forecastCode>=0;}
static void sky(uint32_t ms){
 dayKey=yearNow*10000+monthNow*100+dayNow;
 minutesToday=hourNow*60+minuteNow;
 int t=hasTime?minutesToday:540;
 phase=t<300||t>=1320?BEDROOM:t<420?DAWN:t<660?MORNING:t<840?NOON:t<1020?AFTERNOON:t<1110?SUNSET:EVENING;
 nightSky=phase>=EVENING;nightMode=phase==BEDROOM;twilight=phase==DAWN||phase==SUNSET;
 fresh=weatherCode>=0&&ms-lastWeather<3600000UL;
 wet=fresh&&weatherCode>=51;cloudy=fresh&&weatherCode>=2&&!wet;
 hot=fresh&&temperature!=999&&temperature>=32;cold=fresh&&temperature<=20;
 weatherLabel=fresh&&weatherCode<=1&&nightSky?64:tempLabel(fresh?weatherCode:-1);
 holiday=festival(yearNow,monthNow,dayNow);
 birthday=hasTime&&strlen(profile.birthday)==10&&atoi(profile.birthday+5)==monthNow&&atoi(profile.birthday+8)==dayNow;
}
static int alert=-1,pending=0,timerMode=0,customMinutes=10;
static uint32_t alertAt=0,deskStarted=0,timerLength=0,lastChime=0;
static int firedDay[4]={},lastDrink=-1,drinkDay=0;
static volatile bool alarmActive=false;
static void setTimer(int mode,uint32_t t){
 timerMode=mode;deskStarted=t;
 timerLength=60000UL*(mode==1?25:mode==2?5:mode==3?customMinutes:0);
}
static int remainingSec(uint32_t t){return !timerMode||t-deskStarted>=timerLength?0:int((timerLength-(t-deskStarted)+999)/1000);}
static void clearAlert(){alert=-1;sayClip=-2;alarmActive=false;}
static void deskTick(uint32_t t){
 if(timerMode&&!remainingSec(t)){
  int old=timerMode;pending|=1<<(old==1?4:old==2?5:6);
  setTimer(old==3?0:old==1?2:1,t);
 }
 if(hasTime){
  for(int i=0;i<4;i++){
   int delta=minutesToday-profile.schedule[i];
   if(profile.schedule[i]<0||firedDay[i]==dayKey||delta<0)continue;
   if(i==3?(delta>=60||!forecastValid()):delta!=0)continue;
   pending|=1<<(i==0?0:i==1?2:i==2?3:7);firedDay[i]=dayKey;
  }
  if(drinkDay!=dayKey){drinkDay=dayKey;lastDrink=-1;}
  if(profile.drink&&minutesToday>=480&&minutesToday<1260&&(minutesToday-480)%profile.drink==0&&lastDrink!=minutesToday){
   pending|=2;lastDrink=minutesToday;
  }
 }
 if(alert>=0&&t-alertAt>=(alert==0?60000UL:14000UL))clearAlert();
 if(alert==0&&t-lastChime>=7000){lastChime=t;sayClip=0;}
 if(alert<0&&pending&&!portalOpen&&page!=7){
  for(int i=0;i<8;i++)if(pending&(1<<i)){
   pending&=~(1<<i);alert=i;alertAt=lastChime=t;alarmActive=true;sayClip=i;break;
  }
 }
}
static int pinModeUI=0,pinN=0;
static char enteredPIN[9]={},firstPIN[9]={};
static bool pinBusy=false,pinErr=false,askingReset=false,netOK=false;
static uint32_t pinBlocked=0,deleteHold=0;
static int pinFailures=0;
