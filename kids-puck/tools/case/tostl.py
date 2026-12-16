import sys, numpy as np, struct
d = sys.argv[1]; v = np.load(d + '/v.npy'); f = np.load(d + '/f.npy')
tr = v[f].astype(np.float32); n = np.cross(tr[:, 1] - tr[:, 0], tr[:, 2] - tr[:, 0]); n /= np.linalg.norm(n, axis=1)[:, None] + 1e-12
with open(sys.argv[2], 'wb') as o:
    o.write(b'\0' * 80 + struct.pack('<I', len(tr)))
    for nn, t in zip(n.astype(np.float32), tr): o.write(nn.tobytes() + t.tobytes() + b'\0\0')
