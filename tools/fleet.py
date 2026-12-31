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
(1.86,.81,-1.175,1.19,.90,1.44,0xffba18,[(-1.791,.986,.731),(-1.438,1.351,.634),(-1.252,1.406,.63),(-.58,1.438,.648),(-.04,1.424,.64),(.208,1.347,.638),(.927,.855,.731)]),
(1.775,.805,-1.215,1.225,.936,1.425,0xa4bbc9,[(-1.695,.991,.706),(-1.241,1.375,.622),(-1.028,1.396,.613),(-.58,1.424,.627),(-.192,1.402,.636),(.018,1.334,.64),(.89,.87,.72)]),
(1.849,.805,-1.23,1.213,.86,1.42,0xe8e5da,[(-1.797,.842,.708),(-1.445,1.342,.61),(-1.248,1.368,.60),(-.835,1.415,.627),(-.42,1.42,.638),(-.135,1.377,.643),(.074,1.31,.651),(.984,.806,.73)]),
(1.855,.803,-1.18,1.266,.827,1.37,0x9ca3a7,[(-1.781,.91,.733),(-1.30,1.327,.633),(-1.20,1.356,.64),(-.33,1.366,.648),(.162,1.342,.641),(.887,.815,.725)])]
# Side glazing measured along the car. Each pair of heights traces the lower
# and upper glass boundaries. Separate polygons leave painted door pillars.
windows={
2:[[(-1.475,1.106,1.119),(-1.424,1.046,1.18),(-1.209,.997,1.323),(-1.08,.982,1.339),(-.55,.929,1.36)],
   [(-.443,.918,1.36),(-.082,.899,1.338),(.127,.888,1.281),(.696,.858,.924),(.785,.852,.863)]],
3:[[(-1.337,1.094,1.112),(-1.27,1.037,1.186),(-1.036,1.006,1.29),(-.831,.991,1.329),(-.484,.963,1.334)],
   [(-.407,.957,1.337),(-.218,.94,1.315),(-.014,.927,1.246),(.495,.898,.989),(.701,.886,.895)]],
4:[[(-1.491,1.039,1.077),(-1.404,.986,1.18),(-1.208,.952,1.274),(-.943,.92,1.322),(-.532,.889,1.332)],
   [(-.427,.881,1.33),(-.195,.869,1.302),(.042,.853,1.228),(.658,.824,.932),(.827,.806,.821)]],
5:[[(-1.429,.927,.951),(-1.334,.875,1.063),(-1.113,.863,1.271),(-1.042,.862,1.28)],
   [(-1.013,.859,1.285),(-.374,.832,1.292)],
   [(-.287,.828,1.292),(.101,.819,1.27),(.69,.791,.873),(.755,.784,.802)]]}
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
        if m>=2:
            # Individual belt line and bonnet drop.
            return B+(.058,.07,.042,.026)[m-2]*max(0,-z)-(.052,.058,.050,.041)[m-2]*max(0,z)-(.177,.189,.127,.135)[m-2]*max(0,z-.94)**1.4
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
        [(.357,.478,.537,0),(.399,.464,.63,0),(.477,.455,.674,0),(.565,.46,.684,0),(.642,.475,.656,.013),(.698,.50,.595,.048),(.756,.524,.579,.167)],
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
            for y,h,c in [(.25,.065,ink),(.49 if m>=2 else .53,.021 if m in (2,3) else .038,chrome if bug else ink),(.497 if m>=2 else .538,.009,0xff5532 if not m else 0x879098)]:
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
                if m>=2 and back:
                    # Painted shoulders taper inwards to the rear glass.
                    def hatch(t,u):
                        return mix(mix(a[1],a[3],u),mix(b[1],b[3],u),t)
                    if j==1:
                        for l,r,w0,w1 in [(0,.07,.21,.141),(.07,.78,.141,.072),(.78,.93,.072,.123),(.93,1,.123,.176)]:
                            def ht(t,u):
                                x,y,z=hatch(t,u)
                                return x,y+.023,z-.035
                            quad(ink,ht(l,w0-.044),ht(l,1),ht(r,w1-.044),ht(r,1))
                            if l>0 and r<1:
                                def pane(t,u):
                                    x,y,z=ht(t,u)
                                    return x,y+.008,z-.009
                                quad(0x263e54 if l<.78 else 0x506c85,pane(l,w0),pane(l,1),pane(r,w1),pane(r,1))
                    quad(tint(C,1.04),a[j],a[j+1],b[j],b[j+1])
                elif j==2 and (front or (back and (not bug or i==1))):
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
            if m>=2:
                # Painted skin beneath the glazing.
                quad(tint(C,.89),a[0],b[0],a[1],b[1])
                continue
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
        if m>=2:
            for pane in windows[m]:
                def glasspoint(p,t):
                    z,l,h=p
                    y=l+(h-l)*t
                    for j,k in zip(roof,roof[1:]):
                        if j[0]<=z<=k[0]:
                            base=mix(cabin(j)[0],cabin(k)[0],(z-j[0])/(k[0]-j[0]))
                            top=mix(cabin(j)[1],cabin(k)[1],(z-j[0])/(k[0]-j[0]))
                            x=mix(base,top, min(1,max(0,(y-base[1])/max(.001,top[1]-base[1]))))[0]
                            return x+s*.023,y,z
                # Seal, reflected sky and shadow at the roof edge.
                for l,r in zip(pane,pane[1:]):
                    borders=[(0,.055,ink),(.055,.7,0x192f42),(.7,.94,0x335970),(.94,1,ink)]
                    if low:borders=[(0,1,0x213a4e)]
                    for bot,top,c in borders:
                        quad(c,glasspoint(l,bot),glasspoint(r,bot),glasspoint(l,top),glasspoint(r,top))
            if not low:
                if s==1:
                    # Fuel filler flap
                    for i in range(10):
                        def flap(j,r):
                            return W+.005,.789+r*sin(j*pi/5),R-.094+r*cos(j*pi/5)
                        quad(tint(C,.58),flap(i,.077),flap(i+1,.077),flap(i,.086),flap(i+1,.086))
                for axle in (R,F):
                    def lip(i,r):
                        a=i*pi/10
                        return s*(W+.013),.301+r*sin(a),axle+r*cos(a)
                    size=(.38,.406,.419,.374)[m-2]
                    for j in range(10):
                        col=0x323542 if m==4 else tint(C,.81+.33*sin(pi*j/10))
                        quad(col,lip(j,.354),lip(j+1,.354),lip(j,size),lip(j+1,size))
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
            for edge in ([[-.34,.71],[-.34,.71],[-.499,.752],[-.446,.731],[-.48,.798],[.71]][m]):
                quad(tint(C,.48),(x,.263,edge),(x,.263,edge+.012),(x,B-.115,edge),(x,B-.115,edge+.012))
            if not bug:
                quad(0xffa630,(x,.636,.815),(x,.636,.892),(x,.682,.815),(x,.682,.892))
            for z in ([-1.021,-.205] if m==5 else [[-.22],[-.22],[-.435],[-.391],[-.421]][m]):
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
            if m>=2:
                # Radiused bumper corners, with a separate upper moulding.
                high=(.545,.535,.492,.444)[m-2] if side<0 else .443
                trim=0x262b38 if m!=5 else 0x363840
                contours=[(0,.096),(.49,.082),(.67,.049),(.754,-.01),(.798,-.136),(W+.003,-.297)]
                for (x0,z0),(x1,z1) in zip(contours,contours[1:]):
                    def bumper(x,t,h,d):
                        return s*(x+d*x),h,z+side*(t+d*.5)
                    for h,k,d,e,c in [(.199,.276,-.045,0,0x171c26),(.276,high-.052,0,.005,trim),(high-.052,high-.028,.005,.002,0x505563),(high-.028,high,.002,-.038,trim)]:
                        quad(c,bumper(x0,z0,h,d),bumper(x1,z1,h,d),bumper(x0,z0,k,e),bumper(x1,z1,k,e))
            else:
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
            gw=[.34,0,.374,.321,.259,.354][m]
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
        if m>=2:
            # Cross sections of each lamp: height, inside, outside, side return.
            lamps={
              2:[(.565,.536,.69,.094),(.61,.503,.731,.169),(.748,.489,.759,.207),(.841,.474,.755,.221),(.911,.459,.737,.216),(.97,.506,.694,.19)],
              3:[(.54,.606,.709,.076),(.617,.55,.754,.171),(.756,.535,.761,.184),(.811,.532,.754,.192),(.91,.525,.683,.162),(.984,.503,.593,.097)],
              4:[(.48,.515,.706,.097),(.521,.472,.746,.149),(.629,.456,.768,.181),(.694,.461,.761,.155),(.805,.502,.716,.094),(.856,.56,.646,.05)],
              5:[(.458,.438,.685,.156),(.50,.446,.719,.188),(.592,.46,.734,.218),(.657,.478,.75,.234),(.758,.49,.745,.219),(.802,.524,.709,.201)]}[m]
            for j,(a,b) in enumerate(zip(lamps,lamps[1:])):
                def point(row,k):
                    y,x,r,d=row
                    rim=min(.792,r+.041)
                    return (s*(x,r,rim)[k],y,-L+(-.043,-.017,d)[k])
                col=[0x861624,red,0xff9b32 if m in (2,5) else 0x7e1425,red,0xb8172c][j]
                quad(col,point(a,0),point(a,1),point(b,0),point(b,1))
                quad(tint(col,.75),point(a,1),point(a,2),point(b,1),point(b,2))
                if j==2:
                    plate(s*(a[1]+.06),(a[0]+b[0])/2,-L-.046,.042,.021,white)
            if m==4 and s==1:
                plate(0,.784,-L-.062,.022,.109,ink)
        elif bug:
            x=s*(.675 if bug else .63)
            dz=.316 if bug else 0
            oval(x,.616,-L-.026+dz,.123,.137 if bug else .158,ink)
            oval(x,.62,-L-.029+dz,.108,.122 if bug else .143,red)
            plate(x,.648,-L-.033+dz,.091,.019,0xffac45 if bug else chrome)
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
            if m==4:
                plate(0,.616,-L-.038,.455,.13,0x293440)
                plate(0,.736,-L-.045,.448,.013,0x474e54)
            if m==3:plate(0,.62,-L-.048,.235,.011,tint(C,.6))
            if m==2:plate(0,.483,-L-.026,.485,.009,tint(C,.48))
        if bug:
            plate(0,.724,-L-.031,.054,.018,chrome)
        if m!=1:
            # Rear wiper on the slanted glass
            z0,h0,_=roof[0];z1,h1,_=roof[1]
            def blade(x,t):return x,h0+(h1-h0)*t+.034,z0+(z1-z0)*t-(.088 if m>=2 else .02)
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
