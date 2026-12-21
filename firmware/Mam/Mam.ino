// Mam 3.1 Wi-Fi, LCDWiki ES3C40P / ES3C40P-NS. Arduino ESP32 2.0.17.
// LCD pin assignment and ST7796S settings: https://www.lcdwiki.com/4.0inch_ESP32-S3_Display
#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <Preferences.h>
#include "garden.h"
#include "orientation.h"
#include "sound.h"
#include "network.h"
#include <esp_task_wdt.h>

constexpr int CS_LCD=10, DC_LCD=46, BL_LCD=45, TOUCH_RST=18, FT=0x38;
Preferences prefs;
uint16_t rgb565[64], lines[480*4];
int mapping=0;
bool pressed=false, ready=false;
uint32_t lastStroke=0;
Memory saved;
#include "taps.h"
static int bright=-1;
static bool watch=false;

void cmd(uint8_t op, const uint8_t* data, int count) {
 digitalWrite(DC_LCD,LOW); SPI.transfer(op); digitalWrite(DC_LCD,HIGH);
 for(int i=0;i<count;i++) SPI.transfer(data[i]);
}
void beginPanel(){
 pinMode(1,OUTPUT); digitalWrite(1,HIGH); // mute audio amplifier
 pinMode(CS_LCD,OUTPUT);digitalWrite(CS_LCD,HIGH);
 pinMode(DC_LCD,OUTPUT); pinMode(BL_LCD,OUTPUT); digitalWrite(BL_LCD,LOW);
 SPI.begin(12,13,11,CS_LCD);
 SPI.beginTransaction(SPISettings(40000000,MSBFIRST,SPI_MODE0));
 digitalWrite(CS_LCD,LOW);
 cmd(0x01,nullptr,0); delay(150);
 const uint8_t init[]={
  0xf0,1,0xc3, 0xf0,1,0x96, 0x36,1,0x68, 0x3a,1,0x55,
  0xb0,1,0x80, 0xb6,2,0,2, 0xb5,4,2,3,0,4, 0xb1,2,0x80,0x10,
  0xb4,1,0, 0xb7,1,0xc6, 0xc5,1,0x1c, 0x21,0,
  0xf0,1,0x3c, 0xf0,1,0x69, 0x13,0, 0x11,0
 };
 for(unsigned i=0;i<sizeof(init);){int n=init[i+1];cmd(init[i],init+i+2,n);i+=2+n;}
 delay(130);cmd(0x29,nullptr,0);delay(30);
 digitalWrite(CS_LCD,HIGH);SPI.endTransaction();
 for(int i=0;i<64;i++){
  uint32_t c=palette[i];
  uint16_t v=((c>>8)&0xf800)|((c>>5)&0x07e0)|((c>>3)&31);
  rgb565[i]=(v>>8)|(v<<8);
 }
}
bool rawPoint(int &x,int &y){
 Wire.beginTransmission(FT);Wire.write((uint8_t)2);
 if(Wire.endTransmission(false)!=0 || Wire.requestFrom((uint8_t)FT,(size_t)5)!=5)return false;
 if(!(Wire.read()&15))return false;
 int h=Wire.read();x=((h&15)<<8)|Wire.read();
 h=Wire.read();y=((h&15)<<8)|Wire.read();
 return x<480 && y<480;
}
void sampleTouch(){
 int a,b;
 if(!rawPoint(a,b)){pressed=false;finger=false;deleteHold=0;return;}
 int x,y;
 mapPoint(mapping,a,b,x,y);
 if(x<0||y<0||x>=480||y>=320)return;
 finger=true;lastSeen=touchedAt=nowMs;
 gazeX=constrain((x-235)/39,-5,5);gazeY=constrain((y-170)/39,-3,3);
 if(alert>=0){if(!pressed)clearAlert();pressed=true;return;}
 if(page){
  if(!pressed){if(page!=7)beep(TAP);menuTouch(x/2,y/2);}
  if(page==7&&deleteHold&&(x<184||y<218||y>270))deleteHold=0;
  pressed=true;return;
 }
 if(live||failure){
  if(!pressed){
   if(failure){failure=0;beep(TAP);}
   else if(y>=248){
    if(x<155){micOff=!micOff;writeES(0x18,micOff?0x40:0);xQueueReset(micQ);beep(TAP);}
    else if(x<320){
     if(voiceStage==4||thinking){
      skipVoice=thinking||receivingTurn;
      clearSpeech();thinking=false;
     }else volume=(volume%5)+1;
     beep(TAP);
    }else{live=false;micOff=false;writeES(0x18,lockedMic?0x40:0);beep(LEAVE);}
   }
  }
  pressed=true;return;
 }
 if(!pressed&&!playing&&x<123&&y>=46&&y<108){
  page=1;beep(TAP);pressed=true;return;
 }
 if(!pressed&&!pet.asleep&&!playing&&x>=360&&y>=48&&y<108){
  if(lockedMic)failure=L_SAFE;
  else if(!configured||!user.key[0])nav(2);
  else if(!audioOK)failure=45;
  else if(!online)failure=43;
  else if(!timeOK())failure=50;
  else{
   pose=0;voiceStage=1;micOff=skipVoice=thinking=false;writeES(0x18,0);moodAt=0;
   requestID++;live=true;
  }
  beep(failure?BAD:TAP);
  pressed=true;return;
 }
 if(!pressed || (!playing && x>138&&x<334&&y>104&&y<240&&millis()-lastStroke>360)){
  bool asleep=pet.asleep,wasGame=playing;
  int beforeHits=hits;
  if(!asleep&&!wasGame&&x>=124&&x<=349&&y>=82&&y<254)strokeCat(x,y,!pressed);
  if(asleep)autoSleep=false;
  if(actionMove!=TURN||y>=254||asleep)touchAt(x,y);
  lastStroke=millis();
  if(asleep)beep(WAKE);
  else if(y>=254)beep(x<164?EAT:x<316?PLAY:REST);
  else if(wasGame)beep(hits>beforeHits?HIT:TAP);
  else if(x>=124&&x<=349&&y>=82)beep(PET);
 }
 pressed=true;
}
void flushPanel(){
 SPI.beginTransaction(SPISettings(40000000,MSBFIRST,SPI_MODE0));digitalWrite(CS_LCD,LOW);
 const uint8_t xx[]={0,0,1,223},yy[]={0,0,1,63};
 cmd(0x2a,xx,4);cmd(0x2b,yy,4);cmd(0x2c,nullptr,0);
 for(int y=0;y<320;y+=4){
  const U8* p=pixels+480*y;
  // Keep the known working LCD registers. Correct the X mirror per scanline.
  packRows(p,lines,rgb565);
  SPI.writeBytes((uint8_t*)lines,sizeof(lines));
  if(ready && y%80==0)sampleTouch();
 }
 digitalWrite(CS_LCD,HIGH);SPI.endTransaction();int target=nightMode?(page?114:52):255;if(bright!=target){bright=target;ledcWrite(6,target);}
}
void calibrate(){
 int ax[2],ay[2];
 for(;;){
  for(int s=0;s<2;s++){
   int x=s?218:22,y=s?138:22;
   box(0,0,240,160,14);panel(55,60,130,40,1);
   word(29,120,72);word(22,120,87);
   oval(x,y,14,14,1);box(x-10,y-1,21,3,10);box(x-1,y-10,3,21,10);
   flushPanel();
   int a,b;
   while(rawPoint(a,b))delay(15);
   while(!rawPoint(ax[s],ay[s]))delay(15);
   while(rawPoint(a,b))delay(15);
   delay(120);
  }
  int dx=ax[1]-ax[0],dy=ay[1]-ay[0];
  bool swapAxes=abs(dy)>abs(dx);
  int u=swapAxes?dy:dx,v=swapAxes?dx:dy;
  if(abs(u)>310&&abs(v)>155){
   mapping=(swapAxes?1:0)|(u<0?2:0)|(v<0?4:0);
   prefs.putInt("orient11",mapping);return;
  }
 }
}
void setup(){
 pinMode(0,INPUT_PULLUP);
 esp_log_level_set("*",ESP_LOG_NONE);
 setenv("TZ","ICT-7",1);tzset();
 pixels=(U8*)ps_malloc(480*320);
 if(!pixels)pixels=(U8*)malloc(480*320);
 if(!pixels){pinMode(BL_LCD,OUTPUT);for(;;){digitalWrite(BL_LCD,HIGH);delay(250);digitalWrite(BL_LCD,LOW);delay(1000);}}
 beginPanel();ledcSetup(6,8000,8);ledcAttachPin(BL_LCD,6);ledcWrite(6,0);
 pinMode(TOUCH_RST,OUTPUT);digitalWrite(TOUCH_RST,LOW);delay(20);
 digitalWrite(TOUCH_RST,HIGH);delay(220);Wire.begin(16,15,400000);
 prefs.begin("mam01",false);
 if(prefs.getBytesLength("state")==sizeof(pet)) prefs.getBytes("state",&pet,sizeof(pet));
 if(pet.previous>3||pet.asleep>1||pet.food>100||pet.joy>100||pet.power>100)pet=Memory();
 saved=pet;
 mapping=prefs.getInt("orient11",-1);
 // Only the first upgrade reads the old, mirrored calibration.
 if(mapping<0){
  mapping=migratedMapping(prefs.getInt("orient",-1));
  if(mapping>=0)prefs.putInt("orient11",mapping);
 }
 if(mapping<0||mapping>7||digitalRead(0)==LOW)calibrate();
 lockedMic=prefs.getBool("lockmic",false);clothes=prefs.getInt("dress31",0)&63;
 volume=constrain(prefs.getInt("vol30",3),1,5);
 if(!psramFound()||ESP.getPsramSize()<4*1024*1024)failure=54;
 else{
  WiFi.persistent(false);WiFi.mode(WIFI_STA);WiFi.setAutoReconnect(false);
  audioOK=startAudio();
  if(!audioOK)failure=45;else if(lockedMic)writeES(0x18,0x40);
  page=7;pinModeUI=haveVault()?0:1;
 }
 ready=true;lastTick=millis();lastAction=millis();
}
void checkPin(){
 if(pinBlocked&&millis()-pinBlocked>=30000){pinBlocked=0;pinFailures=0;}
 if(askingReset&&deleteHold&&millis()-deleteHold>=4000){
  Preferences db;bool ok=db.begin("mamnet3",false)&&db.clear();db.end();
  if(ok)ESP.restart();
  deleteHold=0;askingReset=false;pinErr=true;
 }
 if(!pinBusy)return;
 bool ok=openVault(enteredPIN,pinModeUI==2);
 memset(enteredPIN,0,sizeof enteredPIN);memset(firstPIN,0,sizeof firstPIN);pinN=0;pinBusy=false;
 if(!ok){
  pinErr=true;if(pinModeUI==2)pinModeUI=1;
  if(++pinFailures>=5)pinBlocked=millis();beep(BAD);return;
 }
 page=0;lastSeen=millis();
 netOK=xTaskCreatePinnedToCore(netTask,"MamNet",18432,nullptr,2,nullptr,0)==pdPASS;
 if(!netOK)failure=54;
 if(netOK&&!configured)nav(2);
 watch=esp_task_wdt_add(nullptr)==ESP_OK;
 beep(WAKE);
}
void loop(){
 static uint32_t checked=0,changed=0,stamp=0,hold=0;
 if(watch)esp_task_wdt_reset();
 if(page==7)checkPin();
 if(!live&&(!page||page==7)&&digitalRead(0)==LOW){
  if(!hold)hold=millis();
  if(millis()-hold>=2000){
   if(watch){esp_task_wdt_delete(nullptr);watch=false;}
   ready=false;calibrate();ready=true;pressed=false;hold=0;
   while(digitalRead(0)==LOW)delay(10);if(unlocked)watch=esp_task_wdt_add(nullptr)==ESP_OK;
  }
 }else hold=0;
 uint32_t t=millis(); advance(t);sampleTouch();
 if(t-stamp>=90){
  stamp=t;
  if(page==2&&!portalWanted&&!portalOpen&&!portalError&&!saving)page=0;
  if(timeOK()){
   time_t epoch=time(nullptr);struct tm d;localtime_r(&epoch,&d);
   secondNow=d.tm_sec;hourNow=d.tm_hour;minuteNow=d.tm_min;dayNow=d.tm_mday;monthNow=d.tm_mon+1;yearNow=1900+d.tm_year;
   hasTime=true;
  }
  sky(t);if(unlocked)deskTick(t);render();flushPanel();
 }
 if(t-checked>1000){
  checked=t;
  if(netOK&&netPulse&&t-netPulse<0x80000000UL&&t-netPulse>120000UL)ESP.restart();
  if(audioOK&&audioPulse&&t-audioPulse<0x80000000UL&&t-audioPulse>15000UL)ESP.restart();
  static int oldDress=prefs.getInt("dress31",0);
  if(page!=5&&oldDress!=clothes&&prefs.putInt("dress31",clothes))oldDress=clothes;
  static int persisted=prefs.getInt("vol30",3);
  if(!page&&!live&&persisted!=volume){persisted=volume;prefs.putInt("vol30",persisted);}
  Memory checkpoint=pet;if(autoSleep)checkpoint.asleep=0;
  if(memcmp(&saved,&checkpoint,sizeof(checkpoint))!=0){
   if(!changed)changed=t;
   if(t-changed>=15000 && prefs.putBytes("state",&checkpoint,sizeof(checkpoint))==sizeof(checkpoint)){saved=checkpoint;changed=0;}
  }else changed=0;
 }
 delay(5);
}
