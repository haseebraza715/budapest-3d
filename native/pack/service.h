#pragma once
// Export one distance and time table per directional service. Vehicles
// reuse it with phase offsets, including their actual dwell intervals.
template<class Out> void writeService(Out& out){
  using namespace scene;
  out<<",\"services\":[";
  int index=0;
  for(const auto& r:rail::network()){
    if(index++)out<<',';
    out<<"{\"number\":"<<r.number<<",\"epoch\":"<<r.epoch<<",\"period\":"<<r.period<<",\"count\":"<<r.count<<",\"stops\":[";
    for(size_t n=0;n<r.stops.size();n++)out<<(n?",":"")<<r.stops[n];
    out<<"],\"path\":[";
    for(size_t n=0;n<r.nodes.size();n++){
        auto p=r.nodes[n];
        out<<(n?",":"")<<'['<<p.x<<','<<p.y<<','<<p.z<<','<<r.dist[n]<<','<<r.clock[n]<<']';
    }
    out<<"]}";
  }
  out<<']';
}
