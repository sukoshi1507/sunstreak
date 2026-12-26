# pads the ROM and writes the header checksum
import sys
b=bytearray(open(sys.argv[1],'rb').read()); b[0xBD]=(-(0x19+sum(b[0xA0:0xBD])))&255
while len(b)%4: b.append(0)
open(sys.argv[2],'wb').write(b); print(sys.argv[2],round(len(b)/1048576,2),'MB')
