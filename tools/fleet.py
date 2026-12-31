"""Original low-poly bodywork, in metres. +Z is forward.
Stations define the longitudinal roof line and width of each greenhouse.
Generate full and traffic meshes offline to keep geometry work off the SH-4.
"""
from math import sin,cos,pi,sqrt
from pathlib import Path
import sys
# half length, width, rear/front axle, waist, roof, paint, roof stations (z, height, half width)
spec=[
(2.00,.815,-1.23,1.13,.88,1.36,0xf33724,[(-1.91,.92,.74),(-1.18,1.335,.62),(-.92,1.36,.63),(.25,1.34,.63),(.96,.88,.74)]),
(2.02,.805,-1.19,1.21,.91,1.51,0x267da3,[(-1.53,.93,.56),(-1.27,1.15,.55),(-.94,1.38,.53),(-.68,1.46,.54),(-.28,1.51,.55),(.18,1.50,.55),(.48,1.45,.54),(.61,1.4,.55),(.85,.96,.61)]),
(1.865,.81,-1.16,1.20,.94,1.445,0xffbc22,[(-1.79,.96,.73),(-1.48,1.37,.61),(-1.31,1.42,.61),(-.46,1.445,.63),(.18,1.40,.62),(.94,.90,.74)]),
(1.775,.805,-1.165,1.275,.96,1.425,0xa4bbc9,[(-1.66,1,.705),(-1.26,1.35,.60),(-1.03,1.41,.61),(-.42,1.425,.62),(-.04,1.38,.60),(.89,.90,.72)]),
(1.865,.805,-1.19,1.25,.90,1.42,0xe8e5da,[(-1.77,.925,.70),(-1.51,1.29,.59),(-1.31,1.37,.60),(-.92,1.41,.61),(-.44,1.42,.62),(-.06,1.38,.60),(.94,.88,.71)]),
# Fiesta 1.3, Spanish Mk3 facelift, four side doors.
(1.855,.803,-1.18,1.266,.868,1.37,0x9ca3a7,[(-1.795,.889,.739),(-1.345,1.319,.618),(-1.205,1.358,.62),(-.42,1.37,.638),(.155,1.342,.63),(.905,.835,.725)])]
ink=0x17202c
chrome=0xcad6da
red=0xd21526
white=0xfff6d6
def tint(c,s):
    return sum(min(255,int(((c>>n)&255)*s))<<n for n in (0,8,16))
def quad(c,a,b,d,e=None):
    faces.append((c,(a,b,d,e or d)))
def mix(a,b,t):return tuple(x+(y-x)*t for x,y in zip(a,b))
def span(a,b,c,d,l,r,v,w,col):
    def point(u,t):return mix(mix(a,b,u),mix(c,d,u),t)
    quad(col,point(l,v),point(r,v),point(l,w),point(r,w))
def plate(x,y,z,w,h,col):
    quad(col,(x-w,y-h,z),(x+w,y-h,z),(x-w,y+h,z),(x+w,y+h,z))
def oval(x,y,z,w,h,col,N=10):
    def pt(i):return x+w*cos(2*pi*i/N),y+h*sin(2*pi*i/N),z
    for i in range(N):quad(col,(x,y,z),pt(i),pt(i+1))
