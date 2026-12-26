"""mGBA checks against a disposable ROM. Memory offsets are in bytes, ARM ABI."""
from pathlib import Path
import subprocess as sp, shutil, re, tempfile
root=Path(__file__).resolve().parents[1]
out=root/'build'/'qa'
out.mkdir(exist_ok=True)
rom=out/'tour.gba'
shutil.copyfile(root/'sunstreak.gba',rom)
def check(script,expected):
    log=sp.check_output([root/'build'/'emu',rom,root/'build'/'game.sym',*script.split()],cwd=out,text=True,timeout=100)
    got=[int(x) for x in re.findall(r'=(-?\d+)',log)]
    if got!=expected: raise AssertionError((expected,got,log))
def start():
    return 'run:180 run:4:128 run:4 run:4:1 run:5 run:4:1 run:6 set:g_auto=1 run:290 '
def gate(st,right):
    return f'set:g_warp={60+3240*(st+1)-4} poke:P:8:320000 poke:P:4:{8192 if right else -8192} run:22 '
def load(path):
    return f'run:80 import:{path} reset '
def routes():
    with tempfile.TemporaryDirectory() as td:
        save=Path(td)/'test.sav'
        # Synthetic legacy profile with non-default stage, scores and volume.
        legacy=bytearray([255]*32768)
        legacy[:8]=bytes.fromhex('314e5553050706ff')
        for i in range(5):legacy[8+i*12:20+i*12]=b'ACE\0'+(2345678-i).to_bytes(4,'little')+bytes([4,0,0,0])
        save.write_bytes(legacy)
        for r in range(8):
            script=load(save)+start()
            expect=[]
            st=0
            for i in range(3):
                right=(r>>(2-i))&1
                script+=gate(st,right)
                if i in (1,2):
                    script+='get:g_state run:4:2 run:6 '
                    expect+=[9]
                st=i*2+1+right
                script+='get:g_sec read:tour:4 read:tour:8 '
                expect+=[st*3,i+1,r>>(2-i)]
            script+=gate(st,0)+'get:g_state run:4:2 run:6 get:g_sec '+gate(7,0)
            script+=f'get:g_state read:tour:8 export:{save} '
            check(script,expect+[9,21,13,r])
            data=save.read_bytes()
            assert data[:256]==legacy[:256] and data[296:]==legacy[296:]
            values=[int.from_bytes(data[260+4*i:264+4*i],'little') for i in range(8)]
            assert all(v>0 for v in values[:r+1]) and not any(values[r+1:])
            check(load(save)+'run:120 '+''.join(f'read:book:{4+i*4} ' for i in range(8)),values)
            print('Route',r+1,values[r],flush=True)
        data=bytearray(save.read_bytes());data[264]^=1;save.write_bytes(data)
        check(load(save)+f'run:120 read:book:4 read:book:8 export:{save}',[0,0])
        assert save.read_bytes()[:256]==legacy[:256]
def gameplay():
    s=start()+'set:g_auto=0 poke:P:8:311296 poke:P:4:0 poke:P:12:0 poke:ncar:0:1 poke:car:0:1179327 poke:car:4:0 poke:car:8:172032 poke:car:12:300 poke:car:32:0 '
    check(s+'run:31:1 read:tour:72 run:22:17 read:tour:76 run:20:8 read:tour:76 run:2 run:1:8 run:50:1 get:g_v read:tour:32 run:3:2 read:tour:76',[83,103,103,376832,1,0])
    check(s+'run:15:1 poke:ncar:0:0 run:3:1 read:tour:68',[0])
    check(start()+'set:g_warp=1060 poke:tour:40:1 poke:tour:44:2819 run:2 read:tour:40 read:tour:28',[3,0])
    check(start()+'set:g_warp=1060 run:2 read:tour:40 read:tour:28',[2,1])
    check(start()+gate(0,1)+'poke:G:12:0 run:170 get:g_state run:3:8 run:5 get:g_state read:tour:4 read:tour:8 read:tour:76',[3,1,1,1,0])
    s=start()+gate(0,0)+gate(1,0)+'poke:G:12:6000 run:4:1 run:70:1 get:g_time '
    check(s+'run:5:8 run:20 get:g_state run:3:2 run:3 get:g_state get:g_sec',[6000,11,2,9])
    check(s+'poke:raid:16:40000 poke:G:8:2279 run:2 get:g_state get:g_time run:45 get:g_time',[6000,12,6600,6600])
    for st,peaks in enumerate([(20,66),(26,73),(16,69),(23,79),(18,63),(28,76),(19,71),(25,65)]):
        script=start()
        for peak in [*peaks,95]:
            script+=f'set:g_warp={60+st*3240+3240*peak//100} run:6 read:tour:64 '
        check(script,[16,16,0])
    drift=start()+'set:g_auto=0 poke:P:8:278528 poke:P:4:0 poke:P:12:0 poke:ncar:0:0 run:18:18 '
    check(drift+'read:slide:0 run:5:1 read:slide:8 run:2:2 read:slide:8',[18,44,0])
    check(start()+'set:g_auto=0 set:g_warp=1608 poke:P:8:327680 poke:P:4:-21504 run:16:1 read:slide:20 read:slide:36',[1,16])
    sea=start()+gate(0,0)+gate(1,0)+'run:4:2 run:6 '+gate(3,0)+'get:g_state poke:G:12:6000 run:4:1 run:185 '
    check(sea+'get:g_state read:river:12 get:g_time run:4:8 run:30 get:g_state run:4:2 run:3 get:g_sec',[9,10,1,6000,11,15])
    check(sea+'poke:river:12:12 poke:raid:16:12000 poke:G:8:1799 run:2 get:g_state get:g_time run:20 get:g_time',[9,12,6360,6360])
    print('Drift, cut, Hydro Rush OK')
    print('Boost, duels, retry, raids, weather OK')
if __name__=='__main__':
    gameplay()
    routes()
