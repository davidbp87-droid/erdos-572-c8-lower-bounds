import random,sys
n=int(sys.argv[1]); seed=int(sys.argv[2]); restarts=int(sys.argv[3])
rng=random.Random(seed)
edges=[(i,j) for i in range(n) for j in range(i+1,n)]
def creates_c8(adj,i,j):
    # path of length 7 from i to j not using direct edge
    stack=[(i,[i])]
    while stack:
        v,path=stack.pop()
        if len(path)==8:
            if v==j: return True
            continue
        if len(path)==7:
            if j in adj[v] and v!=i: return True
            continue
        for w in adj[v]:
            if w not in path and w!=j:
                stack.append((w,path+[w]))
    return False
best=set()
for r in range(restarts):
    adj=[set() for _ in range(n)]; E=set()
    order=edges[:]; rng.shuffle(order)
    if r%3==0: # bias clique first
        order=sorted(order,key=lambda e:(max(e)>=7, rng.random()))
    for i,j in order:
        if not creates_c8(adj,i,j):
            adj[i].add(j);adj[j].add(i);E.add((i,j))
    # 1-2 swaps
    for _ in range(30):
        improved=False
        non=[e for e in edges if e not in E]
        rng.shuffle(non)
        for e in list(E):
            i,j=e; adj[i].discard(j);adj[j].discard(i);E.discard(e)
            added=[]
            for a,b in non:
                if (a,b) in E or (a,b)==e: continue
                if not creates_c8(adj,a,b):
                    adj[a].add(b);adj[b].add(a);added.append((a,b))
                    if len(added)==2: break
            if len(added)==2:
                E.update(added); improved=True; break
            for a,b in added: adj[a].discard(b);adj[b].discard(a)
            adj[i].add(j);adj[j].add(i);E.add(e)
        if not improved: break
    if len(E)>len(best):
        best=set(E); print(r,len(best),sorted(best),flush=True)
print("BEST",n,len(best))
