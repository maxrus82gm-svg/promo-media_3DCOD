// Build this file twice, with -I../V13 and -I. Render the same frames
// in both versions without modifying the production render pipeline.
#define main standard_main
#include <film.cpp>
#undef main
int main(int argc,char**argv){
 if(argc!=3)return 8;
 FILE *actor=fopen(argv[1],"wb");FILE *pic=fopen(argv[2],"wb");
 if(!actor||!pic)return 9;
 load();continents();
 for(frame=387;frame<439;frame++){
   render();if(cut!=8||cam.id!=3)return 21;
   emit(pic,master,false);emit(actor,hero,true);
   if((frame-387)%12==0)fprintf(stderr,"%s %d\n",argv[1],frame);
 }
 return fclose(actor)||fclose(pic);
}
