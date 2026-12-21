#pragma once
#include <math.h>
#include <stdint.h>
enum Sound { NONE, TAP, PET, EAT, PLAY, HIT, REST, WAKE, ENTER, LEAVE, BAD };
struct Note {int start,end,ms;};
static const Note score[][4]={
 {},{{910,670,48}},{{520,875,96},{875,690,125},{694,445,145}},
 {{450,610,66},{334,450,58},{690,856,92}},
 {{523,523,90},{659,659,85},{784,784,140}},
 {{575,1070,76},{1046,1046,100}},
 {{660,660,148},{523,523,161},{392,392,260}},
 {{392,392,93},{523,523,83},{784,784,153}},
 {{660,660,67},{990,990,102}},{{784,784,79},{523,523,131}},
 {{310,275,100},{240,220,122}}
};
struct Synth {
 int phase=0,t=0,n=0,kind=0;
 int16_t table[256];
 void init(){for(int i=0;i<256;i++)table[i]=int(6300*sinf(6.2831853f*i/256));}
 void start(int id){kind=id;t=n=phase=0;}
 int sample(){
  if(!kind)return 0;
  Note a=score[kind][n];int count=a.ms*16;
  int hz=a.start+(a.end-a.start)*t/count;
  phase=(phase+hz*65536/16000)&65535;
  int k=phase>>8,v=table[k]+table[(k*2)&255]/(kind==PET?3:7);
  if(kind==PET)v+=table[(k*3)&255]/5;
  int env=t<100?t:100;
  if((count-t)/3<env)env=(count-t)/3;
  if(++t==count){t=0;if(++n>=4||!score[kind][n].ms)kind=0;}
  return v*env/100;
 }
};
// The ES8311 runs in both directions at 16 kHz. Filter at 24 kHz and
// interpolate the stream on a 3:2 grid. Keep state between network packets.
struct Downsample {
 int16_t h[15]={};int p=0,mod=0,prev=0;
 bool next(int16_t in,int16_t &out){
  static const int weights[15]={1,-107,113,449,-871,-944,4858,9386,4858,-944,-871,449,113,-107,1};
  h[p]=in;int s=0,k=p;
  for(int i=0;i<15;i++){s+=weights[i]*h[k];if(--k<0)k=14;}
  p=(p+1)%15;
  int val=s/16384;
  if(val>32767)val=32767;if(val< -32768)val=-32768;
  int part=mod;mod=(mod+1)%3;
  if(part==0)out=val;
  if(part==2)out=(val+prev)/2;
  prev=val;return part!=1;
 }
};
