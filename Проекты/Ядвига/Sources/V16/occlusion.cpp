// Check raw outputs in the retake directory. Positions in .tsv are zero-based.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <vector>
using namespace std;
constexpr int W=1920,H=1080;
struct Pixels {
 ifstream stream;
 vector<uint32_t> data;
 Pixels(const char* path):stream(path,ios::binary),data(W*H){}
 void read(){if(!stream.read((char*)data.data(),W*H*4))exit(11);}
 int alpha(int i)const{return int(data[i]>>24);}
};
int main(){
 ifstream pose("new.tsv"),orb("orb.tsv");
 Pixels a("old.actor"),b("new.actor"),c("old.pic"),d("new.pic");
 double low=1e3,high=-1e3,across=0;int changed=0,other=0;
 for(int n=291;n<339;n++){
  double x,y,dx,dy,scale,px,py,angle;int idx;
  if(!(pose>>idx>>x>>y>>dx>>dy>>scale>>px>>py>>angle)||idx!=n)return 2;
  a.read();b.read();c.read();d.read();int diff=0;
  for(int i=0;i<W*H;i++){
   if(a.data[i]==b.data[i]&&c.data[i]==d.data[i])continue;
   double u=i%W+.5-x,v=i/W+.5-y;
   double axial=(dx*u+dy*v)/scale,tangent=(-dy*u+dx*v)/scale;
   low=min(low,axial);high=max(high,axial);across=max(across,abs(tangent));
   if(axial < -38||axial>35||abs(tangent)>36)++other;
   ++diff;
  }
  if(diff)++changed;
 }
 cout<<"Swing: "<<changed<<" frames, changed pixels outside wrist: "<<other
     <<". Support in arm coordinates: ["<<low<<","<<high<<"], transverse +/-"<<across<<"\n";
 Pixels oldHand("v15.actor"),hand("orb.actor"),oldFrame("v15.pic"),picture("orb.pic"),front("orb.light"),rear("orb.rear");
 int covered=0,errors=0,seeThrough=0,altered=0,identical=0;
 long long overlap=0;
 for(int n=387;n<439;n++){
  int idx;double x,y,r;
  if(!(orb>>idx>>x>>y>>r)||idx!=n)return 3;
  oldHand.read();hand.read();oldFrame.read();picture.read();
  if(oldHand.data!=hand.data)return 4;
  bool same=oldFrame.data==picture.data;
  if(n>=416){if(!same)return 5;++identical;continue;}
  if(!same)++altered;
  front.read();rear.read();int count=0;
  for(int j=max(0,int(y-r));j<=min(H-1,int(y+r));++j)
   for(int k=max(0,int(x-r));k<=min(W-1,int(x+r));++k){
    if((k+.5-x)*(k+.5-x)+(j+.5-y)*(j+.5-y)>(r-3)*(r-3))continue;
    int i=j*W+k;
    if(front.alpha(i)!=255 || front.data[i]!=picture.data[i])++errors;
    if(rear.alpha(i)==255)++seeThrough;
    if(hand.alpha(i)==255)++count;
   }
  if(count)++covered;
  overlap+=count;
  if(n==387||n==401)cout<<"Frame "<<n<<", solid actor samples hidden by sphere: "<<count<<"\n";
 }
 cout<<"Throw: 52 unchanged actor frames. "<<altered<<" changed composites, "<<identical<<" identical after release. "
     <<covered<<" overlaps, "<<overlap<<" hidden actor samples, "<<errors<<" holes or foreground mismatches, "<<seeThrough<<" opaque rear samples.\n";
 return other||changed!=48||errors||!overlap||altered!=29||seeThrough;
}
