// Work on the unposed character plates only, before animation. Reconstruct
// foreground colors even beneath the transparent part of the sampling kernel.
namespace Contour {
constexpr int S=N*N;
static float original[S],a[S],soft[S],band[S];
static int q[S]; static unsigned char marks[S];static Col rgb0[S];
void clean(Col (&img)[N][N],float (&mask)[N][N],bool other){
 auto holo=[&](int x,int y){return !other&&x<319&&y<451;};
 for(int y=0;y<N;y++)for(int x=0;x<N;x++){
    int j=x+y*N;auto v=img[y][x];original[j]=mask[y][x];rgb0[j]=v;
    // On hair the white card is already mixed into the color. Aim the
    // boundary at the blond strand, not the gray outline of the card.
    float light=min({v.r,v.g,v.b}),chroma=max({v.r,v.g,v.b})-light;
    bool palm=other?(x>689&&y<438):(x<309&&y<647);
    bool hair=other?(y<530&&x<680):(x>308&&y<658);
    float vis=s(239.,188.,light);
    if(palm)vis=max(s(24.,62.,v.r-v.b),s(203.,158.,light));
    if(hair)vis=max(s(224.,172.,light),s(18.,47.,v.r-v.b));
    float k=min(1.,max(.0,1.13*vis+.03));
    bool boundary=false;
    if(original[j]>.002f)
       for(int dy=-3;dy<=3&&!boundary;dy++) for(int dx=-3;dx<=3;dx++){
          if(x+dx>=0&&x+dx<N&&y+dy>=0&&y+dy<N&&mask[y+dy][x+dx]<.26){
             boundary=true;break;
          }
       }
    a[j]=boundary?min(original[j],k):original[j];
    if(boundary&&chroma<6&&light>228)a[j]=0;
    if(!other&&x<292&&y>=451&&y<600)
       a[j]=s(8.,51.,v.r-v.b)*s(241.,198.,light);
    if(holo(x,y))a[j]=0;
    marks[j]=0;
 }
 // Connected silhouette and enclosed gaps. Preserve negative spaces
 // among the fingers, loose locks and the open space under the arm.
 for(int j=0;j<S;j++)if(!marks[j]){
    int first=0,last=1;bool fg=a[j]>.48f;
    q[0]=j;marks[j]=1;
    while(first<last){
       int z=q[first++];
       for(int v:{z-N,z+N,z-1,z+1})if(v>=0&&v<S&&!marks[v]&&(a[v]>.48f)==fg){
          marks[v]=1;q[last++]=v;
       }
    }
    bool solid=!fg&&last<(other?270:1600)&&(!other&&q[0]/N>620||last<70);
    if((fg&&last<66)||solid)for(int m=0;m<last;m++)a[q[m]]=solid?1:0;
 }
 // Binomial coverage filter and a subpixel inward offset in local space.
 for(int y=2;y<N-2;y++)for(int x=2;x<N-2;x++){
    int j=x+y*N;float v=0;
    static const float f[]={1,4,6,4,1};
    for(int b=-2;b<=2;b++)for(int l=-2;l<=2;l++)v+=a[j+b*N+l]*f[b+2]*f[l+2];
    soft[j]=v/256;
 }
 for(int y=3;y<N-3;y++)for(int x=3;x<N-3;x++){
    int j=x+y*N;
    const bool hair=other?(x<679&&y<490):(x>312&&y<622);
    float v=soft[j],sx=soft[j+1]-soft[j-1],sy=soft[j+N]-soft[j-N];
    float norm=hypot(sx,sy);
    float choke=hair?.50f:.81f;
    float k=v-.49f*choke*norm;
    band[j]=s(.035,.932,k);
 }
 for(int y=8;y<N-8;y++)for(int x=8;x<N-8;x++){
    int j=x+y*N;
    if(holo(x,y))continue;
    float v=band[j];
    mask[y][x]=v;
    if(v==0&&soft[j]<.002)continue;
    bool hair=other?(x<679&&y<490):(x>312&&y<622);
    float t=min({soft[j-3],soft[j+3],soft[j-3*N],soft[j+3*N]});
    if(t>.98&&v>.999)continue;
    Col center{},z=rgb0[j];float count=0;
    for(int b=-5;b<=5;b++)for(int l=-5;l<=5;l++){
       int i=j+b*N+l;
       if(soft[i]<.68)continue;
       Col val=rgb0[i];
       float k=s(.68,.993,soft[i])*s(244,185,min({val.r,val.g,val.b}))*expf(-.118*(l*l+b*b));
       if(!other&&x<292&&y<600)k*=s(19.,63.,val.r-val.b);
       if(hair)k*=.2+.8*s(5,52,val.r-val.b);
       center=center+val*k;count+=k;
    }
    if(count>.0001){
       center=center*(1/count);
       float white=max(0.f,min({z.r-center.r,z.g-center.g,z.b-center.b}));
       float bleed=max(s(.992,.54,v),s(2,21,white)*s(.996,.51,t));
       img[y][x]=mix(z,center,bleed);
    }else if(v<.5)mask[y][x]=0;
 }
}
}
