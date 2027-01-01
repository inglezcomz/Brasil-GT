import math, wave, struct, random
from pathlib import Path
Path("disc").mkdir(exist_ok=True)
rng=random.Random(42)
def write(name, seconds, fn,rate=22050):
    assert int(seconds*rate)<=65534  # Maximum number of samples in an AICA slot.
    with wave.open("disc/"+name+".wav","wb") as w:
        w.setparams((1,2,rate,0,"NONE","not compressed"))
        w.writeframes(b"".join(struct.pack("<h",int(max(-1,min(1,fn(i/rate)))*27000)) for i in range(int(seconds*rate))))
def tone(f,t): return math.sin(2*math.pi*f*t)
notes=[52,55,59,62,64,62,59,55,50,53,57,60,62,60,57,53]
def music(t):
    step=int(t*4)%len(notes); phase=t%0.25
    f=440*2**((notes[step]-69)/12)
    bass=440*2**((notes[(step//4)*4]-81)/12)
    return (.20*tone(f,t)+.07*tone(f*2,t))*math.exp(-phase*5)+.22*tone(bass,t)+.16*tone(65,t)*math.exp(-(t%0.5)*22)+.06*(rng.random()*2-1)*math.exp(-phase*35)
write("music",8,music,8000)
write("hit",.35,lambda t:(rng.random()*2-1)*math.exp(-t*13)*.65)
write("boost",.6,lambda t:.45*tone(180+700*t,t)*math.sin(math.pi*t/.6))
write("engine",.48,lambda t:(.22*tone(95,t)+.12*tone(190,t)+.07*tone(285,t))*min(1,t*40,(.48-t)*40))
# Short start-light beeps with click-free edges.
write("ready",.15,lambda t:.45*tone(520,t)*min(1,t*160,(.15-t)*20))
write("go",.38,lambda t:.46*tone(1040,t)*min(1,t*160,(.38-t)*12))
