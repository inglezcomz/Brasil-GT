"""Opening mix. Run from the project root. No music in the film.
The assets are original sound effects. Doppler, combustion, wind, tunnel
reflections and the four pulses are printed into the tracks below.
"""
import math as m
import random
import struct
import wave
from pathlib import Path

RATE = 16000
TAU = 2*m.pi
rng = random.Random(1999)
Path('disc').mkdir(exist_ok=True)

def read(file):
    with wave.open('assets/'+file+'.wav','rb') as s:
        assert (s.getnchannels(),s.getframerate(),s.getsampwidth()) == (1,RATE,2)
        return [v[0]/32768 for v in struct.iter_unpack('<h',s.readframes(s.getnframes()))]

def save(file,samples,gain=1):
    assert len(samples)<=65534 and len(samples)%32==0
    with wave.open('disc/'+file+'.wav','wb') as s:
        s.setparams((1,2,RATE,0,'NONE','not compressed'))
        s.writeframes(b''.join(struct.pack('<h',int(31000*m.tanh(x*gain))) for x in samples))

def ramp(a,b,x):
    t=min(1,max(0,(x-a)/(b-a)))
    return (3-2*t)*t*t

def echo(sig,taps):
    result=sig.copy()
    for delay,level in taps:
        off=int(delay*RATE)
        for i in range(off,len(sig)):
            result[i]+=sig[i-off]*level
    return result

def envelope(signal,attack,release):
    n=len(signal)
    return [x*ramp(0,attack,i/RATE)*ramp(0,release,(n-1-i)/RATE) for i,x in enumerate(signal)]

def flow(count):
    # Broad tire hiss with slower buffeting at the mic.
    slow=mid=fast=0
    for _ in range(count):
        r=rng.uniform(-1,1)
        fast+=.72*(r-fast)
        mid+=.22*(fast-mid)
        slow+=.038*(mid-slow)
        yield .28*fast+.51*mid+1.2*slow

def motor(phi,boxer=False):
    # Phase is measured in full cycles of the four cylinders.
    s=0
    for k,level in enumerate((1,.42,.87,.48) if boxer else (1,.86,.96,.82)):
        x=(phi*4-k-(0,.075,-.043,.11)[k]*(1 if boxer else .08))%4
        s+=level*m.exp(-x*(4 if boxer else 3.6))*(m.sin(TAU*x)+.39*m.sin(2*TAU*x)+.18*m.sin(5*TAU*x))
    return s+.11*m.sin(TAU*phi*2)

gol=read('gol')
for i in range(len(gol)):
    t=i/RATE
    gol[i]=gol[i]*(6.7-3.7*ramp(1.53,1.85,t))+.104*motor(t*8.7+.04*m.sin(t*13))*ramp(2,1.55,t)
save('rev',envelope(gol,.36,.14))

for j in range(2):
    xs=[];phi=0
    for i,air in enumerate(flow(44000)):
        t=i/RATE
        dx=22*(t-(1.68 if not j else .94))
        distance=m.hypot(dx,10 if not j else 18)
        freq=(107+22*t-33*ramp(1.48,1.68,t) if not j else 86+21*t)
        phi+=freq*(1-.083*dx/distance)/(4*RATE)
        car=motor(phi)+.18*m.sin(TAU*phi*4)+.044*m.sin(TAU*phi*12)
        wash=.84+.23*m.sin(t*4.35) if j else .54
        xs.append((.58*car+wash*air)*10/distance)
    save('sand' if j else 'road',envelope(xs,.095 if j else .26,.19))

crowd=read('crowd')
save('stands',envelope(crowd,.08,.57),3.34)

# One grouped lub-dub at each timestamp. The end is silent before the cut.
heart=[0.]*(RATE*7//2)
for n,at in enumerate((.18,1.02,1.86,2.70)):
    for dt,hz,level in ((0,57,.77),(.129,76,.366)):
        for j,noise in enumerate(flow(5344)):
            t=j/RATE
            y=m.sin(TAU*(hz*t+.68*(1-m.exp(-65*t))))
            y+=.46*m.sin(TAU*(hz*1.94*t+.54*(1-m.exp(-79*t))))+.16*noise
            heart[int((at+dt)*RATE)+j]+=level*(.8+.10*n)*y*ramp(0,.011,t)*m.exp(-t*25)
save('heart',echo(heart,[(.031,.24),(.083,.15),(.218,.067)]),1.64)

amb=read('fusca')
bug=[];phi=0
for i,air in enumerate(flow(4*RATE)):
    t=i/RATE
    dz=(t-2.25)*12.3
    distance=m.hypot(2.65,dz)
    phi+=(93+3*t+1.5*m.sin(14*t))*(1-.106*dz/distance)/(4*RATE)
    motor_sound=motor(phi,True)+.14*m.sin(TAU*phi*4)+.052*m.sin(TAU*phi*14)+.15*m.sin(TAU*phi*2)
    bug.append((.99*motor_sound+.56*air)*(2.65/distance)**1.34)
bug=echo(bug,[(.024,.42),(.047,.21),(.078,.24),(.159,.22),(.21,.122),(.348,.091),(.57,.05)])
save('tunnel',envelope([x+amb[i]*16 for i,x in enumerate(bug)],.31,.82))

# A brief mechanical lock and rush of air on the wordmark.
mark=[]
for i,air in enumerate(flow(28000)):
    t=i/RATE
    u=max(t-.205,0)
    metal=sum(m.sin(TAU*h*u) for h in (558,1190,1737,3534))
    wind=air*(.42*ramp(0,.204,t)*m.exp(-3*u)+1.55*m.exp(-31*u)*(u>0))
    mark.append(wind+.13*metal*m.exp(-11*u)+.63*m.sin(TAU*(41*u+1.58*(1-m.exp(-50*u))))*m.exp(-4*u))
save('mark',envelope(echo(mark,[(.054,.21),(.081,.19),(.16,.26),(.26,.11),(.461,.08)]),.02,.31))
