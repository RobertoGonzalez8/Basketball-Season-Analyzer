#include <cmath>
extern "C" {
int points(int fg,int three,int ft){return 2*fg+three+ft;}
int valid_shots(int fg,int fga,int three,int tpa,int ft,int fta){return fg>=0&&fga>=fg&&three>=0&&three<=fg&&tpa>=three&&tpa-three<=fga-fg&&ft>=0&&fta>=ft;}
double ratio(double n,double d,int percent){return d>0?n/d*(percent?100:1):NAN;}
double efg(double fg,double three,double fga){return ratio(fg+0.5*three,fga,1);}
double ts(double pts,double fga,double fta){return ratio(pts,2*(fga+0.44*fta),1);}
}
