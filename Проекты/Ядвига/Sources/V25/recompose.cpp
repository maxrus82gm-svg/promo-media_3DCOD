// From Sources/V25. The Cairo-free compositor is shared with the original call.
#include "../V17/call.hpp"
int main(int argc,char**argv){
    if(argc!=8)return 1;
    FILE* feeds[7]; Frame layer(N), pic(N);
    for(int i=0;i<7;i++){
        string file=argv[i+1];
        if(file.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_./-")!=string::npos)return 2;
        string cmd="ffmpeg -nostdin -loglevel error -xerror -threads 1 -filter_threads 1 -i "+file+" -map 0:v -pix_fmt rgba -f rawvideo -";
        feeds[i]=popen(cmd.c_str(),"r");if(!feeds[i])return 3;
    }
    for(int f=0;f<960;f++){
        if(fread(pic.data(),4,N,feeds[0])!=N)return 4;
        for(int k=1;k<7;k++){
           if(fread(layer.data(),4,N,feeds[k])!=N)return 5;
           over(pic,layer);
        }
        if(fwrite(pic.data(),4,N,stdout)!=N)return 6;
    }
    for(auto f:feeds){if(pclose(f)!=0)return 7;}
}
