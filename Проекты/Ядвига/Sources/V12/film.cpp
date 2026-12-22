#include "world.hpp"
#include "character.hpp"
#include "set.hpp"
#include "elements.hpp"
void render(){
 pose();hero.clear();fx.clear();fg.clear();bg.clear();
 bind(bg);environment();done();
 bind(fx);elements();done();flameField();
 performActor();bind(fg);optics();done();
 #pragma omp parallel for num_threads(7)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  auto p=bg[j][i];
  auto over=[&](Pix q){
   if(!q.a)return;
   int w=255-q.a;
   p.b=min(255,q.b+(p.b*w+127)/255);p.g=min(255,q.g+(p.g*w+127)/255);p.r=min(255,q.r+(p.r*w+127)/255);
  };
  over(fx[j][i]);over(hero[j][i]);over(fg[j][i]);p.a=255;master[j][i]=p;
 }
}
void emit(FILE*dst,Frame&f,bool alpha){
 if(alpha){
 #pragma omp parallel for num_threads(6)
 for(int j=0;j<H;j++)for(auto&q:f.data[j]){
   if(q.a==255||q.a==0)continue;
   q.b=min(255,(255*q.b+q.a/2)/q.a);
   q.g=min(255,(255*q.g+q.a/2)/q.a);
   q.r=min(255,(255*q.r+q.a/2)/q.a);
 }
 }
 if(fwrite(&f,1,sizeof f,dst)!=sizeof f)exit(31);
}
int main(int argc,char**argv){
 load();continents();
 if(argc>1&&string(argv[1])=="--render"){
  FILE* streams[4]={};
  if(argc>2)for(int i=0;i<4;i++){
    streams[i]=fopen(("track"+to_string(i+1)).c_str(),"wb");if(!streams[i])return 32;
  }
  for(frame=0;frame<624;frame++){
    render();emit(stdout,master,false);
    if(streams[0]){
     emit(streams[0],bg,false);emit(streams[1],fx,true);
     emit(streams[2],hero,true);emit(streams[3],fg,true);
    }
    if(frame%48==0)fprintf(stderr,"frame %d/624\n",frame);
  }
  for(auto f:streams)if(f)fclose(f);
  return 0;
 }
 for(int i=1;i<argc;i++){
   frame=atoi(argv[i]);if(frame<0||frame>=624)return 33;
   render();emit(stdout,master,false);
 }
}
