#pragma once
#include <stdint.h>
struct BargeDetector {
 int loud=0,recent=0;
 bool trigger(int micPeak,int speakerPeak,bool allowed){
  if(!allowed){loud=0;recent=0;return false;}
  recent=recent*9/10;
  if(speakerPeak>recent)recent=speakerPeak;
  if(micPeak>5300+recent*3/2)loud++;
  else if(loud>0)loud--;
  if(loud<12)return false;
  loud=0;return true;
 }
};
struct Reading {
 int peak[2]={0,0}, span[2]={0,0};
 int slot=0;
};
static Reading analyze(const int16_t *s, int count){
 Reading v;int lo[]={32767,32767},hi[]={-32768,-32768};
 for(int i=0;i<count;i++){
  int k=i&1,x=s[i],a=x<0?-x:x;
  if(x<lo[k])lo[k]=x;
  if(x>hi[k])hi[k]=x;
  if(a>v.peak[k])v.peak[k]=a;
 }
 for(int k=0;k<2;k++)v.span[k]=hi[k]-lo[k];
 v.slot=v.span[1]>v.span[0]?1:0;
 return v;
}
