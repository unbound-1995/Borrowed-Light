# Packs the rooms and the story pictures: 8x8 tiles in 240 colours, depth tiles for walking behind things, walk and light maps.
import numpy as np, os, sys
src=open('/home/claude/game/art/pack.py').read().split("HD=48")[0]; exec(src)
D='/home/claude/game/art/'+(sys.argv[1] if len(sys.argv)>1 else 'rf')+'/'
HUDP=np.fromfile(O+'a_GREY_p.bin',np.uint16)[:16]
RM='HOME STREET SQUARE YARD ORSO STAIR LAMPTOP CHUTE1 CHUTE2 CAMP TAMSIN HOLLOW SOREN TUNNEL GARDEN TERRACE DOWN1 DOWN2 DOWN3 DUEL THRONE TENTH KILN MILL CHAPEL MIRROR'.split()
BA=dict(HOME='HOME',ORSO='HOME',STREET='RIM',SQUARE='RIM',YARD='RIM',STAIR='TOWER',LAMPTOP='TOWER',CHUTE1='CHUTES',CHUTE2='CHUTES',CAMP='GREY',TAMSIN='GREY',HOLLOW='HOLLOW',SOREN='HOLLOW',TUNNEL='HOLLOW',GARDEN='CROWN',TERRACE='CROWN',TENTH='GREY',KILN='CHUTES',MILL='HOME',CHAPEL='CROWN',MIRROR='LAMP')
hdr=['// made by packrooms.py','enum{'+','.join(f'RM_{n}={i+8 if i<21 else i+11}' for i,n in enumerate(RM))+',RM_END};','typedef struct{const u32*t,*k,*m,*w,*l;const u16*p;s16 w_,h_,oy;u8 gw,gh,ba;}RoomD;']; asm=[]; tab=[]; tot=0
def quant(rgb):
    H,W,_=rgb.shape; f=rgb.reshape(-1,3).astype(np.float32); g=f.mean(1,keepdims=True); f=np.clip(g+(f-g)*1.12,0,255); f=np.clip((f/255)**.92*255,0,255); C=kmeans(f[::max(1,len(f)//40000)],239,12)
    yy,xx=np.mgrid[0:H,0:W]; by=np.array([[0,8,2,10],[12,4,14,6],[3,11,1,9],[15,7,13,5]])/16.-.47; d=by[yy%4,xx%4].reshape(-1,1)*5.0
    ix=near(f+d,C)+17; p=np.zeros(256,np.uint16); p[:16]=HUDP; p[17:17+len(C)]=c15(C); return ix.reshape(1,H,W),p
for n in RM:
    if not os.path.exists(D+n+'.hdr'): print('missing',n); continue
    W,H,oy,gw,gh,_=np.fromfile(D+n+'.hdr',np.int32); ix,p=quant(np.fromfile(D+n+'.rgb',np.uint8).reshape(H,W,3)); tiles(ix,8).tofile(O+f'r_{n}_t.bin'); p.tofile(O+f'r_{n}_p.bin')
    k=np.fromfile(D+n+'.key',np.uint8).reshape(H//8,8,W//8,8).transpose(0,2,1,3).reshape(-1,64); k=np.where(k>0,(np.minimum(k.astype(int),253)+1)&~1,0).astype(np.uint8); u,inv=np.unique(np.concatenate([np.zeros((1,64),np.uint8),k]),axis=0,return_inverse=True); inv=inv.reshape(-1)[1:]; assert not u[0].any(); u.tofile(O+f'r_{n}_k.bin'); inv.astype(np.uint16).tofile(O+f'r_{n}_m.bin')
    wk=np.fromfile(D+n+'.walk',np.uint8); wk.tofile(O+f'r_{n}_w.bin'); np.fromfile(D+n+'.light',np.uint8).tofile(O+f'r_{n}_l.bin')
    mk=[l.split() for l in open(D+n+'.mk')]; wk=wk.reshape(gh,gw)
    # every named place needs ground beside it that can be walked to from the first one
    lab=np.zeros((gh,gw),int); st=[(int(float(b)*4),int(float(a)*4)) for _,a,b in mk]
    def nearw(j,i):
        q=[(abs(a-j)+abs(b-i),a,b) for a in range(max(0,j-4),min(gh,j+5)) for b in range(max(0,i-4),min(gw,i+5)) if wk[a,b]]; return min(q)[1:] if q else None
    s=nearw(*st[0]); Q=[s]; lab[s]=1
    while Q:
        j,i=Q.pop()
        for a,b in((1,0),(-1,0),(0,1),(0,-1)):
            if 0<=j+a<gh and 0<=i+b<gw and wk[j+a,i+b] and not lab[j+a,i+b]: lab[j+a,i+b]=1; Q.append((j+a,i+b))
    bad=[m[0] for m,q in zip(mk,st) if nearw(*q) is None or not lab[nearw(*q)]]
    for a,x,z in mk: hdr.append(f'#define {n}_{a} {round(float(x)*256)},{round(float(z)*256)}')
    sz=sum(os.path.getsize(O+f'r_{n}_{c}.bin') for c in 'tkmwl'); tot+=sz; print(n,W,H,'depth tiles',len(u),'UNREACHABLE '+str(bad) if bad else 'ok',sz//1024,'KB')
    asm+=[f'inc r_{n}_{c} r_{n}_{c}.bin' for c in 'tkmwlp']; hdr.append('extern const u32 '+','.join(f'r_{n}_{c}[]' for c in 'tkmwl')+f'; extern const u16 r_{n}_p[];'); tab.append(f'{{r_{n}_t,r_{n}_k,r_{n}_m,r_{n}_w,r_{n}_l,r_{n}_p,{W},{H},{oy},{gw},{gh},AR_{BA.get(n,"LAMP")}}}')
hdr.append('static const RoomD rooms[]={'+',\n'.join(tab)+'};')
for i in range(10):
    ix,p=quant(np.fromfile(D+f'still{i}.rgb',np.uint8).reshape(192,256,3)); tiles(ix,8).tofile(O+f'st_{i}.bin'); p.tofile(O+f'st_{i}_p.bin'); asm+=[f'inc st_{i} st_{i}.bin',f'inc st_{i}_p st_{i}_p.bin']; tot+=49152
hdr.append('extern const u32 '+','.join(f'st_{i}[]' for i in range(10))+'; extern const u16 '+','.join(f'st_{i}_p[]' for i in range(10))+';'); hdr.append('static const u32*const stills[]={'+','.join(f'st_{i}' for i in range(10))+'}; static const u16*const stillp[]={'+','.join(f'st_{i}_p' for i in range(10))+'};')
open('/home/claude/game/src/rooms.h','w').write('\n'.join(hdr)+'\n'); open('/home/claude/game/src/rooms.s','w').write('\n'.join(asm)+'\n'); print(round(tot/1048576,2),'MB of rooms and pictures')
