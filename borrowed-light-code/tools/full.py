import sys
b=open(sys.argv[1],'rb').read(); s=b[0x1000:0x1800]
import struct
print('level',s[4],'step',s[5],'area',s[6],'party',s[7],'hours',struct.unpack('<H',s[10:12])[0],'debt',struct.unpack('<h',s[12:14])[0],'trust',[x-256 if x>127 else x for x in s[14:18]])
if b[0xD10]==0x55: o=b[0xD10:0xD20]; print('ENDING',['First Sunrise','Shared Light','One by One','Empty Morning','The Tenth Keeper'][o[1]],'level',o[2],'debt',o[3],'trust',[x-256 if x>127 else x for x in o[4:8]],'names',o[8],'minutes',round(((o[9]<<16)+(o[10]<<8))/3600,1),'late frames',o[11]*256+o[12],'gave',o[13],'hours',o[14]+o[15]*256,'late in rooms/pictures/land/fights',struct.unpack('<4H',b[0xD20:0xD28]))
if b[0xF00]==0xEE: print('GOT STUCK at area/step',list(b[0xF01:0xF07]))
if b[0xD10]==0x55: print("stack left",b[0xD2E]+b[0xD2F]*256)
n=b[0xE00]
if n not in(0,255): print('defeats',n,[(b[0xE01+i*2],b[0xE02+i*2]) for i in range(min(n,40))])
