#pragma once
#include <driver/i2s.h>
#include "synth.h"
#include "voices.h"
#include "metrics.h"
#include <soc/gpio_sig_map.h>
#include <esp_rom_gpio.h>
// LCDWiki U5 ASDOUT -> GPIO6. GPIO8 -> DSDIN. SC8002B SHUTDOWN is active high.
static int codecAddress=-1,codecID=-1,driverCode=-1;
static int readES(int addr,int reg){
 Wire.beginTransmission((uint8_t)addr);Wire.write((uint8_t)reg);
 if(Wire.endTransmission(false)!=0||Wire.requestFrom((uint8_t)addr,(size_t)1)!=1)return -1;
 return Wire.read();
}
static bool writeES(uint8_t r,uint8_t v){
 Wire.beginTransmission((uint8_t)codecAddress);Wire.write(r);Wire.write(v);
 return Wire.endTransmission()==0;
}
static int esID(int a){
 int x=readES(a,0xfd),y=readES(a,0xfe);
 return x<0||y<0?-1:(x<<8)|y;
}
static bool findES(){
 for(int a=0x18;a<=0x19;a++){
  int id=esID(a);
  if(id>=0){codecAddress=a;codecID=id;}
  if(id==0x8311)return true;
 }
 return false;
}
static bool soundInit(){
 digitalWrite(1,HIGH);
 pinMode(6,INPUT_PULLDOWN);
 i2s_config_t c={};
 c.mode=(i2s_mode_t)(I2S_MODE_MASTER|I2S_MODE_RX|I2S_MODE_TX);
 c.sample_rate=16000;c.bits_per_sample=I2S_BITS_PER_SAMPLE_16BIT;
 c.channel_format=I2S_CHANNEL_FMT_RIGHT_LEFT;
 c.communication_format=I2S_COMM_FORMAT_STAND_I2S;
 c.intr_alloc_flags=ESP_INTR_FLAG_LEVEL1;c.dma_buf_count=6;c.dma_buf_len=160;
 c.tx_desc_auto_clear=true;c.mclk_multiple=I2S_MCLK_MULTIPLE_256;
 i2s_pin_config_t pin={};
 pin.mck_io_num=4;pin.bck_io_num=5;pin.ws_io_num=7;
 pin.data_out_num=8;pin.data_in_num=6;
 driverCode=i2s_driver_install(I2S_NUM_0,&c,0,nullptr);
 if(!driverCode)driverCode=i2s_set_pin(I2S_NUM_0,&pin);
 if(!driverCode){
  esp_rom_gpio_connect_in_signal(6,I2S0I_SD_IN_IDX,false);
  i2s_zero_dma_buffer(I2S_NUM_0);
 }
 delay(50);
 if(!findES()||driverCode!=0)return false;
 bool ok=writeES(0,0x1f);delay(25);
 // 16 kHz, 256 x Fs. Analog input, PGA +30 dB, ADC unmuted, duplicate mono.
 const uint8_t seq[][2]={
  {0,0},{0,0x80},{1,0x3f},{2,0},{3,0x10},{4,0x10},{5,0},{6,3},{7,0},{8,255},
  {9,0x0c},{10,0x0c},{0x0d,1},{0x0e,2},{0x12,0},{0x13,0x10},
  {0x14,0x1a},{0x15,0},{0x16,0x23},{0x17,0xc8},{0x18,0},{0x1c,0x6a},
  {0x37,8},{0x32,0xb8},{0x31,0},{0x44,0}
 };
 for(auto& rv:seq)if(!writeES(rv[0],rv[1]))ok=false;
 delay(140);
 return ok&&readES(codecAddress,0x17)==0xc8&&readES(codecAddress,0x32)==0xb8;
}