def make(m,low):
    L,W,R,F,B,H,C,roof=spec[m]
    bug=m==1
    def waist(z):
        if bug:return min(.955,.955-.42*max(0,abs(z)-1.05)**2)
        return B-.06*max(0,z+.1)-.18*max(0,z-.91)**1.5-.14*max(0,-z-L+.32)
    def width(z):
        return W-(.166 if bug else 0)-(.13 if not bug else .27)*max(0,(abs(z)-L+.46)/.46)**1.65
    # Lens stations: across the car, lower and upper edges, setback.
    lamps=[
        [(.34,.48,.658,0),(.63,.482,.652,0),(.73,.49,.65,.05),(.775,.51,.63,.16)],
        [],
        [(.375,.547,.58,0),(.475,.506,.647,0),(.683,.51,.694,.038),(.775,.54,.696,.18)],
        [(.297,.503,.565,0),(.45,.493,.652,0),(.667,.529,.705,.032),(.785,.57,.726,.198)],
        [(.32,.468,.539,0),(.405,.46,.609,0),(.56,.466,.664,0),(.683,.484,.64,.022),(.77,.511,.583,.177)],
        [(.367,.48,.605,0),(.635,.482,.632,0),(.722,.485,.627,.034),(.759,.512,.609,.115)]
    ][m]
    # Wheel opening follows the tyre. Chamfer both shoulder and sill.
    zs=[-L,-L+.08,-L+.22,0,L-.25,L-.07,L]
    for axle in [R,F]:
        zs.extend(axle+.355*cos(i*pi/(4 if low else 8)) for i in range((4 if low else 8)+1))
    zs=sorted(set(round(z,4) for z in zs))
    for s in (-1,1):
        def section(z):
            w=width(z);y=waist(z)
            dist=min(abs(z-R),abs(z-F))
            base=.225 if dist>.355 else .31+sqrt(max(0,.355**2-dist**2))
            return [(s*(w-.037),base,z),(s*w,max(base+.008,y-.136),z),(s*(w-.026),y-.038,z),(s*(w-.072),y,z),(0,y+.021,z)]
        for z,t in zip(zs,zs[1:]):
            a,b=section(z),section(t)
            for i,v in enumerate([.76,.94,1.21,1.04]):
                if i==3 and z>=roof[0][0] and t<=roof[-1][0]:continue
                quad(tint(C,v*(.90 if s<0 else 1)),a[i],b[i],a[i+1],b[i+1])
        if not low:
            for axle in [R,F]:
                for j in range(10):
                    def arch(i,r):
                        a=i*pi/10
                        return s*(W+.005),.302+r*sin(a),axle+r*cos(a)
                    quad(ink,arch(j,.333),arch(j+1,.333),arch(j,.36),arch(j+1,.36))
            for y,h,c in [(.25,.065,ink),(.53,.038,chrome if bug else ink),(.538,.009,0xff5532 if not m else 0x879098)]:
                x=s*(W+(.01 if not bug else -.14))
                quad(c,(x,y-h,R+.36),(x,y-h,F-.36),(x,y+h,R+.36),(x,y+h,F-.36))
        # Rounded roof crown, body-coloured pillars, glass and reflected sky.
        def cabin(p):
            z,y,w=p
            return [(s*(width(z)-.047),waist(z)-.016,z),(s*w,y-.052,z),(s*w*.84,y-.008,z),(0,y+.018,z)]
        for i,(p,q) in enumerate(zip(roof,roof[1:])):
            a,b=cabin(p),cabin(q)
            back=i<(2 if bug else 1)
            front=i==len(roof)-2
            for j in (1,2):
                col=tint(C,1.19 if j==1 else 1.08)
                if j==2 and (front or (back and (not bug or i==1))):
                    span(a[j],a[j+1],b[j],b[j+1],0,1,0,.10,ink)
                    span(a[j],a[j+1],b[j],b[j+1],0,1,.10,.93,0x274158)
                    span(a[j],a[j+1],b[j],b[j+1],0,1,.93,1,ink)
                    if not low:
                        def gl(u,v):
                            x,y,z=mix(mix(a[j],a[j+1],u),mix(b[j],b[j+1],u),v)
                            return x,y+.006,z+(.006 if front else -.006)
                        quad(0x567d98,gl(0,.72),gl(1,.68),gl(0,.92),gl(1,.92))
                        if back:
                            quad(ink,gl(.86,.15),gl(1,.15),gl(.86,.18),gl(1,.18))
                else:quad(col,a[j],a[j+1],b[j],b[j+1])
            if back:
                quad(tint(C,.89),a[0],b[0],a[1],b[1])
                continue
            # Pillars are cut into the window polygons, no transparent geometry.
            z0,z1=p[0],q[0]
            cuts=[(-.39,-.30)] if m!=5 else [(-.357,-.274),(-1.07,-1.034)]
            if i==(2 if bug else 1):cuts.append((z0,z0+min(.105,(z1-z0)*.42)))
            if front:cuts.append((z0 if bug else z1-.112,z1))
            stops=sorted(set([z0,z1]+[v for pair in cuts for v in pair if z0<v<z1]))
            for l,r in zip(stops,stops[1:]):
                u,v=(l-z0)/(z1-z0),(r-z0)/(z1-z0)
                pillar=any(e<=(l+r)/2<=f for e,f in cuts)
                if pillar:quad(tint(C,.85),mix(a[0],b[0],u),mix(a[0],b[0],v),mix(a[1],b[1],u),mix(a[1],b[1],v))
                else:
                    for lo,hi,col in [(0,.075,ink),(.075,.76,0x203b52),(.76,.91,0x52748b),(.91,1,ink if not front else C)]:
                        span(a[0],b[0],a[1],b[1],u,v,lo,hi,col)
        if not low:
            # Gutter along the roof, two wipers and curved hood pressing.
            for j in range(2 if bug else 1,len(roof)-2):
                a,b=cabin(roof[j]),cabin(roof[j+1])
                def trim(r,u):
                    x,y,z=mix(r[2],r[3],u)
                    return x,y+.006,z
                quad(tint(C,.62),trim(a,.02),trim(b,.02),trim(a,.051),trim(b,.051))
            a,b=cabin(roof[-2]),cabin(roof[-1])
            def wiping(u,t):
                x,y,z=mix(mix(a[2],a[3],u),mix(b[2],b[3],u),t)
                return x,y+.012,z+.016
            quad(ink,wiping(.06,.78),wiping(.89,.855),wiping(.06,.807),wiping(.89,.882))
            for j in range(5):
                def hood(i,k):
                    t=i/5
                    z=roof[-1][0]+.035+(L-roof[-1][0]-.078)*t
                    x=(.32-.21*t if bug else .515-.089*t)
                    return s*(x+k),waist(z)+.024,z
                quad(tint(C,.67),hood(j,0),hood(j+1,0),hood(j,.011),hood(j+1,.011))
                quad(tint(C,1.24),hood(j,.011),hood(j+1,.011),hood(j,.024),hood(j+1,.024))
            x=s*(width(0)+.003)
            for edge in ([-.34,.71] if m!=5 else [.71]):
                quad(tint(C,.48),(x,.263,edge),(x,.263,edge+.012),(x,B-.115,edge),(x,B-.115,edge+.012))
            if not bug:
                quad(0xffa630,(x,.636,.815),(x,.636,.892),(x,.682,.815),(x,.682,.892))
            for z in ([-1.021,-.205] if m==5 else [-.22]):
                quad(ink,(x,B-.16,z),(x,B-.16,z+.145),(x,B-.12,z),(x,B-.12,z+.145))
            if m==5:
                # Door shut line, black rub strip and black recessed handles.
                x=s*(W+.006)
                quad(ink,(x,.244,-.32),(x,.244,-.308),(x,.75,-.32),(x,.75,-.308))
                quad(ink,(x,.457,R+.345),(x,.457,F-.355),(x,.50,R+.345),(x,.50,F-.355))
            # Mirror housing with a silver insert and a separate mount.
            x=s*(width(.6)-.057)
            y=B+.045
            def mirror(u,v,t):
                return x+s*u,y+v,.53+t
            quad(ink,mirror(0,-.05,0),mirror(.12,-.05,0),mirror(0,.018,0),mirror(.12,.018,0))
            for z in (0,.08):
                quad(ink,mirror(.067,-.034,z),mirror(.227,-.03,z),mirror(.068,.065,z),mirror(.21,.071,z))
            quad(0x92adbd,mirror(.08,-.023,-.003),mirror(.211,-.019,-.003),mirror(.08,.052,-.003),mirror(.20,.056,-.003))
            quad(0x33455a,mirror(.068,.065,0),mirror(.21,.071,0),mirror(.068,.065,.08),mirror(.21,.071,.08))
            quad(ink,mirror(.227,-.03,0),mirror(.21,.071,0),mirror(.227,-.03,.08),mirror(.21,.071,.08))
        if bug:
            for axle in [R,F]:
                def wing(j,r,x):
                    a=j*pi/12
                    return s*x,.26+r*sin(a),axle+r*cos(a)
                for j in range(0,12,2 if low else 1):
                    for r,t,x,u,f in [(.354,.475,.812,.84,.81),(.475,.551,.84,.783,1.14),(.551,.565,.783,.59,.99)]:
                        quad(tint(C,f),wing(j,r,x),wing(j+(2 if low else 1),r,x),wing(j,t,u),wing(j+(2 if low else 1),t,u))
    # Nose, hatch and bumpers
    for side in (-1,1):
        z=side*L;w=width(z)
        plate(0,(waist(z)+.23)/2,z,w,(waist(z)-.23)/2,tint(C,.77))
        for s in (-1,1):
            x=s*(W-.013)
            quad(chrome if bug else ink,(0,.29,z+side*.088),(x,.31,z+side*.036),(0,.435,z+side*.088),(x,.445,z+side*.036))
            quad(chrome if bug else ink,(x,.31,z+side*.036),(s*W,.30,z-side*.32),(x,.445,z+side*.036),(s*W,.46,z-side*.32))
            quad(chrome if bug else 0x444857,(0,.435,z+side*.088),(x,.445,z+side*.036),(0,.45,z-side*.064),(x,.46,z-side*.14))
            if bug:
                # Conical headlight buckets and raised tail lamp pods on the wings.
                for j in range(10):
                    def bucket(k,t):
                        a=k*pi/5
                        return (s*(.675-.039*t)+(.133+.083*t)*cos(a),.632+(.135+.087*t)*sin(a),side*(L-.3-.27*t))
                    quad(tint(C,.85+.23*sin(j*pi/5)),bucket(j,0),bucket(j+1,0),bucket(j,1),bucket(j+1,1))
            if side==1:
                if bug:
                    oval(s*.675,.638,z-.29,.137,.137,chrome,12)
                    oval(s*.675,.638,z-.283,.111,.111,white,12)
                    oval(s*.675,.616,z-.279,.081,.055,0xb4c6d1,8)
                    oval(s*.704,.814,z-.674,.056,.04,0xff9a21,8)
                else:
                    for j,(a,b) in enumerate(zip(lamps,lamps[1:])):
                        def lens(p,t):
                            x,l,h,d=p
                            return s*x,l+t*(h-l),L+.026-d
                        bands=[(0,.16,ink),(.16,.49,chrome),(.49,.91,white),(.91,1,ink)]
                        if j==len(lamps)-2 or (m in (0,5) and j==1):
                            bands=[(0,.09,ink),(.09,.94,0xffac36),(.94,1,ink)]
                        for l,h,c in bands:
                            quad(c,lens(a,l),lens(b,l),lens(a,h),lens(b,h))
                    if m==0:
                        oval(s*.284,.561,L+.066,.096,.098,ink)
                        oval(s*.284,.561,L+.07,.078,.079,white)
                        plate(s*.61,.259,L+.068,.092,.043,white)
        if side==1 and not bug:
            gw=[.34,0,.374,.321,.304,.354][m]
            y=[.565,0,.551,.543,.515,.516][m]
            h=[.091,0,.046,.066,.048,.048][m]
            quad(ink,(-gw*.78,y-h,L+.027),(gw*.78,y-h,L+.027),(-gw,y+h,L+.027),(gw,y+h,L+.027))
            for k in (-1,0,1):
                plate(0,y+k*h*.57,L+.03,gw*.87,.006,0x576270 if m!=3 else chrome)
            if m==2:plate(0,y+.036,L+.035,.068,.026,0x224494)
            elif m in (3,4):
                oval(0,y,L+.038,.06,.059,chrome)
                oval(0,y,L+.04,.044,.041,ink)
                plate(0,y,L+.042,.054,.011,0xf9be37)
            else:
                oval(0,y,L+.034,.061,.034 if m==5 else .061,chrome)
                oval(0,y,L+.038,.048,.024 if m==5 else .047,0x154276)
        if side==1 and not low:
            plate(0,.355,L+.098,.212,.062,white)
            for i in range(-3,4):plate(i*.044,.355,L+.101,.012,.027,ink)
            if not bug:
                plate(0,.267,L+.038,.418,.028,ink)
                for t in [-1,1]:plate(t*.422,.408,L+.089,.322,.009,0xe13433 if m==0 else 0x707784)
    # Bridge hatch sill to rear panel
    z,y,w=roof[0]
    quad(C,(-width(-L),waist(-L),-L),(width(-L),waist(-L),-L),(-w,y,z),(w,y,z))
    if bug:
        for i in range(7):
            t=i/7; zz=-1.99+.46*t;yy=waist(zz)+.035
            quad(ink,(-.32,yy,zz),(.32,yy,zz),(-.32,yy+.012,zz+.012),(.32,yy+.012,zz+.012))
        plate(0,.59,-L-.018,.263,.144,tint(C,.72))
    if m==0:
        plate(0,.642,-L-.014,.736,.116,ink)
        plate(0,.398,-L-.092,.694,.012,0xeb3426)
        plate(0,.94,-1.95,.765,.031,ink)
        quad(ink,(-.76,.965,-1.95),(.76,.965,-1.95),(-.74,.965,-1.79),(.74,.965,-1.79))
    for s in (-1,1):
        if bug or m==4:
            x=s*(.675 if bug else .63)
            dz=.316 if bug else 0
            oval(x,.616,-L-.026+dz,.123,.137 if bug else .158,ink)
            oval(x,.62,-L-.029+dz,.108,.122 if bug else .143,red)
            plate(x,.648,-L-.033+dz,.091,.019,0xffac45 if bug else chrome)
        elif m==5:
            # Low wraparound lamps below the glass, amber centre and reverse lens.
            def lens(u,t,wrap=False):
                x=.443+.242*u+.032*t
                return (s*(.795 if wrap else x),.469+.34*t,-L+(.192+.078*t if wrap else -.023))
            for a,b,col in [(0,.06,ink),(.06,.33,red),(.33,.51,0xff9120),(.51,.94,red),(.94,1,ink)]:
                quad(col,lens(0,a),lens(1,a),lens(0,b),lens(1,b))
                quad(tint(col,.84),lens(1,a),lens(1,a,True),lens(1,b),lens(1,b,True))
            plate(.514*s,.532,-L-.026,.052,.026,white)

        else:
            # Distinct lamp clusters.
            x0,x1,y0,y1=[(.31,.72,.554,.725),(0,0,0,0),(.50,.745,.642,.928),(.574,.74,.595,.957),(0,0,0,0)][m]
            for l,r,col in [(0,.32,red),(.32,.50,0xff9833 if m in (0,2) else chrome),(.50,1,red)]:
                def pt(x,t):
                    h=y0+(y1-y0)*t
                    return s*x,h,-L-.028
                quad(col,pt(x0,l),pt(x1,l),pt(x0,r),pt(x1,r))
                quad(tint(col,.78),pt(x1,l),(s*(W-.005),pt(x1,l)[1],pt(x1,l)[2]+.24),pt(x1,r),(s*(W-.005-.06*r),pt(x1,r)[1],pt(x1,r)[2]+.24))
    py=[.63,.572,.397,.703,.607,.592][m]
    plate(0,py,-L-.096,.218,.073,ink)
    plate(0,py,-L-.099,.199,.056,white)
    if not low:
        for tail in ([-.27,.27] if bug else [-.493]):
            oval(tail,.213,-L-.059,.061,.043,chrome,8)
            oval(tail,.213,-L-.062,.046,.034,ink,8)
        if m in (0,2,3,4):
            # Shallow embossing, hatch lock and lower window seal.
            yy=[.804,0,.771,.815,.786][m]
            plate(-.32,yy,-L-.043,.077,.014,chrome)
            plate(.329,yy,-L-.043,.057,.012,chrome)
            plate(0,yy-.01,-L-.048,.061,.016,ink)
            plate(0,waist(-L)-.014,-L-.021,.43,.01,tint(C,.54))
            if m==4:plate(0,.609,-L-.038,.481,.142,0x293440)
            if m==2:plate(0,.483,-L-.026,.485,.009,tint(C,.48))
        if bug:
            plate(0,.724,-L-.031,.054,.018,chrome)
        if m!=1:
            # Rear wiper on the slanted glass
            z0,h0,_=roof[0];z1,h1,_=roof[1]
            def blade(x,t):return x,h0+(h1-h0)*t+.034,z0+(z1-z0)*t-.02
            quad(ink,blade(-.42,.15),blade(.05,.105),blade(-.42,.19),blade(.05,.145))
        for k in range(7):plate((k-3)*.044,py,-L-.102,.012,.029,ink)
        if m==5:
            oval(0,.773,-L-.032,.070,.032,chrome,12)
            oval(0,.773,-L-.035,.061,.025,0x123c80,12)
            plate(-.322,.631,-L-.032,.073,.014,chrome)
            plate(0,.407,-L-.095,.599,.009,0x536076)
        else:oval(0,py+.124,-L-.032,.038,.035,chrome,8)
out=['/* Generated by tools/fleet.py */','static const BodyFace panels[]={']
offset=[0]
for low in (False,True):
    for m in range(6):
        faces=[]
        make(m,low)
        for col,ps in faces:
            out.append('{0xff%06xu,{'%col+','.join('{%d,%d,%d}'%tuple(round(1000*x) for x in p) for p in ps)+'}},')
        offset.append(offset[-1]+len(faces))
out+=['};','static const int ranges[]={'+','.join(map(str,offset))+'};','static const float wheels[][3]={']
for L,W,R,F,*_ in spec:out.append('{%.3ff,%.3ff,%.3ff},'%(W-.085,R,F))
out.append('};')
Path(sys.argv[1]).write_text('\n'.join(out)+'\n')
