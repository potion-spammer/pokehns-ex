import json,struct,re,os,sys
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
def tsattrs(path):
    b=open(f'data/tilesets/{path}/metatile_attributes.bin','rb').read()
    sz=2
    return [x&0x1ff for (x,) in struct.iter_unpack('<H',b)]
HDR=open('src/data/tilesets/headers.h').read(); MT=open('src/data/tilesets/metatiles.h').read()
def attr_file(tsname):
    body=re.search(r'const struct Tileset %s\s*=\s*\{(.*?)\};'%tsname,HDR,re.S).group(1)
    sym=re.search(r'\.metatileAttributes = (\w+)',body).group(1)
    return re.search(r'%s\[\]\s*=\s*INCBIN_\w+\("([^"]+)"'%sym,MT).group(1)
def load(layout_id):
    L={l['id']:l for l in json.load(open('data/layouts/layouts.json'))['layouts'] if 'id' in l}[layout_id]
    w,h=L['width'],L['height']; raw=open(L['blockdata_filepath'],'rb').read()
    blk=[int.from_bytes(raw[i*2:i*2+2],'little') for i in range(w*h)]
    def rd(ts):
        b=open(attr_file(ts),'rb').read()
        n=4 if len(b)%4==0 and 'frlg' in attr_file(ts) else 2
        return [int.from_bytes(b[i:i+n],'little')&(0x1ff if n==2 else 0x1ff) for i in range(0,len(b),n)]
    P=rd(L['primary_tileset']); S=rd(L['secondary_tileset'])
    nprim=512 if len(P)<=512 else len(P)
    def beh(mid): return P[mid] if mid<nprim and mid<len(P) else (S[mid-nprim] if 0<=mid-nprim<len(S) else 0)
    return w,h,blk,beh
LEDGES={56,57,58,59,60,61,62,63}
LEDGE_DIR={56:(1,0),57:(-1,0),58:(0,-1),59:(0,1)}  # MB_JUMP_EAST/WEST/NORTH/SOUTH
def sim(layout,start,moves,label,others=()):
    w,h,blk,beh=load(layout)
    x,y=start; bad=[]
    D={'up':(0,-1),'down':(0,1),'left':(-1,0),'right':(1,0)}
    for mv in moves:
        m=re.match(r'walk(?:_fast|_faster|_slow|_slowest)?_(up|down|left|right)$',mv)
        if not m: continue
        dx,dy=D[m.group(1)]; x+=dx; y+=dy
        if not(0<=x<w and 0<=y<h): bad.append(((x,y),'off map')); continue
        b=blk[y*w+x]; bh=beh(b&0x3ff)
        if (b>>10)&3: bad.append(((x,y),'collision'+(' (ledge)' if bh in LEDGES else '')))
        elif bh in LEDGES: bad.append(((x,y),'ledge'))
        elif (b>>12)==1 and (b&0x3ff)!=0: bad.append(((x,y),'water elev'))
        if (x,y) in others: bad.append(((x,y),'overlaps static object'))
    print('%-36s start=%s end=%s %s'%(label,start,(x,y),('OK' if not bad else bad)))
def movs(file,label):
    t=open(file).read(); m=re.search(label+r':\n((?:\t.*\n|\n)*?)\tstep_end',t)
    return [l.strip() for l in m.group(1).split('\n') if l.strip()]
