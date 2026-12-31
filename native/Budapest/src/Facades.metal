// Coverage of a strip, including strips thinner than the estimated pixel footprint.
inline float facadeStrip(float x,float radius,float pixel){
    return saturate((radius-abs(x))/pixel+.5f)*min(1.f,2.f*radius/pixel);
}

inline void facade(float3 p,float3 n,float g,float lamps,float3 d,float dist,
                   thread float3& base,thread float3& illumination,thread float& gloss,thread float& glazing){
    bool office=g< -9.5f, school=g< -8.5f && !office;
    bool modern=g< -7.5f && !school;
    bool ornate=g> -1.5f, paired=g< -2.5f && g> -3.5f;
    float2 normal=normalize(n.xz);
    if(normal.x<0 || (normal.x==0 && normal.y<0))normal=-normal;
    float2 tangent=float2(-normal.y,normal.x);
    float u=dot(tangent,p.xz);
    float height=p.y-9.f;
    bool street=height<4.6f && height>=-.3f;
    float pitch=office?2.16f:(school?3.f:(paired?3.96f:(ornate?3.64f:3.32f)));
    float storey=modern?3.22f:(school?3.96f:(ornate?4.04f:3.72f));
    float2 cell=float2(u/pitch+.31f,(height-4.6f)/storey);
    float2 id=floor(cell);
    float2 q=(fract(cell)-.5f)*float2(pitch,storey);
    if(street){q.y=height-2.22f;id.y=-1.f;}
    float x=abs(q.x), y=q.y;
    float bay=fract((id.x+.5f)*.2f);
    bool shop=street && !school && bay>.2f;
    // Restore the original wall paint code after interpolation through half3.
    // Keep bay centres in register with the shop awnings in Ornament.h.
    float3 stucco=base;
    float seed=dot(round(sqrt(stucco)*255.f),float3(.13,.29,.51));
    float style=fract(seed*.733f);
    float axis=fract((id.x+floor(style*5.f)+.5f)/(style<.46f?4.f:7.f));
    bool balcony=!street && !school && !office && axis<(paired?.41f:.21f);
    bool entrance=street && !shop && !school;
    bool principal=ornate && id.y==0.f;
    float w=shop?pitch*.404f:(office?.99f:(modern?1.23f:(paired||school?.99f:.69f)));
    float h=street?1.69f:(office?1.29f:(modern?.85f:(ornate?1.16f:1.03f)));

    if(!street && !modern && !school){
        w+=.21f*(style-.35f)+(balcony?.105f:0.f);
        h+=principal?.12f:.10f*(.5f-style);
    }
    if(entrance){w=modern?.89f:1.04f;h=1.93f;}
    // Distance approximation also runs in reflection passes and divergent triangles.
    float incidence=max(.065f,abs(dot(n,d)));
    float px=max(.009f,dist*.00115f);
    float ax=px*(1.f+abs(dot(tangent,d.xz))*(1.f/incidence-1.f));
    float ay=px*(1.f+abs(d.y)*(1.f/incidence-1.f));
    float detail=1.f-smoothstep(.12f,.62f,max(ax,ay));
    float resolve=1.f-smoothstep(1.08f,3.6f,max(ax,ay));
    float fraction=4.f*w*h/(pitch*(street?4.6f:storey));
    float3 average=stucco*(1.f-.79f*fraction);
    float3 glow=float3(1,.61,.34)*((shop?.024f:.011f)*fraction*lamps);
    gloss=.007f;
    if(resolve<=0.f){
        base=average;
        illumination=glow;
        return;
    }

    float room=hash2(id+seed);
    float shade=hash2(id.yx+float2(31.5f,9.8f)+seed);
    float furnishing=hash2(id+float2(3.6f,12.1f)+seed);
    float arch=(!modern && !school && (entrance || principal || (shop && style>.57f)))?
               (entrance?.79f:(principal?.57f:.38f)):0.f;
    float top=h-arch*(x/w)*(x/w);
    float low=balcony?h+.38f:h;
    float edge=max(y-top,-low-y);
    float pane=saturate((w-x)/ax+.5f)*saturate(.5f-edge/ay);
    float3 wall=stucco*(street?.78f:1.f);
    float2 slope=float2(dot(d.xz,tangent),d.y)/incidence;
    float2 inside=q+slope*(modern?.09f:(entrance?.41f:.235f+.085f*style));
    float reveal=w-abs(inside.x);
    float head=min(h-arch*(inside.x/w)*(inside.x/w)-inside.y,low+inside.y);
    float visible=saturate(reveal/ax+.5f)*saturate(head/ay+.5f);
    float fine=1.f-smoothstep(.048f,.22f,max(ax,ay));
    float bars=0.f,rail=0.f;
    if(detail>0.f){
        float band=street?height-4.4f:abs(y)-storey*.5f;
        float belt=facadeStrip(band,street?.14f:.095f,ay);
        float ledge=facadeStrip(y+low+.085f,.085f,ay)*facadeStrip(x,w+.24f,ax);
        float moulding=facadeStrip(x,w+.16f,ax)*saturate(.5f+(.14f-edge)/ay);
        float shadow=facadeStrip(y+low+.245f,.09f,ay)*facadeStrip(x,w+.2f,ax);
        float contrast=.21f*belt+.31f*ledge-.46f*shadow;
        if(modern){
            // Recessed expansion joints in the spandrels between ribbon windows.
            float seam=facadeStrip(x-.5f*pitch,.022f,ax);
            contrast=-.28f*seam-.42f*facadeStrip(band,.033f,ay)-.29f*shadow+.17f*ledge;
            if(office && !street)
                wall=mix(wall,float3(.081,.108,.119),detail*.69f*facadeStrip(band,.26f,ay));
        }
        if(!modern){
            // Rain wash streaks below the stone sills and soot towards street level.
            float wash=noise2(float2(u*1.87f,height*.36f));
            float lime=noise2(float2(u*.34f,height*.41f)+seed);
            float run=saturate((-.13f-low-y)*12.f)*saturate(1.f+(low+y)*1.42f)
                     *facadeStrip(x-w-.065f,.19f,ax);
            contrast+=.14f*(lime-.5f)+.087f*(wash-.5f)-run*(.12f+.21f*wash);
            contrast-=.23f*saturate(1.f-height*.57f)*(.66f+wash);
            contrast-=.22f*facadeStrip((street?band:y-storey*.5f)+.22f,.12f,ay);
            float stone=saturate(moulding+belt+ledge);
            wall=mix(wall,float3(.742f,.628f,.485f),.45f*detail*stone);
            // Stepped limestone surrounds. A broad shade under the hood remains
            // readable after the narrow bead and drip edge become subpixel.
            float jambEdge=facadeStrip(x-w-.123f,.047f,ax)*facadeStrip(y,h+.13f,ay);
            float bead=facadeStrip(x-w-.196f,.029f,ax)*facadeStrip(y,h+.13f,ay);
            contrast+=.26f*jambEdge-.32f*bead;
            if(!street && (paired||ornate)){
                float panel=facadeStrip(y+low+.415f,.124f,ay)*facadeStrip(x,w-.13f,ax);
                contrast-=.19f*panel;
            }
            float crown=principal?.34f*max(0.f,1.f-x):0.f;
            float lintel=facadeStrip(y-h-.22f-crown,.084f,ay)*facadeStrip(x,w+.33f,ax);
            contrast+=.20f*moulding+.34f*lintel-.31f*facadeStrip(y-h-.09f-crown,.058f,ay)*facadeStrip(x,w+.26f,ax);
            if(arch>0.f){
                float key=facadeStrip(q.x,.145f+.10f*clamp(y-h,-.14f,.235f),ax)*facadeStrip(y-h-.055f,.18f,ay);
                if(y>h-.14f)contrast+=.39f*key;
            }
            if(street || ornate){
                float joint=fract(height*2.f+.5f)-.5f;
                contrast-=(street?.29f:.105f)*facadeStrip(joint*.5f,.019f,ay);
            }
        }
        wall*=max(.24f,1.f+contrast*detail);
        if(shop){
            float3 fascia=fract(seed*.37f+floor(id.x*.2f)*.33f)>.5f?
                          float3(.019,.076,.059):float3(.134,.037,.022);
            wall=mix(wall,fascia,detail*facadeStrip(y-1.83f,.224f,ay)*facadeStrip(x,w+.135f,ax));
        }
        // The sash, transom and glazing beads occupy the recessed plane.
        float muntin=paired||school||shop?w*.34f:0.f;
        float vertical=facadeStrip(abs(inside.x)-muntin,shop?.062f:.042f,ax);
        float horizontal=facadeStrip(inside.y-h*(modern?-.55f:.46f),shop?.072f:.054f,ay);
        float rim=max(facadeStrip(reveal,.068f,ax),facadeStrip(head,.067f,ay));
        bars=max(max(vertical,horizontal),rim)*detail;
        if(balcony){
            float projection=facadeStrip(x,w+.39f,ax);
            wall*=1.f-detail*.46f*projection*facadeStrip(y+low+.35f,.235f,ay);
            float pickets=facadeStrip((fract(x*5.f+.5f)-.5f)*.2f,.017f,ax);
            float handrail=max(facadeStrip(y+low-.89f,.041f,ay),facadeStrip(y+low-.13f,.027f,ay));
            rail=detail*projection*max(handrail,pickets*facadeStrip(y+low-.45f,.45f,ay));
        }
    }

    // A short second parallax step separates blinds and the deeper back wall.
    float2 fabric=inside+slope*.115f;
    float blind=street?0.f:saturate((fabric.y-h*(1.36f-1.83f*shade))/ay+.5f);
    float side=abs(fabric.x+w*.21f*(shade-.5f));
    float curtain=modern||street||school?0.f:
        saturate((side-w*(1.15f-.74f*furnishing+.08f*fabric.y))/ax+.5f);
    float pleat=.86f+.14f*fine*cos(fabric.x*25.f+shade*4.f);
    float fabricMask=max(curtain*.75f,blind*.87f);
    float3 cloth=mix(float3(.147,.127,.096),float3(.41,.375,.314),shade);
    // Broad, subdued reflections shared by adjacent panes. The street and
    // the sky separate at a broken roofline, with a little tilt in old glass.
    float row=dot(d.xz,tangent);
    float skyline=noise2(float2(u*.087f+row*2.6f,seed));
    float sky=smoothstep(-.045f,.126f,d.y+.018f*height-.215f+.39f*(skyline-.5f)+.061f*(shade-.5f));
    float graze=1.f-incidence;
    float3 reflected=mix(float3(.012,.017,.021),float3(.047,.063,.071),sky);
    float3 glass=reflected*(.43f+.48f*room+.29f*graze*graze);
    // A room behind the sash. The return walls occlude the furnishings
    // increasingly as the sightline moves away from the facade normal.
    float2 roomPoint=inside+slope*(1.25f+furnishing);
    float sideWall=smoothstep(1.25f,1.40f,abs(roomPoint.x)/w);
    float ceiling=smoothstep(1.14f,1.25f,roomPoint.y/h);
    float shadeLines=1.f-.18f*blind*fine*(.5f+.5f*cos(fabric.y*63.f));
    float depthLight=(1.f-.54f*sideWall)*(1.f-.37f*ceiling);
    glass*=.61f+.39f*depthLight;
    glass+=cloth*pleat*shadeLines*fabricMask*(modern?.24f:.38f);
    if(!street&&fine>0.f){
        // The rebate darkens the edge of each pane, with a thin putty line.
        float rimDistance=min(reveal,head);
        glass*=.62f+.38f*smoothstep(.052f,.145f,rimDistance);
        bars=max(bars,fine*.64f*facadeStrip(rimDistance-.096f,.015f,max(ax,ay)));
    }
    float3 joinery=modern?float3(.043,.054,.053):
        mix(float3(.082,.046,.025),float3(.472,.427,.35),smoothstep(.22f,.71f,style));
    float blocked=0.f;
    if(street){
        if(shop){
            // Display plinth and shelf, with the pilasters between businesses.
            joinery=mix(float3(.024,.048,.045),float3(.128,.064,.031),style);
            blocked=saturate((-.99f-inside.y)/ay+.5f);
            bars=max(bars,detail*facadeStrip(inside.y+.55f,.042f,ay));
            glass=mix(glass,joinery*.69f,blocked);
        }else if(entrance && !modern){
            float wood=saturate((.66f-inside.y)/ay+.5f);
            float inset=facadeStrip(abs(inside.x)-w*.5f,w*.335f,ax)*
                        max(facadeStrip(inside.y+.05f,.44f,ay),facadeStrip(inside.y+1.24f,.47f,ay));
            joinery=float3(.116,.057,.029);
            glass=mix(glass,joinery*(1.f-.55f*inset),wood);
            blocked=wood;
        }
    }
    float recess=.45f+.55f*smoothstep(0.f,.24f,min(reveal,head));
    glass=mix(glass,joinery,bars)*recess;
    float3 jamb=stucco*(.14f+.22f*saturate((top-y)*1.6f)+.22f*saturate(1.f-(low+y)*4.f));
    glass=mix(jamb,glass,visible);
    base=mix(average,mix(mix(wall,glass,pane),float3(.027,.026,.024),rail),resolve);
    glazing=pane*resolve*visible*(1.f-bars)*(1.f-rail)*(1.f-blocked);
    gloss+=.009f*glazing;
    if(lamps<=0.f)return;

    // Several windows can belong to one apartment. The lamp itself stays
    // behind the frame and the cooler unlit jambs remain visible.
    float suite=hash2(float2(floor(id.x*.5f),id.y)+seed+18.2f);
    float occ=shop?.56f:(school?.89f:(office?.82f:.67f));
    float light=smoothstep(occ-.047f,occ+.045f,.77f*room+.23f*suite);
    float2 back=inside+.66f*slope;
    float2 source=back-float2((shade-.5f)*1.46f*w,(.06f+.54f*furnishing)*h);
    float spread=1.f/(1.f+dot(source,source)*1.85f);
    float shadeWidth=.23f+.17f*furnishing;
    float lampShade=facadeStrip(source.x,shadeWidth,ax)*facadeStrip(source.y,.13f,ay);
    float behind=(.24f+.87f*spread+.66f*lampShade*fine)*depthLight*pleat*(1.f-.54f*fabricMask);
    float variation=.24f+.57f*furnishing;
    float3 tint=mix(float3(1,.425,.154),float3(1,.83,.59),shade);
    if(office||school)tint=mix(tint,float3(.7,.89,1),.62f);
    float falloff=saturate(.8f+.34f*inside.y-.17f*abs(inside.x));
    float3 lit=tint*light*variation*behind*falloff*visible*recess;
    lit*=pane*(1.f-.96f*bars)*(1.f-rail)*(1.f-blocked);
    if(street)lit+=wall*float3(.043,.024,.012)*saturate(1.f-height*.18f)*(1.f-pane);
    illumination=mix(glow,lit*lamps,resolve);
}