struct VoiceFrame {int16_t pcm[320];};
static QueueHandle_t micQ;
static constexpr uint32_t CAP=1U<<20;
static int16_t *pcmRing;
static SemaphoreHandle_t ringLock;
static uint32_t front=0,back=0;
static volatile int cue=0;
static volatile bool receivingTurn=false;
static volatile bool sessionReady=false,outputBusy=false;
static void beep(int id){cue=id;}
static void clearSpeech(){
 xSemaphoreTake(ringLock,portMAX_DELAY);front=back;xSemaphoreGive(ringLock);
}
static bool putSpeech(const int16_t *s,uint32_t count){
 xSemaphoreTake(ringLock,portMAX_DELAY);
 bool fits=count<=CAP-(back-front);
 if(fits){
  uint32_t pos=back&(CAP-1),n=min(count,CAP-pos);
  memcpy(pcmRing+pos,s,2*n);
  if(count>n)memcpy(pcmRing,s+n,2*(count-n));
  back+=count;
 }
 xSemaphoreGive(ringLock);
 return fits;
}
static int readSpeech(int16_t *s,bool playingNow,int &buffering){
 xSemaphoreTake(ringLock,portMAX_DELAY);
 uint32_t pending=back-front;
 if(!live||!sessionReady){front=back;pending=0;}
 if(!pending)buffering=0;
 int n=0;
 if(pending&&(playingNow||pending>=1600||++buffering>9)){
  n=min(pending,(uint32_t)160);
  for(int i=0;i<n;i++)s[i]=pcmRing[(front+i)&(CAP-1)];
  front+=n;buffering=0;
 }
 xSemaphoreGive(ringLock);return n;
}
static volatile uint32_t audioPulse=0;
static int localSound(int mode){
 static uint32_t noise=8932573;
 static int slow=0,fast=0,drop=0,phase31=0;
 noise^=noise<<13;noise^=noise>>17;noise^=noise<<5;
 int sample=(int16_t)(noise>>16);
 slow+=(sample-slow)/40;fast+=(sample-fast)/5;
 phase31=(phase31+1)%128000;
 if(mode==2)return (slow+fast/5)*(120+abs(phase31-64000)/230)/1024;
 if((noise&16383)<9)drop=1100;
 if(drop>0)drop--;
 return fast/10+((sample-fast)*drop)/14000;
}
static int decodeULaw(uint8_t value){
 int u=255-value;
 int a=(((u&15)<<3)+132)<<((u>>4)&7);
 return (u&128)?132-a:a-132;
}
static void audioTask(void*){
 int16_t in[320],out[320],speech[160];VoiceFrame frame;
 int fill=0,guard=0,buffering=0;
 bool last=false;uint32_t talk=0;
 int clip=-1,idx=0;
 BargeDetector detector;
 Synth tone;tone.init();
 digitalWrite(1,LOW);
 for(;;){
  size_t got=0,wr=0;
  if(i2s_read(I2S_NUM_0,in,sizeof(in),&got,pdMS_TO_TICKS(50))!=ESP_OK||got!=sizeof(in)){
   delay(2);continue;
  }
  audioPulse=millis();
  if(sayClip!=-1){clip=sayClip;idx=0;sayClip=-1;}
  if(cue){int kind=cue;cue=0;tone.start(kind);}
  int n=readSpeech(speech,last,buffering);
  last=n>0;
  bool fx=tone.kind!=0||clip>=0;int peak=0;
  int gain=volume; if(nightMode)gain=(gain+1)/2;
  for(int i=0;i<160;i++){
   int sample=(i<n?speech[i]:0)+tone.sample();
   if(clip>=0&&clip<8){
    sample=sample/5+decodeULaw(clips[clip].data[idx++]);
    if(idx>=clips[clip].len)clip=-1;
   }else if(ambient&&!live)sample+=localSound(ambient);
   sample=sample*gain/5;
   if(sample>32000)sample=32000;if(sample< -32000)sample=-32000;
   out[2*i]=out[2*i+1]=sample;
   if(abs(sample)>peak)peak=abs(sample);
  }
  i2s_write(I2S_NUM_0,out,sizeof(out),&wr,pdMS_TO_TICKS(20));
  bool localBarge=n&&profile.barge&&live&&sessionReady&&!micOff&&!lockedMic&&!alarmActive&&!fx;
  Reading localMeter;if(localBarge)localMeter=analyze(in,320);
  if(detector.trigger(localMeter.peak[localMeter.slot],peak,localBarge)){
   skipVoice=receivingTurn;clearSpeech();guard=10;n=0;
  }
  if(n||fx)guard=28;else if(guard>0)guard--;
  outputBusy=guard>0;
  if(!live||!sessionReady){fill=0;talk=0;level=0;continue;}
  if(n){level=peak;voiceStage=4;thinking=false;talk=0;}
  if(outputBusy||micOff||lockedMic||alarmActive){
   fill=0;
   if(micOff&&!n){talk=0;thinking=false;voiceStage=2;level=0;}
   continue;
  }
  Reading val=analyze(in,320);
  for(int i=val.slot;i<320;i+=2)frame.pcm[fill++]=in[i];
  if(fill==320){
   if(xQueueSend(micQ,&frame,0)!=pdTRUE){VoiceFrame dropped;xQueueReceive(micQ,&dropped,0);xQueueSend(micQ,&frame,0);}
   fill=0;
  }
  int amp=val.peak[val.slot];
  level=max(amp,(int)level*8/10);
  if(amp>1400)talk=millis();
  uint32_t since=millis()-talk;
  thinking=talk&&since>650&&since<6000;voiceStage=thinking?3:2;
 }
}
static bool startAudio(){
 pcmRing=(int16_t*)ps_malloc(CAP*2);
 ringLock=xSemaphoreCreateMutex();micQ=xQueueCreate(10,sizeof(VoiceFrame));
 if(!ringLock||!micQ||!pcmRing||!soundInit())return false;
 return xTaskCreatePinnedToCore(audioTask,"Sound",6144,nullptr,5,nullptr,1)==pdPASS;
}
