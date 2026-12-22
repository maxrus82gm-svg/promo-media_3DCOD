#pragma once
// Remove the printed graphic debris before any joint is transformed.
// Anchor the silhouette to armour plates and the palm, not the red chips.
void silhouette(Matte &m,int n,bool limb){
 m.open();
 if(!limb){
  if(n==0){
   // Main computer and the seated pose.
   m.start(39,198);m.to(277,109);m.to(308,258);m.to(315,293);
   m.to(352,284);m.curve(382,290,391,358,410,424);m.to(430,443);m.to(443,516);
   m.to(457,551);m.to(508,499);m.curve(528,455,548,412,588,423);
   m.to(596,423);m.to(595,318);m.to(722,318);m.to(714,424);
   m.curve(765,408,820,428,825,491);
   m.curve(827,531,814,567,826,614);m.to(831,640);m.to(682,627);
   m.to(680,702);m.to(697,729);m.curve(767,704,836,690,862,752);
   m.curve(882,803,842,857,799,886);
   m.curve(762,918,707,936,628,912);
   m.curve(618,966,606,984,581,974);m.curve(537,962,524,932,502,910);
   m.curve(447,902,385,928,339,904);
   m.curve(301,892,280,879,310,838);
   m.curve(213,808,181,716,261,696);
   m.curve(303,683,445,716,500,742);m.to(533,699);
   m.to(509,572);m.to(455,635);m.to(470,682);m.to(450,694);
   m.to(123,662);m.to(99,579);
  }else if(n==1){
   m.start(555,357);m.to(707,357);m.to(696,479);m.to(704,515);
   m.curve(749,511,802,514,837,576);m.curve(850,602,848,685,843,721);
   m.curve(842,780,871,844,905,1023);
   m.to(772,1024);m.to(707,793);m.to(640,898);m.to(756,1024);m.to(331,1024);
   m.curve(404,943,472,876,424,802);m.curve(386,848,375,882,331,903);
   m.to(292,882);m.to(279,765);m.to(356,755);
   m.curve(398,667,430,587,461,558);m.curve(483,535,507,523,557,528);
  }else if(n==2){
   m.start(530,366);m.to(725,366);m.to(725,497);
   m.curve(767,487,819,504,826,559);m.curve(839,605,780,735,744,770);
   m.curve(699,840,754,874,854,1023);
   m.to(283,1024);m.curve(387,936,475,961,539,919);
   m.to(541,860);m.to(503,843);m.to(480,864);m.to(502,905);m.to(450,942);
   m.to(378,837);m.to(330,812);m.to(313,760);m.to(275,748);m.to(251,703);
   m.to(273,595);m.to(349,605);m.curve(390,572,441,571,476,537);
   m.curve(508,519,530,506,569,502);
  }else{
   m.start(379,398);m.curve(443,350,481,355,511,381);m.to(538,376);
   m.to(541,329);m.to(686,332);m.to(686,410);m.curve(722,419,741,451,754,488);
   m.curve(777,536,813,549,853,586);m.to(923,703);m.to(842,707);m.to(782,609);
   m.curve(742,612,738,638,707,657);
   m.to(702,701);m.curve(755,754,784,851,859,1024);m.to(108,1024);
   m.curve(172,914,224,856,310,796);m.curve(348,744,388,694,471,669);
   m.to(456,583);m.to(413,497);
  }
 }else if(n==0){
  m.start(388,444);m.to(791,462);m.to(807,589);
  m.curve(849,617,853,701,801,706);m.to(735,740);m.to(379,754);
 }else if(n==1){
  m.start(64,604);m.curve(85,578,98,614,120,631);
  m.to(126,620);m.curve(125,594,93,562,135,569);
  m.curve(151,596,156,592,172,605);m.to(176,587);m.curve(201,590,194,619,199,635);
  m.to(212,636);m.curve(206,579,236,575,238,622);
  m.to(241,634);m.curve(289,642,307,662,318,702);
  m.to(378,772);m.to(426,882);m.to(336,925);m.to(279,880);
  m.curve(256,820,254,758,211,696);m.to(121,661);m.to(91,642);
 }else if(n==2){
  // Fingers and grip are on the far arm. The new weapon is drawn in
  // camera space from its own pivot. Discard the old blade and guard.
  m.start(0,0);m.to(0,0);
 }else{
  m.start(175,415);m.curve(210,381,244,430,265,345);m.to(269,291);
  m.curve(302,276,302,320,298,345);m.to(332,374);m.to(432,367);
  m.to(521,407);m.to(568,492);m.to(514,519);m.to(377,495);m.to(259,461);m.to(178,433);
 }
 m.close();
}
// Keep the principal four-connected shape. No opaque island survives on the
// actor, even if noise in the source has the same colour as the costume.
int retain(Plate& a){
 static int ids[L][L];memset(ids,0,sizeof ids);
 vector<int> st;int num=0,best=0,record=0;
 for(int y=0;y<L;y++)for(int x=0;x<L;x++){
   if(ids[y][x]||a.b[y][x].a<14)continue;
   st.clear();st.push_back(y*L+x);ids[y][x]=++num;
   for(size_t j=0;j<st.size();j++){
     int i=st[j];
     for(int k:{i-L,i-1,i+1,i+L}){
       if(k<0||k>=L*L||abs(k%L-i%L)>1||ids[k/L][k%L]||a.b[k/L][k%L].a<14)continue;
       ids[k/L][k%L]=num;st.push_back(k);
     }
   }
   if((int)st.size()>record){record=st.size();best=num;}
 }
 for(int y=0;y<L;y++)for(int x=0;x<L;x++)if(!best||ids[y][x]!=best)a.b[y][x]={};
 return record;
}
void refineSuit(int n,bool limb){
 static Matte mask;static Plate a;static float sum[L+1][L+1];
 auto &dst=limb?arm[n]:torso[n];
 silhouette(mask,n,limb);
 for(int y=0;y<L;y++)for(int x=0;x<L;x++){
   auto &v=dst.b[y][x];
   v=(read(v)*mask.value(x,y)).pixel();
 }
 if(n==2&&limb)return;
 retain(dst);
 a=dst;
 for(int y=0;y<L;y++){
   int r=0;for(int x=0;x<L;x++){
     r+=a.b[y][x].a;sum[y+1][x+1]=sum[y][x+1]+r;
   }
 }
 auto den=[](int x,int y,int r){
   int u=max(x-r,0),v=max(y-r,0),p=min(x+r+1,L),q=min(y+r+1,L);
   return (sum[q][p]-sum[v][p]-sum[q][u]+sum[v][u])/(255.*(q-v)*(p-u));
 };
 for(int y=2;y<1020;y++)for(int x=2;x<1020;x++){
   double d=den(x,y,5);
   if(d>.9999||d<.002)continue;
   // Keep the neck joint overlap intact. Transparent linework on the
   // panel remains behind the articulated wrist.
   if(!limb&&x>536&&x<724&&y<profiles[n][4].collar+22)continue;
   auto &out=dst.b[y][x];auto v=read(a.b[y][x]);
   bool panel=n==0&&!limb&&x<452&&y<689;
   bool skin=(limb&&((n==0&&x<607)||(n==1&&y<675)||(n==3&&x<303)))||
             (!limb&&n==3&&x>822&&y>599);
   double fine=den(x,y,2);
   if(panel){
     out=(v*s(.025,.29,d)).pixel();continue;
   }
   double alpha=skin?s(.21,.86,.87*fine+.13*d):s(.26,.83,.52*d+.48*fine);
   if(alpha<.008){out={};continue;}
   // Pull the local material out to the edge. This removes the original
   // white paper from both partial alpha and the fully exposed fringe.
   Col sumColor;double weight=0;
   for(int j=max(0,y-4);j<=min(1023,y+4);j++)for(int i=max(0,x-4);i<=min(1023,x+4);i++){
     auto q=read(a.b[j][i]);if(q.alpha<.66)continue;
     double k=1./(1.+.2*sq(j-y)+.2*sq(i-x));
     k*=s(.3,.96,den(i,j,3))*(1.-.98*s(115,178,min({q.col.r,q.col.g,q.col.b})));
     sumColor=sumColor+q.col*k;weight+=k*q.alpha;
   }
   if(weight<.001){out={};continue;}
   Col local=sumColor*(1./weight);
   Col own=v.alpha>.001?v.col*(1./v.alpha):local;
   double bleed=max(s(.98,.51,d),s(115,185,min({own.r,own.g,own.b})));
   double k=lerp(.26,.96,bleed);
   out=Matted{mix(own,local,k)*alpha,alpha}.pixel();
 }
 retain(dst);
}
void cleanSuit(){
 for(int n=0;n<4;n++){
  refineSuit(n,false);refineSuit(n,true);
 }
}
