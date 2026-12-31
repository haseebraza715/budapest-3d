// Reproduce a photographic framing with the regular scene and lighting.
#include <sstream>
inline int survey(Renderer& r,const char* file,const char* folder){
    std::ifstream input(file);
    if(!input)return 2;
    NSString* output=@(folder);
    if(![[NSFileManager defaultManager] createDirectoryAtPath:output withIntermediateDirectories:YES attributes:nil error:nil])return 1;
    int count=0;
    std::string row;
    while(std::getline(input,row)){@autoreleasepool{
        if(row.empty()||row.front()=='#')continue;
        std::istringstream fields(row);
        int w,h;
        Flight s;s.select(0);s.custom=true;s.lockLens=true;
        auto& c=s.manual;
        float hour;
        std::string name;
        if(!(fields>>name>>w>>h>>hour>>s.time>>c.fov>>c.eye.x>>c.eye.y>>c.eye.z>>c.aim.x>>c.aim.y>>c.aim.z)
            ||name.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789-")!=std::string::npos
            ||w<64||h<64||w>6144||h>6144||c.fov<=.1f||c.fov>=165||length(c.aim-c.eye)<.1f||length(c.right())<.5f)return 2;
        s.setHour(hour);
        auto dest=[output stringByAppendingPathComponent:@((name+".png").c_str())];
        auto target=r.tex(w,h,Renderer::finalColor,true);
        picture(readFrame(r,s,target),[NSURL fileURLWithPath:dest],w,h);
        ++count;
    }}
    fprintf(stderr,"%d camera matches rendered\n",count);
    return count?0:2;
}
