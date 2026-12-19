import sys, zlib, struct
d = open(sys.argv[1], 'rb').read(); h, d = d.split(b'\n', 1); w, t = map(int, h.split()[1:3])
raw = b''.join(b'\0' + d[y*w*3:(y+1)*w*3] for y in range(t))
c = lambda k, b: struct.pack('>I', len(b)) + k + b + struct.pack('>I', zlib.crc32(k + b))
open(sys.argv[2], 'wb').write(b'\x89PNG\r\n\x1a\n' + c(b'IHDR', struct.pack('>IIBBBBB', w, t, 8, 2, 0, 0, 0)) + c(b'IDAT', zlib.compress(raw)) + c(b'IEND', b''))