// Named palette entries used by the modeled panes. Restrict by both paint and
// glow family so that a dark jacket or a slate roof never turns into a mirror.
inline float windowMaterial(uint rgb,float y,float g){
    if(g<0.f || g>.51f)return 0.f;
    if(y<6.f){
        switch(rgb){
            case 0x284e55:case 0x1f323c:case 0x425861:case 0x8296a0:
            case 0x8f8776:case 0x657d87:case 0x354851:return 3.f;
        }
    }
    if(g>.10f&&g<.21f){
        switch(rgb){
            case 0x465153:case 0x71838c:case 0x61747d:case 0x39484e:
            case 0x798b92:case 0x414f50:case 0x74817e:case 0x65787d:
            case 0x798886:case 0x475256:return 2.f;
        }
    }
    if(y>9.f&&g<.04f){
        switch(rgb){
            case 0x1c2835:case 0x293944:case 0x354856:case 0x485c6d:
            case 0x718699:case 0x9dabb7:case 0xb4c0c8:
            case 0x2d3c49:case 0x42505b:case 0x243341:case 0x2f3d47:
            case 0x5e6872:case 0x19222c:case 0x26282f:case 0x131a22:
            case 0x2b282a:return 1.f;
        }
    }
    return 0.f;
}

// A finite-distance street reflection. Project the reflected ray into the
// opposite street wall, or a distant treeline for panes facing the water.
inline float3 windowView(float3 p,float3 n,float3 d,float material,float dist,
                         constant Frame& f,texture2d_array<half> env){
    float3 r=reflect(d,n);
    float2 axis=normalize(n.xz),across=float2(-axis.y,axis.x);
    float incidence=max(.115f,-dot(n,d));
    float river=material==3.f?1.f:smoothstep(.45f,.92f,-sign(p.x)*axis.x)*(1.f-smoothstep(240.f,470.f,abs(p.x)));
    float run=mix(material==2.f?16.f:29.f,188.f,river);
    float2 ray=float2(dot(r.xz,across),r.y);
    float2 hit=float2(dot(p.xz,across),p.y)+ray*(run/incidence);
    float variation=noise2(float2(hit.x*.034f,2.1f));
    float roof=mix(23.f+11.f*variation,19.f+54.f*variation,river);
    roof+=4.f*noise2(float2(hit.x*.17f,2.f));
    float edge=hit.y-roof;
    float blur=1.2f+run*.023f+.014f*dist;
    float open=smoothstep(-blur,blur,edge);
    float3 sky=min(dome(r,f,env,3.15f+smoothstep(35.f,290.f,dist)),float3(1.51f));
    float3 tint=mix(float3(.21,.159,.123),float3(.092,.145,.136),river);
    float3 opposite=tint*(.48f+.84f*variation);
    if(dist<165.f && open<.98f && river<.8f){
        float2 grid=abs(fract(hit/float2(3.62f,3.91f))-.5f);
        float window=(1.f-smoothstep(.13f,.29f,grid.x))*(1.f-smoothstep(.21f,.41f,grid.y));
        opposite*=1.f-window*.58f*(1.f-smoothstep(55.f,165.f,dist));
    }
    opposite=mix(float3(.064,.094,.116),opposite,smoothstep(3.f,10.f,hit.y));
    opposite*=.044f+.91f*f.world.z;
    float graze=1.f-incidence;
    float fresnel=.054f+.38f*graze*graze*graze;
    return mix(opposite,sky,open)*fresnel;
}
