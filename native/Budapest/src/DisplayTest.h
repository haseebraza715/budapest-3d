#pragma once
#include <mutex>
#include <memory>
#include <vector>
#include <algorithm>
#include <cstdio>
namespace scene {
// Opt-in measurement of actual CAMetalDrawable presentation, including
// vertical sync, CPU time, and skipped refreshes between camera cuts.
struct DisplayTest {
    static constexpr int warmUp=36,perView=24,total=nViews*perView;
    std::mutex lock;
    std::vector<double> times;
    // Current drawables can exist even when WindowServer suppresses timestamps.
    // Keep main-thread submissions separate from actual onscreen presentation.
    std::vector<double> submissions;
    unsigned sentViews=0;
    void sent(double t,int view){
        submissions.push_back(t);sentViews|=1u<<view;
    }
    unsigned visits=0;
    int submitted=-warmUp;
    bool closing=false;
    void prepare(Flight& s){
        if(submitted>=0&&submitted<total){
            s.select(submitted/perView);
            s.phase=3.f+float(submitted%perView)/60.f;
        }
    }
    void record(double t,int view){
        if(t<=0||!std::isfinite(t))return;
        std::lock_guard<std::mutex> guard(lock);
        times.push_back(t);visits|=1u<<view;
    }
    void report(int w,int h){
        std::lock_guard<std::mutex> guard(lock);
        if(submissions.size()>=2 && submissions.back()>submissions.front()){
            double seconds=submissions.back()-submissions.front();
            std::fprintf(stderr,"Window %d x %d, %zu/%d drawable submissions, %d views in %.3fs, %.2f submissions/s\n",
                w,h,submissions.size(),total,__builtin_popcount(sentViews),seconds,(submissions.size()-1)/seconds);
        }
        std::sort(times.begin(),times.end());
        if(times.size()<2||times.back()<=times.front()){
            std::fprintf(stderr,"No presentation timestamps from display.\n");
            return;
        }
        std::vector<double> intervals;
        for(size_t j=1;j<times.size();j++)
            intervals.push_back(1000*(times[j]-times[j-1]));
        std::sort(intervals.begin(),intervals.end());
        double seconds=times.back()-times.front();
        std::fprintf(stderr,"Live %d x %d, %zu/%d frames presented from %d views, %.3fs, %.2f fps, median %.2f ms, p95 %.2f ms\n",
            w,h,times.size(),total,__builtin_popcount(visits),seconds,intervals.size()/seconds,
            intervals[intervals.size()/2],intervals[intervals.size()*95/100]);
    }
};
}
