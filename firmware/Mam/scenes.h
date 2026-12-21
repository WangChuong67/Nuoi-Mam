#pragma once
void room(){
 box(0,0,240,160,40);
 for(int i=0;i<240;i+=9)box(i,0,2,105,41);
 box(0,95,240,65,46);box(0,94,240,3,43);
 for(int i=0;i<7;i++)box(0,101+i*6,240,1,47);
 panel(53,19,135,75,0);panel(56,21,129,70,49);box(60,24,121,64,40);
 for(int i=0;i<23;i++)box(63+i*43%116,25+i*17%52,1,2,55);
 if(!wet){oval(158,55,9,9,31);oval(155,52,8,8,40);}
 for(int i=0;i<12;i++){
  int h=8+i*7%17;box(60+i*10,87-h,10,h,47);
  for(int k=4;k<h;k+=5)box(63+i*10,87-k,3,2,(i+k)%4?42:57);
 }
 box(60,64,121,3,43);box(119,24,4,64,43);box(51,88,139,5,43);
 for(int d=0;d<2;d++)for(int j=0;j<69;j++){
  int w=10+abs(48-j)/3;
  int x=d?188-w:51;box(x,j+22,w,1,35);box(x+5,j+22,3,1,43);
 }
 oval(120,114,65,10,47);oval(120,113,61,9,43);
 panel(10,87,40,27,0);box(12,89,36,23,35);box(14,91,32,9,44);box(28,94,4,2,12);
 box(28,72,4,15,57);panel(22,85,16,3,57,1);
 for(int i=0;i<14;i++)box(22-i/3,61+i,16+2*(i/3),1,nightMode?32:12);
 box(18,74,24,2,31);star(30,68,31);
 if(!(clothes&32)){
  box(195,81,37,3,43);for(int i=0;i<5;i++)box(199+6*i,68+i%3*3,5,13-i%3*3,i%2?34:49);
 }else{
  panel(199,89,20,14,34);box(208,72,2,17,13);oval(204,76,6,4,13);oval(214,72,5,5,25);oval(208,82,5,4,15);
 }
}
void airDetails(){
 int s=nowMs/95;
 if(!wet&&phase==DAWN)for(int i=0;i<5;i++){
  int x=(i*41+s/2)%260-10,y=49+i*13%22,h=triangle(i+s/2,3);
  for(int j=0;j<6;j++){box(x+j,y-h*j/5,1,1,0);box(x-j,y-h*j/5,1,1,0);}
 }
 if(phase==AFTERNOON&&!wet)for(int i=0;i<11;i++){
  int y=39+(s+i*17)%85,x=(i*61+s/2+triangle(s+i,15))%240;
  oval(x,y,2,1,i%2?32:7);box(x+2,y-1,2,1,14);
 }
 if(phase==EVENING&&!wet)for(int i=0;i<15;i++){
  int x=(i*53+triangle(s/4+i,14))%240,y=85+i*21%34+triangle(s/2+i,4);
  if((s/3+i)%7<5){oval(x,y,2,2,28);box(x-1,y-1,2,2,31);}
 }
 if(wet){
  if(weatherLabel==66&&s%139<2){
   for(int y=32;y<95;y+=4)box(0,y,240,1,55);
   for(int i=0;i<25;i++)box(165-i/2+(i>11?6:0),47+i,3,1,31);
  }
  for(int i=0;i<20;i++){
   int x=phase==BEDROOM?69+i*37%102:(i*53+13)%235;
   int t=(s+i*29)%97,y=34+(t*t/115)%80;
   if(phase==BEDROOM&&y>=86)continue;
   box(x,y-7,1,7,nightSky?49:21);oval(x,y,1,2,39);box(x,y-1,1,1,2);
  }
 }
 if(holiday==1){
  int x=38;box(x-2,105,5,12,5);
  for(int k=0;k<3;k++)for(int j=0;j<17;j++){
   int w=5+j*2/3-k*2;box(x-w,91-k*11+j,w*2,1,j==16?55:14);
  }
  star(x,67,12);for(int i=0;i<6;i++)oval(x-6+i*13%14,82+i*4,1,2,i%2?10:12);
  for(int i=0;i<30;i++)box((i*43+s/5)%240,25+(i*11+s)%95,2,2,55);
 }else if(holiday==2){
  for(int i=0;i<2;i++){int x=i?212:26;
   box(x,44,1,30,32);oval(x,68,10,12,11);oval(x,68,6,12,10);box(x-5,55,11,3,12);box(x-5,79,11,2,12);
   box(x-1,81,3,10,12);star(x,68,12);
  }
 }else if(holiday==3){
  for(int i=0;i<3;i++){int x=24+i*17,y=112-i%2*5;
   box(x-1,y-12,3,6,14);oval(x,y,10,8,7);oval(x,y,6,8,6);box(x-5,y-3,3,3,0);box(x+3,y-3,3,3,0);box(x-3,y+3,7,2,0);
  }
 }
}
