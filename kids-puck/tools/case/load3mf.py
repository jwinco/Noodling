import re, sys, numpy as np
t = open(sys.argv[1]).read()
v = np.array(re.findall(r'<vertex x="([^"]+)" y="([^"]+)" z="([^"]+)"', t), float)
f = np.array(re.findall(r'<triangle v1="(\d+)" v2="(\d+)" v3="(\d+)"', t), int)
np.save(sys.argv[2] + '/v.npy', v); np.save(sys.argv[2] + '/f.npy', f)
print(len(v), len(f), v.min(0), v.max(0), v.max(0) - v.min(0))
tr = v[f]; vol = np.einsum('ij,ij->i', tr[:, 0], np.cross(tr[:, 1], tr[:, 2])).sum() / 6
print('volume cm3', vol / 1000)
m = re.search(r'<item[^>]*transform="([^"]+)"', t); print('transform', m.group(1) if m else None)
