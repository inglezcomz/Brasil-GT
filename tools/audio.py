import math, wave, struct, shutil
from pathlib import Path
Path("disc").mkdir(exist_ok=True)
def write(name, seconds, fn,rate=22050):
    assert int(seconds*rate)<=65534  # Maximum number of samples in an AICA slot.
    with wave.open("disc/"+name+".wav","wb") as w:
        w.setparams((1,2,rate,0,"NONE","not compressed"))
        w.writeframes(b"".join(struct.pack("<h",int(max(-1,min(1,fn(i/rate)))*27000)) for i in range(int(seconds*rate))))
def tone(f,t): return math.sin(2*math.pi*f*t)
# Free-running engine beds. The last 128 ms overlap the first 128 ms.
# The motor was recorded at about 1,815 rpm, the air-cooled layer at
# 3,300 rpm. Make a seamless wrap, including the additional harmonics.
N=16384
OVERLAP=2048
def motor(file,start,cycles,gain,boxer):
    with wave.open('assets/'+file+'.wav','rb') as w:
        assert (w.getnchannels(),w.getsampwidth(),w.getframerate())==(1,2,16000)
        w.setpos(start)
        raw=[x[0]/32768 for x in struct.iter_unpack('<h',w.readframes(N+OVERLAP))]
    assert len(raw)==N+OVERLAP
    dc=sum(raw)/len(raw)
    for i in range(N):
        base=raw[i+OVERLAP]
        if i>=N-OVERLAP:
            blend=(1-math.cos((i-N+OVERLAP)*math.pi/OVERLAP))*.5
            base+=(raw[i-N+OVERLAP]-base)*blend
        t=i/N
        pulse=.054*tone(cycles*2,t)+.032*tone(cycles*4,t)+.017*tone(cycles*6,t)
        if boxer:pulse+=.071*tone(cycles,t)+.047*tone(cycles*3,t)
        yield int(29000*math.tanh((base-dc)*gain+pulse))
with open('disc/power.dat','wb') as f:
    for buf in (motor('motor',0,31,1.25,False),motor('fusca',16100,56,130,True)):
        f.write(struct.pack('<%dh'%N,*buf))
shutil.copyfile('assets/impact.wav','disc/hit.wav')
shutil.copyfile('assets/skid.wav','disc/skid.wav')
for retired in ('music','engine'):
    Path('disc/'+retired+'.wav').unlink(missing_ok=True)
write("boost",.6,lambda t:.37*tone(180+700*t,t)*math.sin(math.pi*t/.6))
write("ready",.15,lambda t:.38*tone(520,t)*min(1,t*160,(.15-t)*20))
write("go",.38,lambda t:.38*tone(1040,t)*min(1,t*160,(.38-t)*12))
