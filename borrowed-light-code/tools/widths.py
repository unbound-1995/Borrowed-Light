import re
G=[[int(x) for x in g.split(',')] for g in re.findall(r'\{([0-9, ]+)\}',open('src/font.h').read())]
W=[]
for i,g in enumerate(G):
    a,b=0,5
    while a<4 and not g[a]: a+=1
    while b>a+1 and not g[b-1]: b-=1
    if i==0:a,b=0,3
    if 16<=i<26:a,b=0,5
    W.append(b-a+1)
w=lambda t:sum(W[ord(c)-32] for c in t)
S=r'"((?:[^"\\]|\\.)*)"'
def chk(name,pat,src,lim):
    for m in re.finditer(pat,src):
        t=m.group(1).replace('\\"','"').replace("\\'","'")
        if w(t)>lim: print(name,w(t),lim,t)
F={n:open(f'src/{n}.h').read() for n in('field','story','battle','menus','rpg','main')}
i=F['field'].index('barks[]={'); chk('bark',S,F['field'][i:F['field'].index('};',i)],212)
chk('goal',r'goalr?\('+S,F['story'],196); chk('banner',r'banner\('+S,F['battle'],216); chk('banner',r'blast\(\w+,'+S,F['battle'],216)
i=F['battle'].index('static void build('); chk('command note',S,F['battle'][i:F['battle'].index('static int mtype',i)],216)
i=F['rpg'].index('acts[]={'); a=F['rpg'][i:F['rpg'].index('};',i)]
for m in re.finditer(r'\{'+S+','+S+',(\w+)',a):
    if w(m[1])>50: print('act name',w(m[1]),m[1])
    if w(m[2])>216: print('act note',w(m[2]),m[2])
chk('ask',r'ask\('+S,F['story'],208); chk('opt',r'ask\("[^"]*",'+S,F['story'],200)
i=F['rpg'].index('trees[5]'); t=F['rpg'][i:F['rpg'].index('#include "sky.h"')]
for m in re.finditer(r'\{'+S+','+S,t):
    if w(m[1])>90: print('node',m[1])
    if w(m[2])>430: print('node text',w(m[2]),m[2])
i=F['rpg'].index('gears[]={'); 
for m in re.finditer(r'\{'+S+r',G.*?,"((?:[^"\\]|\\.)*)"\}',F['rpg'][i:]):
    if w(m[1])>86: print('gear',w(m[1]),m[1])
    if w(m[2])>216: print('gear text',m[2])
i=F['menus'].index('ds[16]={')
for m in re.finditer(S,F['menus'][i:F['menus'].index('};',i)]):
    if w(m[1])>430: print('setting',w(m[1]),m[1])
