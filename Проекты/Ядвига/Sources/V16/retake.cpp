// Compile twice with -I<reference> and -I. Both include the exact production renderer.
#define main film_main_unused
#include <film.cpp>
#undef main
int main(int argc,char**argv){
 if(argc!=2)return 2;
 string name=argv[1];if(name!="old"&&name!="new"&&name!="orb"&&name!="v15")return 3;
 bool writeFx=name=="orb",orb=writeFx||name=="v15";load();continents();
 auto file=[&](string suffix){auto fp=fopen((name+suffix).c_str(),"wb");if(!fp)exit(4);return fp;};
 FILE* pic=file(".pic"),*actor=file(".actor");
 FILE* rear=writeFx?file(".rear"):nullptr,*light=writeFx?file(".light"):nullptr;
 FILE* log=file(".tsv");
 for(frame=orb?387:291;frame<(orb?439:339);++frame){
   render();
   if(cut!=(orb?8:6))return 5;
   if(orb){
     P o=projectile();fprintf(log,"%d %.6f %.6f %.6f\n",frame,o.x,o.y,sizeOrb());
   }else{
     Grasp::solve();
     auto &a=Grasp::arms[0];P w=cam.map(Grasp::flat(a.held)),d=rot(a.along,cam.roll);
     auto &b=Grasp::arms[1];P w2=cam.map(Grasp::flat(b.held));
     fprintf(log,"%d %.5f %.5f %.5f %.5f %.5f %.5f %.5f %.5f\n",frame,w.x,w.y,d.x,d.y,cam.scale,w2.x,w2.y,Grasp::angle());
   }
   emit(pic,master,false);emit(actor,hero,true);
   if(writeFx&&frame<416){emit(rear,fx,true);emit(light,fg,true);}
   if(frame%8==0)fprintf(stderr,"%s %d\n",argv[1],frame);
 }
 if(fclose(pic)||fclose(actor)||fclose(log))return 7;
 if(writeFx&&(fclose(rear)||fclose(light)))return 8;
 return 0;
}
