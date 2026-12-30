import sys
b=open(sys.argv[1],'rb').read()
for r in range(12):
    o=b[0x100+r*16:0x110+r*16]
    if o[0] not in(1,2): break
    print('WIN ' if o[0]==2 else 'loss',f'{o[1]}:{o[2]:02} slowest line {o[3]} late frames {o[4]+o[5]*256} party hp {o[6]+o[7]*256} tonic {o[8]} salts {o[9]} debt {o[10]} boss {o[11]+o[12]*256} phase {o[13]}')
