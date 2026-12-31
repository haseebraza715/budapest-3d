// Lettering lives in the sky matte. The dome can pass in front of the descender.
inline void heading(std::vector<uint32_t>& pixels,int w,int h,float n){
    using namespace geo;
    float a=n/fps;
    if(a>filmLength-1.f)a-=filmLength;
    if(a<-.56f||a>2.32f)return;
    const float sc=w/1920.f,up=blend((a+.55f)/.55f),down=blend((a-1.48f)/.52f);
    float opacity=up*(1.f-down);
    if(opacity<.001f)return;
    const int sh=std::min(h,int(698*sc));
    std::vector<uint8_t> image(w*sh);
    auto color=CGColorSpaceCreateDeviceGray();
    auto ctx=CGBitmapContextCreate(image.data(),w,sh,8,w,color,kCGImageAlphaNone);
    CGColorSpaceRelease(color);
    CGContextSetGrayFillColor(ctx,1,1);
    float sc2=sc*(.99f+.035f*a+.14f*down-.04f*(1-up));
    CGContextTranslateCTM(ctx,w*.5f,sh-sc*(214-8*a+85*(1-up)+157*down));
    CGContextScaleCTM(ctx,sc2,sc2);
    auto line=[&](CFStringRef name,NSString *s,float size,float track,float y,float dx=0){
        auto font=CTFontCreateWithName(name,size,nullptr);
        NSDictionary* attrs=@{(__bridge NSString*)kCTFontAttributeName:(__bridge id)font,
                    (__bridge NSString*)kCTKernAttributeName:@(track),
                    (__bridge NSString*)kCTForegroundColorFromContextAttributeName:@YES};
        auto text=CTLineCreateWithAttributedString((__bridge CFAttributedStringRef)[[NSAttributedString alloc] initWithString:s attributes:attrs]);
        auto bounds=CTLineGetBoundsWithOptions(text,kCTLineBoundsUseGlyphPathBounds);
        CGContextSetTextPosition(ctx,dx-CGRectGetMidX(bounds),y-CGRectGetMidY(bounds));
        CTLineDraw(text,ctx);
        CFRelease(text);CFRelease(font);
    };
    line(CFSTR("BodoniSvtyTwoITCTT-BookIta"),@"Budapest",285,-11,0,-4);
    auto star=[&](float x,float y,float r,float ph){
        r*=.91f+.15f*sinf(a*4+ph);
        CGContextSaveGState(ctx);CGContextTranslateCTM(ctx,x,y);
        CGContextRotateCTM(ctx,.08f*(a+ph));
        CGContextScaleCTM(ctx,r,r*1.4);CGContextMoveToPoint(ctx,0,1);
        CGContextAddCurveToPoint(ctx,.065,.20,.18,.086,1,0);
        CGContextAddCurveToPoint(ctx,.18,-.086,.065,-.2,0,-1);
        CGContextAddCurveToPoint(ctx,-.065,-.2,-.18,-.086,-1,0);
        CGContextAddCurveToPoint(ctx,-.18,.086,-.065,.2,0,1);
        CGContextFillPath(ctx);CGContextRestoreGState(ctx);
    };
    star(-561,11,20,0);star(558,12,20,1);star(590,39,7.6,1.23);
    CGContextRelease(ctx);
    auto data=(uint8_t*)pixels.data();
    for(int y=0;y<sh;y++)for(int x=0;x<w;x++){
        size_t i=size_t(y)*w+x;
        auto p=data+4*i;
        float nd=1.f-.22f*opacity*blend((.55f-float(y)/h)/.49f);
        for(int b=0;b<3;b++)p[b]=uint8_t(.5f+nd*p[b]);
        if(!image[i])continue;
        float k=image[i]*p[3]*opacity/65025.f;
        float shine=expf(-powf((x/float(w)-.25f-.34f*a+.082f*y/h)*20,2.f));
        p[0]+=(207+42*shine-p[0])*k;p[1]+=(240+14*shine-p[1])*k;p[2]+=(255-p[2])*k;
    }
}
