#pragma once
#include "Geometry.h"
#include <initializer_list>

namespace scene::people {
enum class Pose {Walk,Rest,Seat,Dance};
constexpr V up{0,1,0},front{0,0,1},right{1,0,0};
struct Ring { V p; float width,depth; C c; };
// While this points to a list, each standing or seated figure notes who it is,
// so the city export can swap in a detailed body nearby. The note rides in a
// glow value far too small to reach the packed mesh.
struct Sitter { V root,first,second,third; float yaw; int id; Pose pose; unsigned other,another,size; };
inline std::vector<Sitter>* ledger=nullptr;

// Elliptic sections share a rim at each joint. The upper ring colors each strip.
template<int N=8>
inline void loft(Mesh& m,V x,V z,std::initializer_list<Ring> shape,float glow){
    static const auto circle=[]{
        std::array<V,N> table{};
        for(int i=0;i<N;i++)table[i]={sinf(i*(2*PI/N)),0,cosf(i*(2*PI/N))};
        return table;
    }();
    V prev[N],next[N];
    bool first=true;
    for(auto r:shape){
        for(int i=0;i<N;i++)next[i]=r.p+x*(circle[i].x*r.width)+z*(circle[i].z*r.depth);
        if(!first)for(int i=0,j=N-1;i<N;j=i++)
            m.quad(prev[j],prev[i],next[i],next[j],r.c,glow);
        for(int i=0;i<N;i++)prev[i]=next[i];
        first=false;
    }
}
inline C shade(C c,float t){
    auto channel=[=](int shift){return C(std::min(255.f,((c>>shift)&255)*t));};
    return (channel(16)<<16)|(channel(8)<<8)|channel(0);
}

// Use the slopes on both sides of a ring to round muscle and cloth highlights.
// Emit by index, including fixed triangle fans at the poles, so a moving joint
// cannot change the number of vertices when the arm or leg straightens.
template<int N=8>
inline void contour(Mesh& m,V x,V z,std::initializer_list<Ring> shape,float glow,int finish=0,int seam=-1,V seamZ={}){
    static const auto circle=[]{
        std::array<V,N> q{};
        for(int i=0;i<N;i++)q[i]={sinf(2*PI*i/N),0,cosf(2*PI*i/N)};
        return q;
    }();
    Vertex rows[2][N];
    for(int k=0;k<int(shape.size());k++){
        const auto& r=shape.begin()[k];
        const auto& a=shape.begin()[k?k-1:k];
        const auto& b=shape.begin()[k+1<int(shape.size())?k+1:k];
        // Bias the drape diagonally around the body rather than drawing
        // horizontal bands. The same pattern travels with the wearer.
        const bool fabric=finish==1&&k>1&&k<int(shape.size())-2;
        const bool hair=finish==2;
        auto row=rows[k&1],prev=rows[1-(k&1)];
        for(int i=0;i<N;i++){
            V u=x*circle[i].x,v=z*circle[i].z;
            V axis=b.p-a.p+u*(b.width-a.width)+v*(b.depth-a.depth);
            V tangent=x*(circle[i].z*(r.width+.001f))-z*(circle[i].x*(r.depth+.001f));
            V n=norm(cross(tangent,axis));
            V point=r.p+u*r.width+v*r.depth;
            float gain=1;
            if(fabric){
                float pleat=circle[(i*3+k)%N].x,grain=circle[(i+2*k)%N].z;
                point+=norm(b.p-a.p)*(.007f*grain+.003f*pleat)+(u+v)*(.003f*pleat);
                n=norm(n+norm(tangent)*(.13f*pleat)+norm(axis)*(.085f*grain));
                gain+=.061f*pleat+.054f*grain;
            }else if(hair){
                float ridge=circle[(5*i+k)%N].x;
                gain+=.17f*ridge+.085f*circle[(i+2*k)%N].z;
                point+=(u+v)*(.0025f*ridge);
                n=norm(n+norm(tangent)*(.13f*ridge));
            }
            if(k==seam){
                point=r.p+u*r.width+seamZ*(circle[i].z*r.depth);
                n=norm(u+seamZ*circle[i].z);
            }
            float light=glow>0?.82f+.17f*n.z+.14f*n.y+.08f*n.x:.96f+.08f*n.y;
            row[i]={point,shade(r.c,light*gain),n,glow};
        }
        if(!k)continue;
        // Keep short contrasting trim and skin/clothing boundaries crisp.
        if(a.c!=r.c && !hair){
            auto delta=[&](int shift){return abs(int((a.c>>shift)&255)-int((r.c>>shift)&255));};
            if(delta(16)+delta(8)+delta(0)>108)
                for(int i=0;i<N;i++)prev[i].color=row[i].color;
        }
        for(int i=0,j=N-1;i<N;j=i++){
            if(a.width>0){m.v.push_back(prev[j]);m.v.push_back(prev[i]);m.v.push_back(row[i]);}
            if(r.width>0){m.v.push_back(prev[j]);m.v.push_back(row[i]);m.v.push_back(row[j]);}
        }
    }
}
inline void draw(Mesh& m,V p,float yaw,int id,float phase,Pose pose){
    auto start=m.v.size();
    bool walk=pose==Pose::Walk,seat=pose==Pose::Seat,dance=pose==Pose::Dance;
    bool street=walk||pose==Pose::Rest;
    float g=street?0:.045f;
    unsigned key=unsigned(id)*2654435761u+34587u;
    constexpr C skin[]={0xc78963,0x8b523d,0xe6b192,0xae7153,0x724432,0xe0a47e,0xd19a76};
    constexpr C hair[]={0x312224,0x78422b,0x261e20,0x50332b,0xb48958,0x221e1e,0x87472a,0x43342d};
    constexpr C tops[]={0x752c3c,0x242529,0x343c4d,0xe8ded2,0x583c4c,0xb17744,0x677689,0x28413b,0x302d33,0xb8afa2};
    constexpr C pants[]={0x2a3041,0x404458,0x28242e,0x49617b,0x63524c};
    C face=skin[(key>>14)%7],locks=hair[(key>>9)%8],shirt=tops[(key>>16)%10],jeans=pants[(key>>6)%5];
    C sole=id%3?0xd8cfbc:0x28242a,shoe=id%4?0x352e31:0xc4b59e,gold=0xe1b96d;
    bool fitted=(key>>25)&1,sleeveless=fitted&&!street&&id%3;
    bool jacket=street||(!sleeveless&&(key>>20)%3==0);
    bool dress=sleeveless&&!seat&&(key>>12)%3==1;
    bool stripes=!jacket&&!sleeveless&&(key>>7)%4==1;
    bool suit=street&&!fitted&&(key>>3)%3==0,coat=street&&!suit&&(key>>6)%4==1,hat=street&&(key>>13)%6==0;
    if(suit){shirt=key&4?0x20242e:0x3a3d42;jeans=shirt;}
    if(coat)shirt=std::array<C,4>{0x8a6a48,0x2b2e38,0x5c2630,0x6b6a5e}[(key>>10)%4];
    C trim=shade(shirt,.65f), lining=suit?0xf1eee6:key&2?0xd1c9b9:0x27272c;
    float scale=seat?1.f:.913f+.015f*((key>>17)%11);
    float breadth=(fitted?.885f:.993f)+.029f*((key>>5)%5);
    float seed=(key>>20)*.014f;
    int mode=(key>>8)%6;
    float a=dance?phase*5.88f+1.41f*sinf(seed)+.21f*sinf(.94f*phase+seed):walk?phase:0;
    float beat=sinf(a),rock=sinf(.5f*a+seed),stride=cosf(a),slow=sinf(.247f*a+seed);
    float sway=dance?(.057f+.012f*(mode%4))*rock+.017f*slow:walk?.023f*beat:.054f*sinf(seed);
    float twist=dance?.28f*cosf(.5f*a+seed)+.23f*slow:walk?.135f*stride:.23f*sinf(seed);
    V x=yawed(right,twist),z=yawed(front,twist);
    V hip{sway,seat?.576f:dance?.873f+(.019f+.009f*(mode%3))*beat:
        walk?.907f-.036f*stride*stride:.918f,dance?.032f*stride:0};
    V shoulder=hip+V{dance?-.081f*rock+.046f*slow:walk?-.009f*beat:seat?0:-.026f*sinf(seed),
        .493f+.006f*((key>>11)%6),seat?.09f:dance?.054f+.042f*stride:walk?.055f:.074f};
    V waist=lerp(hip,shoulder,.32f),chest=lerp(hip,shoulder,.76f);
    float tilt=dance?.144f*sinf(a*.5f+seed+.4f):walk?-.039f*beat:.092f*sinf(seed);
    x=x*cosf(tilt)+up*sinf(tilt);
    float w=.178f*breadth,mid=(fitted?.133f:.155f)*breadth+(jacket?.011f:0);
    float jacketEnd=jacket?-.004f:.022f, hem=.18f+(jacket?.008f:0);
    contour<8>(m,x,z,{{hip-up*.093f,0,0,jeans},{hip-up*.033f-z*.006f,.174f,.11f,jeans},
        {hip+up*.058f,.158f,.104f,jeans},{hip+up*.092f,.142f,.096f,0x30262a},
        {hip+up*.106f,0,0,jeans}},g);
    V low=hip+up*jacketEnd;
    contour<12>(m,x,z,{{low,0,0,trim},{low,hem,.134f,trim},
        {low+up*.018f-z*.004f,hem+.004f,.138f,trim},
        {lerp(low,waist,.73f)-z*.008f,mid+.016f,.121f,shirt},
        {waist+z*.003f,mid,.111f,shade(shirt,.89f)},
        {waist+up*.024f-z*.002f,mid+.008f,.122f,shade(shirt,1.08f)},
        {lerp(waist,chest,.5f),mid+.008f,.113f,shade(shirt,.93f)},
        {chest-up*.035f,w,.126f,shirt},{chest+z*.01f,w+.006f,.137f,stripes?lining:shirt},
        {shoulder-up*.036f,w+.02f,.114f,shirt},{shoulder+up*.012f,w-.022f,.099f,shirt},
        {shoulder+up*.046f,.098f,.079f,shirt},{shoulder+up*.052f,.084f,.077f,trim},
        {shoulder+up*.053f,.054f,.052f,shade(face,.66f)},
        {shoulder+up*.159f+z*.022f,.047f,.049f,shade(face,.79f)}},g,1);
    if(dress){
        contour<12>(m,x,z,{{hip-up*.257f+front*.049f,.242f,.212f,shirt},
            {hip-up*.242f+front*.048f,.24f,.209f,trim},
            {hip-up*.101f+front*.026f,.22f,.181f,shirt},{hip+up*.071f,.194f,.149f,shirt}},g);
    }
    if(coat){
        contour<12>(m,x,z,{{hip-up*.40f+front*.01f,.215f,.175f,trim},
            {hip-up*.385f+front*.01f,.218f,.178f,shirt},{hip-up*.12f,.196f,.158f,shirt},
            {hip+up*.075f,.186f,.143f,shade(shirt,.93f)}},g);
    }
    if(suit)m.quad(shoulder+up*.03f+z*.104f-x*.014f,shoulder+up*.03f+z*.104f+x*.014f,
                   waist+z*.146f+x*.024f,waist+z*.146f-x*.024f,key&8?0x7a1f2b:0x1f3556,g);
    if(jacket){
        V collar=shoulder+up*.038f+z*.092f,lapel=chest+z*.153f;
        for(float s:{-1.f,1.f}){
            V side=x*s;
            m.quad(collar,collar+side*.059f,lapel+side*.034f,lapel,lining,g);
            m.quad(lapel,lapel+side*.034f,waist+z*.128f+side*.013f,waist+z*.128f,lining,g);
            m.tri(collar+side*.053f,collar+side*.117f-z*.027f,lapel+side*.033f,trim,g);
            m.tri(lapel+side*.105f-z*.018f,collar+side*.055f,waist+z*.132f+side*.021f,shade(shirt,1.2f),g);
        }
        m.beam(low+z*.141f,waist+z*.128f,.008f,trim,g);
        contour<10>(m,x,z,{{shoulder+up*.023f-z*.019f,.118f,.096f,trim},
             {shoulder+up*.073f-z*.018f,.093f,.079f,shirt},
             {shoulder+up*.079f-z*.018f,.087f,.068f,trim}},g);
        if(street&&key%3==1){
            V bag=chest-z*.165f-up*.085f;
            contour(m,x,z,{{bag-up*.201f,0,0,trim},{bag-up*.192f,.143f,.086f,0x2d3134},
                {bag-up*.116f,.149f,.1f,0x514339},
                {bag+up*.106f,.139f,.092f,0x544638},{bag+up*.18f,.12f,.068f,0x43352c},
                {bag+up*.19f,0,0,0x382f2a}},g);
            V pocket=bag-z*.083f-up*.076f;
            contour<8>(m,x,z,{{pocket-up*.082f,.102f,.026f,0x2b2623},
                {pocket-up*.067f,.112f,.047f,0x42362b},{pocket+up*.052f,.116f,.044f,0x584535},
                {pocket+up*.062f,.107f,.04f,0x28231e},{pocket+up*.077f,.088f,.026f,0x524032}},g);
            m.beam(pocket+up*.051f-z*.044f,pocket+up*.027f-z*.05f,.009f,0xb9996d);
            for(float s:{-1.f,1.f}){
                V strap=shoulder+x*(s*.124f)+up*.04f;
                m.beam(bag+up*.125f+x*(s*.088f),strap,.032f,0x352d2a);
                m.beam(strap,chest+x*(s*.112f)+z*.129f,.031f,0x352d2a);
                m.beam(chest+x*(s*.112f)+z*.129f,waist+x*(s*.193f),.031f,0x352d2a);
            }
        }
    }
    for(float s:{-1.f,1.f}){
        // A linear stance cancels root translation. Ease forward on the free leg.
        float u=a/(2*PI)+(s<0?.5f:0);u-=floorf(u);
        float swing=std::max(0.f,(u-.56f)/.44f);
        float reach=.347f/scale;
        float advance=walk?reach*(u<.56f?1-2*u/.56f:-cosf(PI*swing)):seat?.391f:s*(dance?.079f:.119f*sinf(seed*2));
        float step=std::max(0.f,-s*rock);
        float lift=walk?.119f*sinf(PI*swing)*(1.19f-.55f*swing):dance?.067f*step:0;
        if(dance)advance+=s*(.046f*slow+.083f*step*beat);
        float pitch=walk?-.46f*sinf(2*PI*swing)*sinf(PI*swing):dance?-.25f*step:0;
        lift=std::max(lift,std::max(-.205f*pitch,.081f*pitch));
        V ankle{s*(walk?.072f:dance?.137f+.052f*step:.097f+.019f*slow),.089f+lift,advance};
        V joint=hip+yawed(right,-twist*.69f)*(s*.093f);
        V axis=norm(ankle-joint);
        V bend=norm(front-axis*axis.z+right*(s*(dance?.23f+.12f*rock:.086f)));
        V knee=(joint+ankle)*.5f+bend*sqrtf(std::max(0.f,.427f*.427f-dot(ankle-joint,ankle-joint)*.25f));
        C trouser=dress?shade(face,.73f):jeans,crease=shade(trouser,.73f);
        float cuffWidth=dress?.039f:fitted?.043f:.052f;
        // Both leg segments share the same knee rim even when seated.
        V kneeForward=norm(cross(right,joint-ankle));

        contour(m,right,front,{{ankle-up*.02f,cuffWidth,.061f,trouser},
            {ankle+up*.023f,cuffWidth+.003f,.064f,crease},
            {ankle+up*.045f,cuffWidth+.008f,.069f,trouser},
            {lerp(ankle,knee,.28f),cuffWidth,.057f,trouser},
            {lerp(ankle,knee,.63f)-front*.013f,.063f,.073f,trouser},{knee,.057f,.062f,trouser}},g,1,5,kneeForward);
        V thigh=norm(joint-knee);
        V legTop=dress?lerp(knee,joint,.54f):joint;
        contour(m,right,norm(cross(right,thigh)),{{knee,.057f,.062f,trouser},
            {knee+thigh*.042f,.061f,.067f,trouser},
            {lerp(knee,legTop,.72f),dress?.065f:.086f,dress?.072f:.103f,trouser},
            {legTop,dress?.066f:.072f,dress?.073f:.084f,trouser}},g,0,0,kneeForward);
        V toe=yawed(front,s*.113f)*cosf(pitch)+up*sinf(pitch),foot=ankle+toe*.061f;
        V side=yawed(right,s*.113f),vertical=cross(toe,side);
        contour<8>(m,side,toe,{{foot-vertical*.089f,0,0,sole},{foot-vertical*.089f,.059f,.139f,sole},
            {foot-vertical*.068f,.06f,.14f,sole},{foot-vertical*.04f,.058f,.129f,shoe},
            {ankle+vertical*.006f+toe*.016f,.051f,.083f,shoe},
            {ankle+vertical*.022f,.049f,.063f,shade(shoe,.7f)},{ankle+vertical*.022f,0,0,shoe}},g);
        for(int k=0;k<3;k++){
            V laces=ankle+toe*(.057f+.016f*k)+vertical*(.002f-.009f*k);
            m.quad(laces-side*.033f,laces+side*.033f,laces+side*.033f+toe*.006f,laces-side*.033f+toe*.006f,sole,g);
        }
        float wave=sinf(a*.5f+s+seed);
        bool lead=s*(key&1?1:-1)>0;
        bool raised=dance&&(mode==2||(mode==4&&lead));
        V root=shoulder+x*(s*(w-.012f))-up*.045f+up*(raised?.034f:dance?s*.023f*rock:walk?-.012f*s*beat:0);
        V arm=raised?V{s*(.48f+.25f*wave),.63f+.42f*beat+.17f*s*rock,.24f+.24f*slow}:
            dance?V{s*(.31f+.18f*wave+(mode==3?.47f:0)),-.81f,.12f+.31f*stride}:
            V{s*.175f,-1,walk?-.38f*s*stride-.14f:seat?.23f:-.11f};
        V fore=raised?V{s*.49f*wave,1,.19f+.36f*stride+.12f*s*rock}:
            dance?(mode==0?V{-.16f*s,-.84f,.45f+.29f*wave}:
                V{-.42f*s,.24f+.63f*wave+(mode==1&&lead?.61f:0),.67f+.27f*slow}):
            seat?V{-.29f*s,-.49f,1}:walk?V{.012f*s,-1,.27f-.47f*s*stride}:
            V{-.19f*s,-.82f,lead?1.43f:.42f};
        V elbow=root+yawed(norm(arm),twist)*.295f;
        V d=yawed(norm(fore),twist),wrist=elbow+d*.258f;
        V b=norm(elbow-root),l=norm(cross(b,z)),f=cross(l,b);
        C sleeve=sleeveless?face:shirt,cuff=jacket?shirt:face;
        float radius=jacket?.069f:sleeveless?.048f:.058f;
        float jointRadius=jacket?.051f:fitted?.037f:.042f;
        contour<8>(m,l,f,{{root-b*.064f,0,0,sleeve},{root-b*.047f,.048f,.05f,sleeve},{root-b*.016f,radius+.005f,radius+.009f,sleeve},
            {root+b*.122f,radius,radius+.004f,sleeve},{root+b*.144f,radius-.004f,radius,jacket||sleeveless?sleeve:trim},
            {root+b*.151f,jointRadius+.008f,jointRadius+.012f,cuff},
            {elbow,jointRadius,jointRadius,cuff},{elbow+b*.038f,0,0,cuff}},g,jacket);
        l=norm(cross(d,x));f=cross(l,d);
        contour<8>(m,l,f,{{elbow-d*.045f,0,0,cuff},{elbow,jointRadius,jointRadius+.002f,cuff},
            {elbow+d*.076f,jointRadius+.005f,jointRadius+.006f,cuff},{wrist-d*.045f,jacket?.048f:.031f,jacket?.046f:.027f,cuff},{wrist-d*.023f,jacket?.04f:.03f,jacket?.039f:.025f,jacket?trim:face},
            {wrist,.029f,.021f,cuff},
            {wrist+d*.059f,.039f,.02f,face},{wrist+d*.095f,.035f,.014f,face}},g);
        // The bracelet is its own narrow band, so its colour cannot run into the hand.
        if(id%3==1&&s>0)contour<8>(m,l,f,{{wrist-d*.001f,.0305f,.0225f,gold},{wrist+d*.005f,.0305f,.0225f,gold}},g);
        // The thumb opposes the curled fingers, with the little finger shorter.
        V palm=wrist+d*.087f;
        float curl=raised?.16f+.15f*wave:dance?.73f+.26f*wave:.77f;
        for(int j=0;j<4;j++){
            float len=j==0?.8f:j==2?1.04f:.95f;
            V base=palm+l*((j-1.5f)*.018f);
            V finger=d+l*((j-1.5f)*(raised?.168f:.034f))-f*(s*(3-j)*.061f);
            V joint=base+(finger-f*(s*.19f*curl))*(.04f*len);
            V tip=joint+(finger*(1-.54f*curl)-f*(s*curl))*(.033f*len);
            contour<4>(m,l,f,{{base,.0105f,.012f,face},{joint,.009f,.0095f,face},
                {tip,.007f,.0068f,shade(face,.94f)},{tip+d*.004f,0,0,face}},g);
        }
        V thumb=wrist+d*.069f+l*.041f-f*(s*.015f);
        contour<5>(m,l,f,{{wrist+d*.029f+l*.019f,.017f,.015f,face},
            {thumb,.013f,.013f,face},{thumb+d*.034f+l*(raised?.015f:.004f)-f*(s*.014f),0,0,face}},g);
        if(!street&&key%3==1){
            m.beam(shoulder+x*(.066f*s)+z*.058f+up*.045f,shoulder+z*.122f-up*.058f,.005f,gold,.26f);
        }
    }
    float headYaw=twist*.72f+.43f*sinf(seed+a*.31f)+.081f*slow;
    float nod=dance?.141f*stride-.074f+.106f*slow:seat?.112f:.046f+.043f*sinf(seed+a*.22f);
    V h=shoulder+up*(.187f+(dance?.009f*beat:0))+z*.061f;
    x=yawed(right,headYaw);z=yawed(front,headYaw);
    V y=up*cosf(nod)+z*sinf(nod);
    z=cross(x,y);
    float roll=.53f*tilt+.036f*slow;
    x=x*cosf(roll)+y*sinf(roll); y=cross(z,x);
    auto at=[&](float u,float v,float q){return h+x*(u*(fitted?.93f:1.f))+y*(v*(.93f+.018f*(key%5)))+z*q;};
    bool beard=!fitted&&(key>>7)%3==0;
    C jaw=beard?shade(locks,1.34f):shade(face,.92f);
    float cheek=.069f+.002f*((key>>2)%5);
    contour<16>(m,x,z,{{at(0,-.112f,.054f),0,0,jaw},
        {at(0,-.101f,.041f),.031f,.055f,jaw},{at(0,-.081f,.019f),fitted?.046f:.055f,.075f,jaw},
        {at(0,-.06f,.014f),fitted?.055f:.062f,.082f,jaw},
        {at(0,-.043f,.009f),.063f,.088f,shade(face,.95f)},{at(0,-.022f,.006f),cheek,.092f,face},
        {at(0,.004f,-.004f),.074f,.095f,shade(face,.87f)},
        {at(0,.023f,-.003f),.076f,.100f,shade(face,.97f)},
        {at(0,.063f,-.005f),.079f,.096f,face},{at(0,.105f,0),.053f,.061f,face}},g);
    // A soft rose over the wearer's own skin tone.
    auto rosy=[&](float t){auto mix=[&](int k,int to){return C(std::lerp(float((face>>k)&255),float(to),t));};
        return (mix(16,0xb0)<<16)|(mix(8,0x4c)<<8)|mix(0,0x54);};
    int cut=(key>>11)%5;
    float part=key&1?1:-1;
    float volume=.003f*(cut%3);
    contour<12>(m,x,z,{{at(0,-.076f,-.059f),.043f,.034f,shade(locks,.66f)},
        {at(0,-.012f,-.036f),.078f,.076f,locks},
        {at(0,.054f,-.009f),.085f,.109f,locks},
        {at(.008f*part,.088f,.003f),.076f,.096f,locks},
        {at(.014f*part,.121f+volume,.01f),.051f,.064f,shade(locks,1.12f)},
        {at(.018f*part,.129f+volume,.014f),0,0,locks}},g*.6f,2);
    if(hat){
        C felt=std::array<C,4>{0x2a2723,0x6a5440,0x3b424c,0xc9b58d}[(key>>18)%4];
        contour<14>(m,x,z,{{at(0,.086f,.004f),.128f,.142f,shade(felt,.8f)},{at(0,.094f,.004f),.130f,.144f,felt},
            {at(0,.099f,.004f),.091f,.112f,shade(felt,.6f)},{at(0,.112f,.004f),.090f,.111f,felt},
            {at(0,.176f,0),.080f,.099f,felt},{at(0,.186f,0),0,0,shade(felt,1.1f)}},g);
    }
    // Layer a swept fringe over the brow, following the crown.
    for(int k=-2;k<=2;k++){
        float u=k*.026f, arc=.0056f*k*k;
        C streak=shade(locks,1.05f+.11f*sinf(seed+5*k));
        V root=at(.65f*u+.017f*part,.111f+volume*.5f,.082f-arc);
        V end=at(u-.014f*part,.044f+.013f*sinf(seed+k*.84f),.093f-arc+.006f*k*part);
        V crest=at(u,.082f,.1f-arc);
        m.tri(root,crest+x*.016f,end,streak,g*.6f);
        m.tri(root,end,crest-x*.016f,shade(streak,.91f),g*.6f);
    }
    if(cut==1||cut==4){
        float len=cut==1?.303f:.179f;
        float lag=dance?.034f*sinf(a*.5f+seed-.7f):.008f*rock;
        for(int k=-2;k<=2;k++){
            float q=k*.034f;
            V tail=at(lag+q*1.24f,-len+.032f*sinf(k*4.f+seed),-.18f+.014f*k*k);
            C strand=shade(locks,1+.14f*sinf(7.7f*k+seed));
            contour<6>(m,x,z,{{tail,0,0,strand},{tail+y*.054f,.023f,.026f,strand},
                {at(q*1.29f+lag*.7f,-len*.54f,-.142f+.013f*k*k),.032f,.043f,strand},
                {at(q*1.14f,-.059f,-.094f+.012f*k*k),.033f,.047f,strand},
                {at(q,.071f,-.047f),.025f,.062f,strand}},g*.6f,2);
        }
    }else if(cut==2){
        V bun=at(.012f*part,.059f,-.112f);
        contour<10>(m,x,z,{{bun-y*.064f,0,0,locks},{bun-y*.031f,.052f,.044f,locks},
            {bun+y*.012f,.059f,.061f,locks},{bun+y*.046f,.042f,.041f,locks},
            {bun+y*.06f,0,0,locks}},g,2);
    }
    for(float s:{-1.f,1.f}){
        V ear=at(s*.077f,-.014f,-.004f);
        contour<6>(m,x,z,{{ear-y*.03f,0,0,face},{ear-y*.019f,.011f,.013f,face},
            {ear+y*.009f,.014f,.016f,face},{ear+y*.027f,0,0,face}},g);
        m.tri(ear+y*.012f+x*(s*.014f),ear+z*.009f+x*(s*.014f),ear-y*.014f+x*(s*.013f),shade(face,.68f),g);
        if(fitted)m.rod(ear-y*.023f,ear-y*.048f,.004f,4,gold,.26f);
        m.tri(at(.065f*s,.078f,.06f),at(.041f*s,.077f,.091f),at(.072f*s,.002f,.042f),locks,g);
        float blink=1-.84f*std::max(0.f,1-116.f*(1-cosf(.269f*a+seed)));
        V inner=at(.016f*s,.001f,.094f),outer=at(.046f*s,.003f,.079f);
        V eye=at(.031f*s,.002f,.0935f);
        V brow=at(.03f*s,.014f,.091f);
        m.tri(inner,brow,outer,shade(face,.75f),g);
        m.tri(inner,outer,at(.034f*s,-.009f,.088f),shade(face,.86f),g);
        m.quad(inner,eye+y*(.0068f*blink),outer,eye-y*(.0056f*blink),0xe6dfd6,g);
        eye+=z*.0009f;
        V horizontal=(x*s-z*.44f)*.0046f;
        m.quad(eye-horizontal,eye+y*(.0056f*blink),eye+horizontal,eye-y*(.0048f*blink),0x2a1c18,g);
        m.quad(inner,eye+y*(.0052f+.0018f*blink),outer,eye+y*(.0068f*blink),0x4a302a,g);
        m.quad(at(.014f*s,.019f,.099f),at(.038f*s,.023f,.089f),
            at(.054f*s,.017f,.074f),at(.029f*s,.015f,.095f),shade(locks,.79f),g);
        V bridge=at(.006f*s,.012f,.097f),ridge=at(.005f*s,-.031f,.117f);
        V ala=at(.016f*s,-.033f,.099f);
        m.quad(at(0,.017f,.098f),bridge,ridge,at(0,-.032f,.12f),shade(face,1.06f),g);
        m.tri(bridge,ala,ridge,shade(face,.92f),g);
        m.tri(ridge,ala,at(0,-.032f,.12f),face,g);
        m.tri(at(0,-.032f,.119f),at(.014f*s,-.035f,.096f),at(0,-.041f,.095f),shade(face,.61f),g);
        V lip=at(.023f*s,-.059f+(dance?.004f+.002f*rock:.002f*sinf(seed)),.092f);
        m.tri(at(.009f*s,-.034f,.104f),at(.003f*s,-.038f,.108f),at(.013f*s,-.037f,.1f),shade(face,.48f),g);
        m.quad(at(0,-.0625f,.1012f),at(0,-.0565f,.1005f),at(.009f*s,-.0555f,.0995f),lip,rosy(.52f),g);
        m.tri(at(0,-.0625f,.1012f),lip,at(0,-.0695f,.0988f),rosy(.40f),g);
        m.tri(lip,at(0,-.062f,.102f),at(0,-.0635f,.102f),shade(rosy(.5f),.55f),g);
    }
    const V rx=yawed(right,yaw),rz=yawed(front,yaw);
    auto rotate=[&](V v){return rx*v.x+up*v.y+rz*v.z;};
    for(auto i=start;i<m.v.size();i++){
        auto& v=m.v[i];v.p=p+rotate(v.p)*scale;v.n=rotate(v.n);v.color|=32u<<24;
    }
    if(ledger&&(pose==Pose::Rest||seat)){
        // Three well-spread points on the ground plane recover any later move,
        // including the slight shear of the curved riverbank.
        unsigned other=0,another=0;float best=0;V first=m.v[start].p;
        for(auto i=start;i<m.v.size();i++){
            V d=m.v[i].p-first;float far=d.x*d.x+d.z*d.z;
            if(far>best){best=far;other=unsigned(i-start);}
        }
        best=0;V along=m.v[start+other].p-first;
        for(auto i=start;i<m.v.size();i++){
            V d=m.v[i].p-first;float aside=fabsf(d.x*along.z-d.z*along.x);
            if(aside>best){best=aside;another=unsigned(i-start);}
        }
        for(auto i=start;i<m.v.size();i++)m.v[i].glow=(ledger->size()+1)*1e-6f;
        ledger->push_back({p,first,m.v[start+other].p,m.v[start+another].p,yaw,id,pose,other,another,unsigned(m.v.size()-start)});
    }
}
}
