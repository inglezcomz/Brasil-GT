"""Brasil GT / first series. Static opaque PowerVR strips, millimetres, nose at +Z.
Dimensions and photo studies: docs/garagem.md. Only original geometry ships.
Each car has independent section curves. Traffic skips the jewellery and seals.
"""
from math import pi, sin, cos, hypot, sqrt
from pathlib import Path
import sys

# Length, width, height, wheelbase, rear overhang, tyre radius, paint
DIMS = [
    (3846,1601,1375,2358,625,296,0xf23b32),  # Gol GTS
    (4070,1540,1500,2400,821,318,0x59adcb),  # Fusca 1200
    (3735,1614,1445,2361,574,281,0xffc72a),  # Palio ED
    (3748,1608,1429,2443,554,281,0xb7c8d2),  # Celta
    (3729,1608,1388,2443,525,281,0xf6f0e4),  # Corsa Wind
    (3744,1590,1376,2446,558,281,0x388884),  # Fiesta 1.3
]
# Waist through bonnet. The early Beetle has a narrower tub, wings fitted separately.
BELT = [
    [(-1810,932),(-1240,900),(50,854),(893,844),(1460,790),(1820,734)],
    [(-1810,440),(-1640,702),(-1390,843),(-1030,896),(0,908),(808,904),(1100,887),(1350,838),(1580,747),(1760,593),(1840,408)],
    [(-1770,992),(-1350,937),(-300,876),(860,850),(1240,800),(1510,746),(1770,646)],
    [(-1780,982),(-1400,955),(-570,919),(843,862),(1280,817),(1560,757),(1780,666)],
    [(-1760,902),(-1220,886),(-300,858),(730,835),(1190,805),(1530,759),(1760,679)],
    [(-1770,868),(-1030,849),(180,826),(885,812),(1500,747),(1770,667)]
]
# Rear glass starts at the first point, windshield ends at the last.
ROOFS = [
    [(-1750,932),(-1010,1342),(-846,1367),(-264,1375),(188,1350),(894,844)],
    [(-1625,731),(-1410,971),(-1030,1305),(-830,1410),(-559,1477),(-264,1500),(153,1494),(403,1463),(566,1400),(836,904)],
    [(-1726,984),(-1330,1372),(-1180,1420),(-800,1440),(-357,1445),(64,1431),(258,1393),(883,847)],
    [(-1720,975),(-1245,1361),(-1067,1399),(-792,1428),(-512,1429),(-179,1400),(35,1339),(876,858)],
    [(-1705,900),(-1400,1294),(-1280,1354),(-1050,1380),(-786,1388),(-445,1377),(-208,1348),(-38,1280),(738,834)],
    [(-1704,870),(-1176,1331),(-1040,1360),(-614,1376),(-42,1364),(181,1337),(832,814)]
]
# Side glass outlines (longitudinal station, bottom and top).
GLASS = [
    [[(-1510,962,977),(-1046,935,1252),(-942,933,1280),(-514,921,1289)],
     [(-419,915,1291),(113,897,1274),(648,880,926),(679,879,890)]],
    [[(-1200,996,1058),(-1148,962,1141),(-1027,956,1249),(-884,955,1322),(-678,954,1376),(-426,954,1395),(-350,961,1380)],
     [(-285,952,1385),(84,951,1392),(325,950,1365),(438,949,1326),(630,946,1031),(641,961,984)]],
    [[(-1412,1063,1090),(-1361,1004,1172),(-1161,978,1337),(-1041,968,1366),(-597,942,1374)],
     [(-497,933,1371),(-88,904,1351),(129,908,1333),(260,900,1265),(641,888,951),(680,889,900)]],
    [[(-1503,1022,1040),(-1447,996,1095),(-1140,985,1285),(-921,981,1329),(-712,975,1336),(-498,965,1337)],
     [(-408,959,1339),(-269,949,1324),(-85,934,1276),(401,908,1055),(615,895,936),(649,892,904)]],
    [[(-1475,990,1024),(-1443,955,1110),(-1286,938,1254),(-1167,928,1288),(-959,921,1315),(-681,909,1312),(-610,912,1298)],
     [(-524,891,1289),(-325,893,1277),(-124,888,1229),(453,879,940),(524,875,883)]],
    [[(-1422,911,930),(-1118,897,1249),(-1067,895,1262)],
     [(-1036,892,1264),(-249,861,1280)],
     [(-157,858,1280),(116,850,1266),(665,842,865)]]
]
INK=0x171f29
DARK=0x252c37
SEAL=0x101a23
TRIM=0x3b4148
BRIGHT=0xe5edf1
SILVER=0x9db0bf
WHITE=0xfff8df
AMBER=0xff9d16
RED=0xd21526    # Braking faces tagged by this exact colour.
BURGUNDY=0x811627

def clamp(x):
    return min(1,max(0,x))

def tint(c,f):
    return sum(min(255,max(0,round((c>>j&255)*f)))<<j for j in (0,8,16))

def mix(a,b,t):
    return tuple(x+(y-x)*t for x,y in zip(a,b))

def segments(seq):
    return zip(seq,seq[1:])

