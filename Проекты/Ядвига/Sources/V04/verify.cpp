#define main film
#include "shot.cpp"
#undef main
// Rest-space test. Each landmark is on a hard edge in the portrait.
struct Mark { double x,y; };
constexpr Mark A[]={{507,596},{518,597},{531,579},{547,577},{557,590},{578,590},{605,576},{640,562},{646,564},{669,568},{677,586},{687,615},{720,625},{753,651}};
constexpr Mark B[]={{450,452},{458,459},{468,450},{482,449},{515,445},{540,428},{562,414},{573,421},{578,422},{587,436},{598,439},{613,445}};
int main(){
 setup();extras();rigInit();
 for (int b=0;b<2;b++){
  double err=0,maxTurn=0,maxJaw=0;int tested=0;
  for(int f=0;f<480;f++){
    t=f/24.;perform(f);if(side!=b)continue;
    auto test=[&](Mark a){
      double x=a.x,y=a.y;
      skull(x,y);articulate(x,y);err=max(err,hypot(x-a.x,y-a.y));tested++;
    };
    if(b)for(Mark a:B)test(a);else for(Mark a:A)test(a);
    double x=b?496.:553.,y=b?283.:381.,u=x,v=y;
    skull(x,y);maxTurn=max(maxTurn,hypot(x-u,y-v));
    double j=b?526.:556.,k=b?406.:552.;v=k;articulate(j,k);maxJaw=max(maxJaw,fabs(k-v));
  }
  printf("view %d, %d checks. maximum collar displacement %.6f px, head %.2f px, jaw %.2f px\n",b+1,tested,err,maxTurn,maxJaw);
  if(err>1.e-8||maxTurn<4||maxJaw<.9)return 1;
 }
 return 0;
}
