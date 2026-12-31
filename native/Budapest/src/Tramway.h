#pragma once
#include "Geo.h"
#include "Rails.h"
#include <span>
namespace scene::rail {
// OSM stop nodes, moving vehicle origins and the railhead all share metres.
// Service is accelerated for the exhibition. It has no real time data feed.
// From the next neighbourhood keep the silhouette, roof, wheels and glass.
// Small sign strokes, individual fasteners and faces fall below a pixel.
inline Mesh atDistance(const Mesh& car){
    Mesh result;
    for(size_t i=0;i<car.v.size();i+=3){
        auto v=car.v.data()+i;
        auto ab=v[1].p-v->p,ac=v[2].p-v->p;
        auto surface=cross(ab,ac);
        if(dot(surface,surface)<.0008f && std::max({dot(ab,ab),dot(ac,ac),dot(ab-ac,ab-ac)})<.78f)continue;
        result.v.insert(result.v.end(),v,v+3);
    }
    return result;
}
// On the western grade the elevation raster also picks up rooftops.
// Ease between the sampled low and high points along the street axis.
inline float westGrade(V p){
    float s=.754f*(p.x+1380)-.657f*(p.z+924);
    return 13.781f+3.1f*geo::blend((s-24)/112)-6.66f*geo::blend((s-112)/175)
          +2.4f*geo::blend((s-351)/189)-3.54f*geo::blend((s-532)/291);
}
struct Pose { V p; float yaw; };
struct Track {
    int line,number;
    std::vector<V> nodes;
    std::vector<float> dist,clock;
    std::vector<int> stops;
    float epoch=0,period=0;
    int count=1;
    float span()const{return dist.back();}
    int wrap(int k)const{return std::clamp(k,0,int(nodes.size())-1);}
    V at(float s)const{
        s=std::clamp(s,0.f,span());
        int k=std::max(1,int(std::lower_bound(dist.begin(),dist.end(),s)-dist.begin()));
        return lerp(nodes[k-1],nodes[k],(s-dist[k-1])/(dist[k]-dist[k-1]));
    }
    float distance(float seconds,int car=0)const{
        const float sec=seconds+epoch+car*(period/count);
        float t=sec-period*floorf(sec/period);
        int k=int(std::upper_bound(clock.begin(),clock.end(),t)-clock.begin());
        if(k==0)return 0;
        if(k>=int(clock.size()))return span();
        return std::lerp(dist[k-1],dist[k],(t-clock[k-1])/(clock[k]-clock[k-1]));
    }
    Pose pose(float s)const{
        s=std::clamp(s,0.f,span());
        const V d=at(s+4)-at(s-4);
        return {at(s),atan2f(d.x,d.z)};
    }
    int closest(float x,float z)const{
        int best=0;float r=1e10f;
        for(int i=0;i<int(nodes.size());i++){
            V d=nodes[i]-V{x,nodes[i].y,z};float v=dot(d,d);
            if(v<r){r=v;best=i;}
        }
        return best;
    }
    V fit(V p)const{
        const bool east=line==3||line==4;
        if(number==2){
            p.y=9.24f;
            if(p.z>199 && p.z<485){
                // The promenade's straight section has separately modelled slab track.
                V ref={350.7f,9.32f,337.9f},q=yawed(p-ref,-.38f);
                q.x=std::lerp(q.x,-5.f+(line==0?-1.67f:1.67f),1.f-geo::blend((fabsf(q.z)-80.f)/37.f));
                p=ref+yawed(q,.38f);
            }
            return p;
        }
        p.y=9.081f;
        if(p.z<-1540 && p.x>-410 && p.x<370){
            // Fit both arms of the bent bridge to the same deck as the static rails.
            V q=yawed(p-V{9,0,-1746},p.x<9?-.029f:.476f);
            float a=q.x;
            for(int j=0;j<4;j++){
                float yaw=std::lerp(.029f,-.476f,geo::blend((a+31)/62));
                a=yawed(p-V{9,0,-1746},-yaw).x;
            }
            V deck=geo::margit({a/(a<0?1.51f:1.39f),9.074f,-1650+(east?1.65f:-1.65f)});
            p=lerp(p,deck,1-geo::blend((fabsf(a)-(a<0?349.f:321.f))/38));
        }else if(p.x>1180 && p.x<1800 && p.z>2000){
            V q=yawed(p-geo::petofi.anchor,-geo::petofi.angle);
            if(fabsf(q.z)<24){
                V deck=geo::petofi({q.x,9.074f,2770+(east?-1.65f:1.65f)});
                p=lerp(p,deck,1-geo::blend((fabsf(q.x)-231)/42));
            }
        }else if(p.x< -665)p.y=westGrade(p);
        return p;
    }
    Track(int id,int no,std::span<const Node> route):line(id),number(no){
        // Uniform sampling before corner filtration prevents the density of
        // OSM control points from changing the radius of a bend.
        std::vector<V> path;
        V previous{}; float station=0;

        for(auto a:route){
            V b{a.x,0,a.z};
            if(path.empty()){path.push_back(b);dist.push_back(0);}
            else{
                float size=length(b-previous);
                if(size>.01f){station+=size;path.push_back(b);dist.push_back(station);}
            }
            previous=b;
        }
        nodes.swap(path);
        for(float s=0;s<span();s+=2){
            V smooth=(at(s-4)+at(s+4)+2*(at(s-2)+at(s+2))+3*at(s))*(1.f/9);
            path.push_back(fit(smooth));
        }
        path.push_back(fit(nodes.back()));
        nodes.clear();dist.clear();
        for(auto p:path){
            if(!nodes.empty()&&length(p-nodes.back())<.1f)continue;
            dist.push_back(nodes.empty()?0.f:dist.back()+length(p-nodes.back()));
            nodes.push_back(p);
        }
        for(auto a:route)if(a.stop)stops.push_back(closest(a.x,a.z));
        // Constrain speed by lateral acceleration, then propagate braking
        // and acceleration envelopes from each station in both directions.
        int N=int(nodes.size());
        std::vector<float> speed(N);
        for(int i=0;i<N;i++){
            V a=nodes[i]-nodes[wrap(i-4)],b=nodes[wrap(i+4)]-nodes[i];
            float turn=length(norm(a)-norm(b));
            speed[i]=std::min(number==2?10.6f:11.5f,sqrtf(8.3f/std::max(.01f,turn)));
        }
        for(int k:stops)speed[k]=0;
        for(int i=1;i<N;i++)speed[i]=std::min(speed[i],sqrtf(speed[i-1]*speed[i-1]+2.2f*(dist[i]-dist[i-1])));
        for(int i=N-1;i>0;i--)speed[i-1]=std::min(speed[i-1],sqrtf(speed[i]*speed[i]+2.48f*(dist[i]-dist[i-1])));
        std::vector<V> p2;std::vector<float> d2;
        int stop=0;float time=0;
        for(int i=0;i<N;i++){
            if(i)time+=2*(dist[i]-dist[i-1])/(speed[i]+speed[i-1]);
            p2.push_back(nodes[i]);d2.push_back(dist[i]);clock.push_back(time);
            if(speed[i]==0){
                stops.at(stop++)=int(clock.size()-1);
                if(i&&i<N-1){
                    time+=number==2?6.f:7.f;
                    p2.push_back(nodes[i]);d2.push_back(dist[i]);clock.push_back(time);
                }
            }
        }
        period=number==2?780.f:1050.f;
        // Keep duplicate positions only in the timing table. at() takes the
        // first identical station and interpolates from the last on departure.
        nodes.swap(p2);dist.swap(d2);
        count=number==2?13:10;
        constexpr float launch[][3]={{345,333,5.13f},{177,-282,15.3f},{1523,2227,5.8f},{78,-1709,5.8f},{1454,2271,5.8f},{200,-1649,5.8f}};
        auto a=launch[line];epoch=clock[closest(a[0],a[1])]-a[2];
        // Lines 4 and 6 alternate on the shared Grand Boulevard alignment.
        // Their branches take different times to reach the first common stop.
        if(line==2)epoch=765.f+clock[stops[2]]-110.7f-6.5f*105.f;
        if(line==4)epoch=237.34f+6.5f*105.f;
    }
};
inline const auto& network(){
    static const std::array<Track,6> lines{Track(0,2,lane0),Track(1,2,lane1),Track(2,4,lane2),Track(3,4,lane3),Track(4,6,lane4),Track(5,6,lane5)};
    return lines;
}
}
