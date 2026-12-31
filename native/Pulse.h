// Blue Hour. 4/4, 150 bpm. Each beat is exactly 12 frames.
constexpr int fps=30,filmLength=32,totalFrames=fps*filmLength;
struct Cue {int beat,site;float h,t;const char* label;};
constexpr Cue cues[]={
{0,1,19.78,16,"Országház"},
{6,1,18.18,19,"Copper and tracery"},
{8,3,9.65,10,"Budavári Palota"},
{12,4,17.55,14.46,"Jászai Mari tér"},
{14,4,17.55,15.26,"Tram 2"},
{16,2,18.49,10.5,"Through the arch"},
{24,2,18.38,13.7,"The Danube"},
{28,15,9.57,1.87,"Sikló"},
{30,17,9.07,7,"Mátyás-templom"},
{32,9,9.9,7.8,"Szabadság híd"},
{36,10,9.26,14,"Műegyetem"},
{38,16,9.42,15,"Gellért"},
{40,23,17.65,5.54,"Margit híd"},
{44,22,18.65,13,"Szabadság-szobor"},
{48,8,18.36,6,"Blue hour"},
{56,5,19.56,46,"The riverboat"},
{60,2,19.74,43,"Waterline"},
{64,18,19.93,7,"A38 Hajó"},
{67,20,20.8,8.2,"Roof terrace"},
{68,19,20.8,3.1,"Szimpla Kert"},
{70,7,19.83,12,"The quay"},
{72,1,19.78,12.8,"Lights on the water"}
};
constexpr int clips=std::size(cues);
constexpr int boundary(int k){return k>=clips?totalFrames:cues[k].beat*12;}
inline int cut(float n){int i=0;while(i+1<clips&&n>=boundary(i+1))++i;return i;}
inline int example(int i){int k=i/5;return boundary(k)+(boundary(k+1)-boundary(k)-1)*(i%5)/4;}
inline Flight filmFrame(float frame){
    using namespace geo;
    const int k=cut(frame);
    const float dt=(frame-boundary(k))/fps,x=(frame-boundary(k))/(boundary(k+1)-boundary(k));
    const float u=x+.044f*sinf(2*PI*x),v=x*x*x*x,back=1-powf(1-x,4.f);
    auto [beat,view,h,t,title]=cues[k];
    t+=dt;
    Camera c;
    Flight s;s.custom=true;s.current=view;s.lockLens=true;
    auto mv=[&](V a,V b){return lerp(a,b,u);};
    auto orbit=[&](V center,V v,float a,float b,float crane){
        return center+yawed(v,(a+(b-a)*u)*PI/180)+V{0,crane*u,0};
    };
    auto local=[&](Placement site,V eye,V aim,float lens){c={site(eye),site(aim),lens};};
    switch(beat){
      case 0:case 72:{
        // Same 3D camera spline, lighting, simulation and water clock across the loop.
        float a=frame/fps;if(a>20)a-=filmLength;
        t=16+a;
        float rise=blend((a+2.82f)/2.85f);
        float rush=powf(std::max(0.f,a/2.4f),6.f);
        float push=blend((a-1.12f)/1.28f);
        V target={273,55+18*rise+6*rush,-840};
        V eye=V{273,0,-840}+yawed({-383+15*a+74*rush,12+12*(1-rise)+8*push,0},.094f*a);
        local(parl,eye,target,32.f-1.1f*a-7*rush);
        h=19.78f-1.53f*blend((a-.68f)/1.58f);
        s.bank=-2*rush;
        break;}
      case 6:{
        float z=.52f*back+.48f*x;
        local(parl,lerp({106,43,-886},{119,57,-838},z),{259,80,-840},23-2*z);
        s.iris=2.4f;break;}
      case 8:{
        V target={-363,108,285};
        local(royal,orbit(target,{191,-13,0},-13,10,23),target+V{0,-21*u,0},16+14*back+4*u);
        s.iris=1.8f;break;}
      case 12:case 14:{
        auto car=[&](V o){return streetcar(0,t)+yawed(o,tramAngle(0,t));};
        if(beat==12){
            c={car(mv({-3.9f,2.77f,19.86f},{-2.09f,2.57f,18.74f})),car({0,2.63f,13.41f}),22-1*u};
            s.iris=4.7f;
        }else{
            c={car(mv({-14.5f,3.66f,24.5f},{-18.5f,4.3f,19.5f})),car(mv({0,2.35f,4},{0,2.22f,2.3f})),33+6*u};s.iris=3.75f;
        }break;}
      case 16:{
        // Swoop under the suspended lantern, hold the horizon, then ease over the traffic.
        float q=.69f*x+.31f*back,dx=-166+159*q;
        float dip=blend(q*3.1f),climb=blend((q-.52f)/.48f);
        float y=20.1f-4.15f*dip+5.5f*climb;
        float z=.9f*(1-dip)-2.1f*climb;
        local(chain,{dx,y,z},{dx+62,17.7f-2.46f*dip+3*climb,0},49+8*dip-14*climb);
        s.bank=-3.4f*(1-dip)+3.2f*climb;s.iris=.94f;
        break;}
      case 24:{
        V center={-101,17,0};
        local(chain,orbit(center,{-96,-9,0},46,88,20),mv({-87,16,4},{-75,17,2}),32.f-5*u);
        s.bank=2.2f*(1-u);s.iris=2.4f; break;}
      case 28:local(cable,mv({-227,33,62},{-224,36,62}),mv({-260,37,51},{-260,39,51}),28-1.6f*u);s.iris=3.2f;break;
      case 30:local(bastion,mv({-180,100,-457},{-172,107,-431}),{-401,102,-409},22-1.2f*u);s.iris=2.f;break;
      case 32:{
        c={mv({924,31,1630},{841,45,1573}),mv({822,24,1492},{748,27,1484}),36+3*u};
        s.bank=-1.8f+3.6f*u;break;}
      case 36:local(bme,mv({-110,21,2203},{-117,26,2175}),{-271,28,2150},26+1.f*u);s.iris=2.1f;break;
      case 38:local(hotel,mv({-130,28,1875},{-147,35,1859}),{-261,28,1837},34+3*u);s.iris=2.1f;break;
      case 40:{
        auto& route=rail::network()[3];
        auto car=route.pose(route.distance(t));
        c={car.p+yawed(mv({51,8.1f,43},{40,14.8f,56}),car.yaw-PI/2),car.p+V{0,2,0},34-2.4f*u};s.iris=3;break;}
      case 44:{
        local(gell,mv({-307,157,1382},{-304,180,1322}),mv({-395,172,1322},{-395,169,1322}),16.5f+5*u+6*v);
        s.iris=1.9f;break;}
      case 48:{
        float q=.2f*back+.6f*x+.2f*v;
        c={lerp({337,164,1260},{204,209,1111},q),lerp({69,50,64},{-257,53,37},q),23+12*q};
        h=18.36f+1.45f*blend((x-.04f)/.91f);t=6+17*x;
        s.bank=-2.6f*(1-back)+1.4f*v; break;}
      case 56:{
        auto b=vessel(0,t);auto boat=[&](V o){return b.pos+yawed(o,b.yaw);};
        c={boat(mv({-29,8,-37},{-16,4,-40})),boat({-1,4.2f,2}),38-6*u};
        s.iris=2.1f;break;}
      case 60:{
        float q=.53f*back+.47f*x;
        local(chain,lerp({-47,2.35f,133},{-69,2.6f,41},q),mv({-63,15,-3},{-97,13,0}),29+16*q);
        s.bank=1.85f*(1-x);break;}
      case 64:c=shot(18,.10f+.67f*u,t);c.fov-=6+2*u;s.iris=2;break;
      case 67:c=shot(20,.27f+.38f*u,t);c.fov-=3;s.iris=2.8;break;
      case 68:c=shot(19,.29f+.33f*u,t);c.fov-=2+4*u;s.iris=3.2;break;
      case 70:c=shot(7,.40f+.42f*u,t);c.fov=39+6*u;break;
    }
    s.manual=c;s.time=t;s.hour=h;return s;
}