def curve(seq,z):
    for (a,y),(b,h) in segments(seq):
        if z<=b:
            return y+(h-y)*clamp((z-a)/(b-a))
    return seq[-1][1]

def quad(col,a,b,c,d=None):
    points=tuple(tuple(round(v) for v in p) for p in (a,b,c,c if d is None else d))
    if len(set(points))>=3:
        faces.append((col,points))

def rect(col,x,y,z,w,h):
    quad(col,(x-w,y-h,z),(x+w,y-h,z),(x-w,y+h,z),(x+w,y+h,z))

def disc(col,x,y,z,w,h,n=10):
    def p(i):
        return x+w*cos(2*pi*i/n),y+h*sin(2*pi*i/n),z
    for i in range(n//2):
        quad(col,p(i),p(-i),p(i+1),p(-i-1))

def line(col,p,q,width,mapper):
    x,y=p
    u,v=q
    scale=width*.5/hypot(x-u,y-v)
    dx,dy=scale*(y-v),scale*(u-x)
    quad(col,mapper(x+dx,y+dy),mapper(u+dx,v+dy),mapper(x-dx,y-dy),mapper(u-dx,v-dy))

def polyline(col,pts,width,mapper):
    for p,q in segments(pts):
        line(col,p,q,width,mapper)

def build(model,simple):
    global m,low,L,W,H,R,F,T,C,roof,faces,B,A,bug,gol
    m,low,faces=model,simple,[]
    length,width,H,wb,over,T,C=DIMS[m]
    L,W=length/2,width/2
    R=over-L
    F=R+wb
    roof=ROOFS[m]
    bug,gol=m==1,m==0
    A=L-(195 if bug else 104)  # rear plane
    B=L-(181 if bug else 104)  # nose plane
    for s in [-1,1]:
        shell(s)
        cabin(s)
        if not low:
            doors(s)
        if bug:
            wings(s)
    # A dark floor closes the wheel wells when viewed low over the track.
    quad(INK,(-W+87,191,-A),(W-87,191,-A),(-W+87,191,B),(W-87,191,B))
    if bug:
        beetle_ends()
    else:
        ends()
    return faces

def belt(z):
    return curve(BELT[m],z)

def width(z):
    if bug:
        return 615-270*clamp((-z-1220)/660)**1.3-300*clamp((z-870)/995)**1.25
    fall=clamp((abs(z)-L+460)/356)
    return W-(77 if gol else 126)*fall**2

def green(y):
    # Common plane for glass and door skin, so a small normal offset suffices.
    anchor=(743,606,760,758,756,749)[m]
    return anchor-(y-882)*(.234,.178,.234,.241,.246,.231)[m]

def shell(s):
    cuts=[-A,B,roof[0][0],roof[-1][0],0]
    cuts.extend(z for z,y in BELT[m] if -A<z<B)
    if low:
        cuts=[-A,B,roof[0][0],roof[-1][0],0,B-235,-A+220]
    if not bug:
        steps=5 if low else 10
        for axle in [R,F]:
            cuts.extend(axle+(T+35)*cos(pi*i/steps) for i in range(steps+1))
    cuts=sorted(set(round(z,2) for z in cuts))
    def section(z):
        w=width(z)
        y=belt(z)
        dist=min(abs(z-R),abs(z-F))
        h=176
        if not bug and dist<=T+35.01:
            h=T+sqrt(max(0,(T+35)**2-dist**2))
        # Sill, main pressing, shoulder, base of the glass, bonnet crown.
        f=clamp((abs(z)-1050)/750) if bug else 0
        edge=min(w-10,green(y)) if not bug else w-14
        if roof[0][0]<=z<=roof[-1][0]:
            edge=green(y)
        if bug and z< -1050:
            edge=width(z)-14
        return [(s*(w-39),h,z),(s*(w-6),max(h+4,336),z),
                (s*w,max(h+7,y-114),z),(s*(w-14),y-38,z),
                (s*edge,y,z),(s*edge*(.57 if bug else .71),y+21+44*f,z),
                (0,y+(49 if bug else 26)+46*f,z)]
    for a,b in segments(cuts):
        p,q=section(a),section(b)
        cap=b<=roof[0][0] or a>=roof[-1][0]
        rows=([0,2,4,6] if low else list(range(7))) if cap else ([0,2,4] if low else list(range(5)))
        shades=(.65,.845,.98,1.15,1.06,1.14)
        for i,j in segments(rows):
            k=shades[i] if not low else (.83 if i==0 else 1.05)
            col=tint(C,k*(1 if s>0 or i>3 else .939))
            quad(col,p[i],q[i],p[j],q[j])
        if not low and cap and not bug and a>=roof[-1][0]:
            for off,col in [(0,tint(C,.75)),(14,tint(C,1.20))]:
                def crease(row,w):
                    x,y,z=row[5]
                    return x+s*(off+w-85*clamp((z-960)/810)),y+11,z
                quad(col,crease(p,0),crease(q,0),crease(p,13),crease(q,13))
    if bug:
        return
    for axle in (R,F):
        lip=(68,0,53,74,102,54)[m]
        def arch(i,r):
            t=i*pi/steps
            z=axle+(T+r)*cos(t)
            return s*(width(z)+7+(r>30)*5),T+(T+r)*sin(t),z
        for i in range(steps):
            if not low:
                quad(INK,arch(i,6),arch(i+1,6),arch(i,36),arch(i+1,36))
            col=INK if m==4 else tint(C,.77+.33*sin(pi*(i+.5)/steps))
            quad(col,arch(i,34),arch(i+1,34),arch(i,lip),arch(i+1,lip))
        for i in (0,steps):
            x,y,z=arch(i,34)
            u,v,t=arch(i,lip)
            quad(INK if m==4 else tint(C,.74),(x,y,z),(u,v,t),(x,186,z),(u,186,t))

def cabin(s):
    def row(p):
        z,h=p
        y=belt(z)
        w=green(h-41)
        if bug and z< -1050:
            w=width(z)-14
        return [(s*((width(z)-14) if bug and z< -1050 else green(y)),y,z),
                (s*w,h-41,z),(s*(w-62),h-11,z),(0,h,z)]
    back=1 if bug else 0
    for i,(p,q) in enumerate(segments(roof)):
        a,b=row(p),row(q)
        quad(tint(C,.90),a[0],b[0],a[1],b[1])
        front=i==len(roof)-2
        if i==back or front:
            # A curved outer seal, a canted top edge, a cooler reflected band.
            # All the layers above the belt share their boundary vertices.
            direction=1 if front else -1
            def frame(t,u,d=0):
                x,y,z=mix(mix(a[1],a[3],u),mix(b[1],b[3],u),t if not front else 1-t)
                return x,y+u*(1-u)*42+d*.55,z+direction*(u*(1-u)*54+d)
            for j in [1,2]:
                quad(tint(C,1.06),a[j],a[j+1],b[j],b[j+1])
            base=(.08,.23,.047,.025,.06,.097)[m] if not front else .06
            top=.90 if not bug else .865
            border=(.10,.22,.066,.044,.106,.099)[m] if not front else (.079 if not bug else .11)
            # Coloured reveals. The Beetle's small, radiused backlight is inset.
            coords=[(base,border+.064),(base+.062,border),(.65,border-.032),(top-.046,border-.014),(top,border+.031)]
            if low:
                coords=coords[::2]
            for j,((t,l),(u,r)) in enumerate(segments(coords)):
                def pane(t,x,d):
                    return frame(t,x,d+(11 if bug else 6))
                shade=(0x203546 if j==0 else 0x253e50) if t<.62 else 0x52728a
                if low:
                    shade=0x243c52
                quad(shade,pane(t,l,32),pane(t,1,32),pane(u,r,32),pane(u,1,32))
                if not low:
                    quad(INK,pane(t,l-.035,32),pane(t,l,32),pane(u,r-.035,32),pane(u,r,32))
            if not low:
                for k,d in [(0,-.039),(-1,.04)]:
                    t,u=coords[k]
                    quad(INK,pane(t,u-.035,32),pane(t,1,32),pane(t+d,u-.024,28),pane(t+d,1,28))
                if front or (s>0 and not bug):
                    def blade(u,t):
                        return frame(t,u,59)
                    line(SEAL,(.145,.205),(.99,.133),.041,blade)
                    line(SEAL,(.924,.084),(.59,.17),.041,blade)
                if not front and not bug:
                    for t in [.34,.48,.62]:
                        quad(0x20354a,frame(t,.113,49),frame(t,1,49),frame(t+.009,.113,49),frame(t+.009,1,49))
        else:
            for j in [1,2]:
                quad(tint(C,1.20 if j==1 else 1.10),a[j],b[j],a[j+1],b[j+1])
            if not low and i>back:
                def gutter(p,t):
                    x,y,z=mix(p[2],p[3],t)
                    return x,y+5,z
                quad(tint(C,.63),gutter(a,0),gutter(b,0),gutter(a,.027),gutter(b,.027))
    for panel in GLASS[m]:
        def point(p,t):
            z,a,b=p
            y=a+(b-a)*t
            return s*(green(y)+15),y,z
        bands=[(0,.054,SEAL),(.054,.59,0x192f40),(.59,.77,0x254559),(.77,.945,0x45677c),(.945,1,SEAL)]
        if low:
            bands=[(0,1,0x203548)]
        for a,b in segments(panel):
            for t,u,c in bands:
                quad(c,point(a,t),point(b,t),point(a,u),point(b,u))
        if not low:
            def glass(z,y):
                return s*(green(y)+21),y,z
            for z,l,h in [panel[0],panel[-1]]:
                line(SEAL,(z,l),(z,h),22,glass)
            if panel is GLASS[m][-1]:
                if m in [0,1]:
                    z=326 if bug else 462
                    line(INK,(z,950 if bug else 887),(z-32,1360 if bug else 1100),21,glass)
                # Dark triangle behind the mirror.
                z,l,h=panel[-1]
                quad(INK,glass(z,l),glass(z-143,l),glass(z-123,l+112))
    if m==3 and not low:
        # Small squared lip above the backlight.
        quad(tint(C,1.18),(s*567,1370,-1353),(0,1386,-1353),(s*562,1384,-1183),(0,1400,-1183))
        quad(DARK,(s*567,1370,-1353),(0,1386,-1353),(s*565,1350,-1350),(0,1364,-1350))

def doors(s):
    side=615 if bug else W
    def wall(z,y,d=8):
        return s*(side+d),y,z
    def strip(l,r,base,top,col,d=8,rise=0):
        quad(col,wall(l,base+rise,d),wall(r,base,d),wall(l,top+rise,d),wall(r,top,d))
    lhs,rhs=R+T+48,F-T-48
    if m==4:
        for d,axle in [(1,F)]:
            reach=228
            for y,h,c in [(207,454,INK),(454,477,TRIM)]:
                z=axle+d*340
                quad(c,wall(z,y,11),wall(z+d*reach,y,-10),wall(z-d*21,h,10),wall(z+d*reach,h,-16))
    if gol:
        strip(lhs,rhs,180,535,TRIM)
        strip(lhs,rhs,474,533,INK,14)
        strip(lhs,rhs,497,517,0xff4434,18)
        strip(lhs,rhs,181,227,DARK,15)
        strip(-1500,1380,807,822,tint(C,.56),-8,28)
    elif bug:
        strip(lhs,rhs,212,253,BRIGHT,94)
        strip(lhs,rhs,253,273,DARK,97)
        strip(-1025,862,862,881,BRIGHT)
        quad(INK,wall(lhs,273,97),wall(rhs,273,97),wall(lhs,269,-29),wall(rhs,269,-29))
    elif m==3:
        # The low die line of the Celta is part of the door, not a rub strip.
        strip(lhs,rhs,248,285,tint(C,.66),6,58)
        strip(lhs,rhs,285,309,tint(C,1.21),8,58)
        strip(lhs,rhs,187,202,tint(C,.62),-9,3)
        strip(-1450,740,747,761,tint(C,1.16),0,37)
    else:
        y,h,rise={2:(510,44,20),4:(501,48,9),5:(458,45,0)}[m]
        strip(lhs+42,rhs-9,y,y+h,INK,10,rise)
        strip(lhs+51,rhs-15,y+h-11,y+h,0x596575,14,rise)
        strip(lhs,rhs,182,212,tint(C,.58),-12)
        if m==5:
            strip(lhs+6,rhs,417,432,tint(C,.60),11)
            strip(-1490,899,758,776,tint(C,1.13),1,20)
    seam=tint(C,.53)
    split=(-456,-304,-548,-455,-565,-203)[m]
    last=(679,685,699,666,588,681)[m]
    top=(863,900,853,875,829,812)[m]
    def seam_pt(z,y):
        return wall(z,y,11 if y<726 else (1 if bug else -9))
    if bug:
        last=616
    polyline(seam,[(split,top+34),(split,378),(split+52,247),(last-34,247),(last,363),(last,top)],13,seam_pt)
    if m==5:
        polyline(seam,[(-1115,872),(-1080,669),(-945,557),(-891,425),(-863,252),(-142,247)],15,seam_pt)
        polyline(INK,[(-1055,888),(-1055,1265)],19,lambda z,y:(s*(green(y)+18),y,z))
    for z in ([split+118,-943] if m==5 else [split+121]):
        y=top-(76 if m!=3 else 91)
        if m in (2,3):
            for j in range(4):
                a,b=j*pi/4,(j+1)*pi/4
                quad(INK,wall(z+67*cos(a),y+43*sin(a)),wall(z+67*cos(a),y-43*sin(a)),
                    wall(z+67*cos(b),y+43*sin(b)),wall(z+67*cos(b),y-43*sin(b)))
            strip(z-46,z+46,y+4,y+14,0x67737c,15)
        else:
            strip(z-68,z+68,y-32,y+30,INK if not bug else SILVER,13)
            strip(z-52,z+49,y+8,y+18,BRIGHT if bug else 0x68717d,18)
    if not bug:
        if m in [3,5]:
            strip(805,890,611,652,AMBER)
        if s==(1 if m in [2,4] else -1) and not gol:
            z=R-100
            y=802 if m==3 else 733
            polyline(tint(C,.59),[(z+74*cos(i*pi/6),y+73*sin(i*pi/6)) for i in range(13)],12,lambda z,y:wall(z,y,5))
    # Mirror stem, outer housing and glass. The 1200 has one small chrome mirror.
    if bug and s==1:
        return
    z=last-128
    h=top+91
    col=SILVER if bug else INK
    def mirror(x,y,d):
        return s*(side+x),h+y,z+d
    quad(col,mirror(-81,-33,0),mirror(103,-28,0),mirror(-69,5,0),mirror(94,27,0))
    if bug:
        disc(SILVER,s*746,h+47,z,55,57)
        disc(BRIGHT,s*746,h+47,z-6,47,48)
        return
    for d in (-30,48):
        quad(col,mirror(37,-41,d),mirror(179,-37,d),mirror(43,52,d),mirror(163,55,d))
    quad(0x9dbecb,mirror(51,-26,-35),mirror(167,-24,-35),mirror(56,39,-35),mirror(152,41,-35))
    quad(TRIM,mirror(43,52,-30),mirror(163,55,-30),mirror(43,52,48),mirror(163,55,48))
    quad(DARK,mirror(179,-37,-30),mirror(163,55,-30),mirror(179,-37,48),mirror(163,55,48))

# Lamp lenses were profiled in two planes. The last column wraps round the wing.
# x, bottom, top, depth behind the front edge of the inboard lens.
HEADS={
 0:[(335,504,696,0),(642,502,691,4),(721,512,685,41),(765,529,671,132)],
 2:[(306,548,558,0),(370,501,609,0),(492,491,648,8),(600,497,655,17),(699,506,643,69),(757,521,608,164),(775,550,591,242)],
 3:[(313,516,533,0),(389,509,639,4),(575,522,652,17),(680,531,647,49),(735,547,640,106),(772,564,616,196)],
 4:[(386,546,575,0),(404,510,645,0),(454,500,693,5),(554,504,723,12),(628,510,708,26),(685,519,650,69),(726,539,606,113),(738,555,580,144)],
 5:[(339,502,533,0),(377,496,651,2),(591,494,671,6),(673,499,665,35),(737,501,642,89),(764,518,624,139)]
}
# y, inner x, rear corner x, side return z, colour to next section.
TAILS={
 0:[(532,315,710,149,BURGUNDY),(551,313,718,164,RED),(655,311,724,177,AMBER),
    (726,310,724,177,BURGUNDY),(740,310,722,161,0)],
 2:[(544,546,638,85,BURGUNDY),(577,507,688,148,RED),(648,495,709,185,RED),
    (735,485,722,195,AMBER),(851,477,723,212,RED),(878,475,721,216,BURGUNDY),
    (942,475,711,224,0xc71a21),(996,693,705,217,0)],
 3:[(601,568,588,53,BURGUNDY),(646,543,678,119,WHITE),(720,543,703,148,RED),
    (753,537,717,176,AMBER),(822,539,722,187,RED),(899,564,720,205,0xb71c31),
    (968,632,700,215,BURGUNDY),(1004,692,694,215,0)],
 4:[(468,530,660,105,BURGUNDY),(485,482,706,148,RED),(548,472,727,172,0x622132),
    (619,471,730,183,RED),(692,479,724,173,0xb82232),(747,493,705,146,0xef3e38),
    (790,538,679,115,0xc5222b),(807,583,637,92,0)],
 5:[(456,453,641,143,BURGUNDY),(476,436,692,167,RED),(557,441,708,197,AMBER),
    (624,458,714,199,RED),(706,487,713,213,0xe02724),(759,534,709,216,BURGUNDY),
    (787,614,697,227,0)]
}

def bumper(d):
    front=d>0
    # Front and back bumper top, apron bottom.
    high=(485,0,484,501,504,481)[m] if front else (480,0,548,554,458,431)[m]
    base=(166,0,186,213,161,201)[m]
    y=high
    rows=[(base,-47,.974,INK),(base+52,-7,1.,DARK),(y-92,0,1.,0x303641),
          (y-58,-6,1.,0x464d56),(y-42,-10,.996,0x292e37),(y-9,-22,.994,TRIM),(y,-118,.94,INK)]
    if low:
        rows=[rows[0],rows[2],rows[-1]]
    profile=[(0,0),(430,-8),(616,-32),(735,-84),(W+2,-169),(W+6,-326)]
    if not gol:
        start=L-F if front else L+R
        profile[-1]=(W+11,-max(175,start-301))
        profile[-2]=(W+3,-min(151,start-337))
    if m==4:
        profile[-1]=(W+11,-365 if front else -222)
    if gol:
        profile=[(0,0),(511,-2),(699,-12),(774,-46),(W-3,-124),(W,-300)]
    if low:
        profile=profile[::2]+profile[-1:]
    for s in (-1,1):
        def p(r,t,extra=0):
            h,a,b,_=r
            w,z=t
            return s*w*b,h,d*(L+z+a*clamp(1.26+z/250)+extra)
        for a,b in segments(profile):
            for r,t in segments(rows):
                quad(r[3],p(r,a),p(r,b),p(t,a),p(t,b))
            if gol and not low:
                quad(0xff3d33,p((413,-2,1,0),a,6),p((413,-2,1,0),b,6),
                     p((432,-3,1,0),a,6),p((432,-3,1,0),b,6))
        if not low and front:
            if gol:
                rect(INK,s*534,294,L-7,137,66)
                rect(WHITE,s*534,296,L-2,111,41)
            elif m==3:
                quad(INK,(s*256,307,L+4),(s*466,310,L-4),(s*256,386,L+4),(s*530,386,L-7))
                rect(TRIM,s*373,344,L+6,91,7)
            elif m==2:
                rect(INK,s*337,292,L+4,92,28)
    if not low and front:
        if m in (2,3,5):
            rect(INK,0,base+64,L+6,401,31)
            rect(TRIM,0,base+64,L+9,391,5)
            for x in [-293,293]:
                rect(DARK,x,base+64,L+10,9,28)
        if m==5:
            rect(0x676c70,0,430,L-4,416,9)

def registration(y,z,d):
    rect(INK,0,y,z,222,79)
    rect(0xf4f0d9,0,y,z+d*6,201,59)
    if low:
        return
    # Small mixed-width marks read as characters at 640x480.
    for i in range(7):
        rect(INK,(i-3)*48+(-8 if i<3 else 9),y,z+d*10,9+i%3*2,31)
    rect(0x909a9d,0,y+43,z+d*10,198,5)

def badge(y,z,d):
    if low:
        rect(BRIGHT,0,y,z,41,22)
    elif m==2:
        if d==1:
            for i in range(5):
                x=22*i-50
                quad(BRIGHT,(x,y-23,z),(x+12,y-23,z),(x+14,y+23,z),(x+26,y+23,z))
        else:
            rect(INK,0,y,z,40,11)
    elif m==5:
        disc(BRIGHT,0,y,z,60,29)
        disc(0x143973,0,y,z+d*6,51,22)
        rect(0xcdd7df,0,y,z+d*10,27,4)
    else:
        radius=53 if gol else 44
        disc(BRIGHT,0,y,z,radius,radius,12)
        disc(INK if d==1 else tint(C,.71),0,y,z+d*5,radius-11,radius-11,12)
        if m in (3,4):
            rect(BRIGHT,0,y,z+d*8,51,9)
            rect(0xe6b354,0,y,z+d*11,22,13)
        else:
            polyline(BRIGHT,[(-33,19),(-14,-26),(0,-4),(14,-26),(33,19)],9,lambda x,k:(x,y+k,z+d*11))

def nose(s):
    head=HEADS[m]
    for i,(a,b) in enumerate(segments(head)):
        def p(t,f):
            x,y,h,z=t
            return s*x,y+(h-y)*f,B+45-z
        amber=(m==0 and i>=1) or (m==2 and i>=3)
        bands=[(0,.083,INK),(.083,.27,SILVER),(.27,.62,0xf5edda),(.62,.90,0xfffef3),(.90,1,INK)]
        if amber:
            bands=[(0,.1,INK),(.1,.47,0xdf661a),(.47,.89,AMBER),(.89,1,INK)]
        if low:
            bands=[(0,1,AMBER if amber else WHITE)]
        for x,y,c in bands:
            quad(c,p(a,x),p(b,x),p(a,y),p(b,y))
        if not low and i==len(head)-3 and not amber:
            quad(0xffbd57 if m!=5 else 0xf0e4ca,p(a,.25),p(b,.25),p(a,.68),p(b,.68))
        if not low and i and i<len(head)-2:
            q=mix(a,b,.09)
            quad(0x8b999d,p(a,.08),p(q,.08),p(a,.92),p(q,.92))
    if gol:
        disc(INK,s*287,589,B+113,106,108,14)
        disc(SILVER,s*287,589,B+119,87,91,14)
        disc(WHITE,s*287,594,B+125,77,80,14)
        if not low:
            rect(0xe9decc,s*287,575,B+129,68,11)

def grille():
    z=B+43
    if m==5:
        # The Mk3 has a smooth body-coloured panel between the headlights.
        rect(tint(C,1.05),0,584,z,352,91)
        rect(tint(C,.65),0,512,z+5,350,9)
        badge(562,z+13,1)
    else:
        bottom,top,y,h=((350,350,593,101),(),(379,273,530,42),(270,379,565,68),(306,375,552,42))[m]
        quad(INK,(-bottom,y-h,z),(bottom,y-h,z),(-top,y+h,z),(top,y+h,z))
        if not low:
            if gol:
                for j in range(-2,3):
                    rect(0x39414c,0,y+j*36,z+6,345,6)
                rect(INK,0,700,z,660,10)
            if m==2:
                for j in range(-4,5):
                    rect(0x394458,j*58,y,z+4,6,32)
            if m==3:
                rect(SILVER,0,y+3,z+5,322,9)
                rect(0x384451,0,y-36,z+5,285,6)
            if m==4:
                rect(SILVER,0,y+35,z+6,332,7)
                rect(DARK,0,y-26,z+6,285,8)
        badge(615 if m==2 else y,z+15,1)
    registration((333,0,373,366,352,363)[m],L+7,1)

def rear_lens(s):
    rows=TAILS[m]
    for j,(a,b) in enumerate(segments(rows)):
        def p(t,i):
            y,x,r,d,c=t
            # The tail lenses end on a curved flank. Their upper and lower tips
            # disappear into the painted panel instead of forming a rectangular fin.
            extent=clamp((r-x)/145)
            edge=r+(W-13-r)*extent
            wrap=(d+27)*extent
            if m==4:
                wrap*=.57
            if m==3:
                wrap=curve([(601,47),(646,82),(720,130),(822,144),(899,125),(968,94),(1004,85)],y)
                edge=curve([(601,624),(646,711),(720,757),(822,765),(899,750),(968,725),(1004,698)],y)
            return s*(x,r,edge)[i],y,-A+(-45,-27,-27+wrap)[i]+(max(0,y-905)*.78 if m in [2,3] else 0)
        col=a[-1]
        quad(col,p(a,0),p(a,1),p(b,0),p(b,1))
        quad(tint(col,.77),p(a,1),p(a,2),p(b,1),p(b,2))
        if not low:
            def edge(t):
                x,y,z=p(t,0)
                return x-s*12,y,z+3
            quad(0x501c26,edge(a),p(a,0),edge(b),p(b,0))
            if m in (2,3,5) and j in (3,4):
                quad(BURGUNDY,p(a,0),p(a,1),p(mix(a,b,.084),0),p(mix(a,b,.084),1))
    if low:
        return
    if gol:
        rect(WHITE,s*368,688,-A-50,46,29)
        for x in (426,550):
            rect(BURGUNDY,s*x,632,-A-51,7,88)
    elif m==2:
        disc(WHITE,s*539,791,-A-54,45,39)
    elif m==3:
        rect(0xffce62,s*625,793,-A-51,31,22)
        rect(0xe3d9c2,s*591,691,-A-51,22,16)
    elif m==5:
        rect(WHITE,s*492,515,-A-53,46,35)

def hatch():
    if m in [2,3]:
        rect(INK,0,365,-L-3,289,92)
        rect(TRIM,0,373,-L-6,266,80)
        registration(365,-L-10,-1)
    else:
        y=[633,0,0,0,601,563][m]
        rect(INK if gol else tint(C,.61),0,y,-A-27,321 if gol else 265,112 if gol else 91)
        registration(y,-A-39,-1)
    if low:
        return
    # Cross-car hatch crease, lock, name plates and wiper pivot.
    z=-A-24
    if gol:
        for s in [-1,1]:
            for x in [159,589]:
                quad(INK,(s*(x-20),896,-A-38),(s*(x+20),896,-A-38),
                    (s*(x-20),1003,-A-85),(s*(x+20),1003,-A-85))
        rect(INK,0,1000,-A-85,730,24)
        quad(0x3e454e,(-731,1024,-A-85),(731,1024,-A-85),(-681,1022,-A+40),(681,1022,-A+40))
        rect(DARK,0,750,z,686,9)
        rect(BRIGHT,-457,822,z,101,14)
        rect(INK,481,825,z,89,19)
        rect(SILVER,478,825,z-4,70,9)
        disc(INK,0,828,z,18,18)
    else:
        base=(0,0,564,571,473,454)[m]
        w=(0,0,483,524,464,430)[m]
        rect(tint(C,.42),0,base,z,w,10)
        for s in (-1,1):
            rect(BRIGHT,s*(w-120),base+(104 if m!=5 else 135),z,72 if s<0 else 56,12)
            rect(tint(C,.51),s*(w-120),base+(88 if m!=5 else 119),z,64 if s<0 else 45,6)
        if m==2:
            rect(tint(C,.52),0,873,z,471,8)
            disc(INK,0,837,z-11,28,20)
        if m==3:
            badge(741,z-8,-1)
            disc(INK,0,660,z-7,20,19)
            rect(0x45505d,0,476,-L+8,421,10)
            for s in (-1,1):
                quad(INK,(s*278,315,-L-9),(s*475,319,-L+2),(s*278,392,-L-7),(s*533,386,-L+6))
                rect(BRIGHT,s*465,329,-L-6,21,7)
        if m==4:
            rect(DARK,0,766,z,51,87)
            badge(796,z-10,-1)
            rect(INK,0,717,z-16,79,14)
        if m==5:
            badge(744,z-12,-1)
            rect(0x555a65,0,384,-L+5,416,7)
    for x in ([-496,-411] if gol else [-466]):
        disc(SILVER,x,194,-L-8,42,33)
        disc(INK,x,194,-L-13,30,23)

def ends():
    for d in [-1,1]:
        z=-A if d<0 else B
        w=width(z)
        y=belt(z)
        rect(tint(C,.88 if d==1 else .83),0,(y+205)/2,z,w,(y-205)/2)
        # Close the bevel under the crown, including the small corner transitions.
        for s in (-1,1):
            quad(tint(C,1.03),(0,y-3,z),(s*w,y-3,z),(0,y+26,z),(s*w*.71,y+21,z))
            quad(tint(C,1.03),(s*w*.71,y+21,z),(s*w,y-3,z),(s*(w-10),y,z))
        bumper(d)
    for s in (-1,1):
        nose(s)
        rear_lens(s)
    grille()
    hatch()

def wings(s):
    steps=8 if low else 14
    for axle in (R,F):
        sign=-1 if axle==R else 1
        def p(i,r,w):
            a=pi*i/steps
            z=axle+sign*(r+52*cos(a))*cos(a)
            x=w if w else width(z)-38
            return s*x,242+r*sin(a),z
        # Pressed metal arches curving back into the central shell.
        profiles=[(365,711,.64),(389,748,.79),(476,770,.99),(538,727,1.20),
                  (572,626,1.09),(563,0,.85)]
        if low:
            profiles=profiles[::2]+profiles[-1:]
        for i in range(steps):
            for (a,x,k),(b,y,_) in segments(profiles):
                quad(tint(C,k*(.82+.23*sin(pi*(i+.5)/steps))),p(i,a,x),p(i+1,a,x),p(i,b,y),p(i+1,b,y))
            quad(INK,p(i,365,711),p(i+1,365,711),p(i,350,572),p(i+1,350,572))
        if sign>0:
            # Sloped headlamp buckets. Tail pods on the '59 were much smaller.
            def ring(i,k):
                a=i*pi/7
                return s*600+(117+45*k)*cos(a),592+(124+35*k)*sin(a),F+552-190*k-42*sin(a)
            for j in range(14):
                quad(tint(C,.87+.26*sin(j*pi/7)),ring(j,0),ring(j+1,0),ring(j,1),ring(j+1,1))
                def lens(i,r,k):
                    a=i*pi/7
                    return s*600+117*r*cos(a),592+124*r*sin(a),F+552+k-42*r*sin(a)
                quad(BRIGHT,lens(j,1,0),lens(j+1,1,0),lens(j,.81,8),lens(j+1,.81,8))
                quad(WHITE if j<7 else 0xb8ced6,lens(j,.81,8),lens(j+1,.81,8),lens(0,0,20))
        else:
            disc(tint(C,1.09),s*595,504,R-628,80,95)
            disc(SILVER,s*595,504,R-633,57,73)
            disc(RED,s*595,504,R-640,43,59)
            rect(0xf24a39,s*595,532,R-645,22,12)
    if not low:
        # Body seam and chrome strip above the running board.
        polyline(BRIGHT,[(-1260,828),(-995,871),(789,874),(1317,787)],13,
                 lambda z,y:(s*(width(z)+9),y,z))
        # Semaphore behind the door instead of indicators on the wings.
        quad(INK,(s*600,969,-344),(s*600,969,-313),(s*568,1163,-344),(s*568,1163,-313))

def beetle_ends():
    for d in (-1,1):
        z=d*L
        end=-A if d<0 else B
        h=belt(end)
        w=width(end)
        quad(tint(C,.86),(-w+29,234,end),(w-29,234,end),(-w+14,h,end),(w-14,h,end))
        quad(tint(C,1.12),(-w+14,h,end),(w-14,h,end),(-w*.54,h+68,end),(w*.54,h+68,end))
        quad(tint(C,1.09),(-w*.54,h+68,end),(w*.54,h+68,end),(0,h+95,end))
        for s in [-1,1]:
            def p(x,y,z):
                return s*x,y,d*(L-z)
            for (x,t),(u,v) in segments([(0,12),(375,21),(648,93),(727,184),(714,305)]):
                for a,b,c in [(268,295,0x647e8f),(295,339,BRIGHT),(339,359,SILVER)]:
                    quad(c,p(x,a,t),p(u,a,v),p(x,b,t),p(u,b,v))
                if not low and u>375:
                    quad(SILVER,p(x,436,t+20),p(u,436,v+20),p(x,458,t+20),p(u,458,v+20))
            if not low:
                for x in (391,665):
                    depth=8 if x==391 else 86
                    quad(SILVER,p(x,321,depth+26),p(x+23,321,depth+26),p(x,438,depth+25),p(x+23,438,depth+25))
                    rect(BRIGHT,s*x,371,d*(L-depth),21,119)
                    rect(SILVER,s*(x+14),363,d*(L-depth+1),9,100)
            quad(DARK,p(235,288,51),p(261,288,51),p(247,346,308),p(276,346,308))
            zs=[z for z,_ in BELT[m] if z>=808] if d>0 else [-1810,-1640,-1390]
            for a,b in segments(zs):
                def seam(z,k):
                    return s*(width(z)*.76+k),belt(z)+54,z
                quad(tint(C,.68),seam(a,0),seam(b,0),seam(a,15),seam(b,15))
        if d>0:
            registration(371,L+5,1)
            for a,b in segments([841,1100,1350,1580,1760,B]):
                quad(BRIGHT,(-10,belt(a)+105,a),(10,belt(a)+105,a),(-10,belt(b)+105,b),(10,belt(b)+105,b))
        else:
            registration(581,-1862,-1)
            disc(tint(C,1.12),0,654,-1847,82,58,12)
            rect(BRIGHT,0,668,-1855,69,12)
            for x in [-183,183]:
                disc(SILVER,x,212,-1996,35,31)
                disc(INK,x,212,-2004,25,21)
            # Vertical ventilation slots below rear window.
            for i in range(-13,14,2 if low else 1):
                x=i*27
                arc=35*(i/13)**2
                quad(INK,(x-8,902-arc,-1541),(x+8,902-arc,-1541),
                     (x-8,969-arc,-1482),(x+8,969-arc,-1482))

def generate():
    out=['/* Generated by tools/fleet.py */','static const BodyFace panels[]={']
    offsets=[0]
    for simplified in (False,True):
        for model in range(len(DIMS)):
            mesh=build(model,simplified)
            for col,points in mesh:
                assert 0<=col<=0xffffff
                assert all(abs(v)<2200 for p in points for v in p)
                out.append('{0xff%06xu,{'%col+','.join('{%d,%d,%d}'%p for p in points)+'}},')
            offsets.append(offsets[-1]+len(mesh))
    out+=['};','static const int ranges[]={'+','.join(map(str,offsets))+'};',
          '/* half track, rear z, front z, radius, half tread */',
          'static const float wheels[][5]={']
    for i,(length,width,_,base,rear,tyre,_) in enumerate(DIMS):
        half=(91,78,73,73,73,83)[i]
        track=width/2-half-(63 if i==1 else 20)
        z=rear-length/2
        values=[track,z,z+base,tyre,half]
        out.append('{'+','.join('%.4ff'%(v/1000) for v in values)+'},')
    out.append('};')
    return '\n'.join(out)+'\n'

if __name__=='__main__':
    Path(sys.argv[1]).write_text(generate())
