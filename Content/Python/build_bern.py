"""Interactive, offline editor import. Run explicitly in a clean Seekerland session."""
import hashlib
import importlib.util
import json
from pathlib import Path
import tempfile

ROOT = Path(__file__).resolve().parents[2]
PIN = "3f60f92c0cf603e5ac670593f2b803a9d7472251d5d5c8153bb158a8cb8ad080"


def local_module(path):
    if path.resolve() != path or not path.is_file():
        raise RuntimeError("Expected an unmodified checkout at " + str(path))
    spec = importlib.util.spec_from_file_location("sl_" + path.stem, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def collect():
    source = ROOT / "Saved/BernInputs"
    if source.resolve() != source:
        raise ValueError("Use a local Saved/BernInputs folder.")
    if not source.is_dir():
        raise ValueError("Copy Bern_1009x505.r16 and build.json to Saved/BernInputs first.")
    world = local_module(ROOT / "Tools/prepare_world.py")
    relief = local_module(ROOT / "Tools/field_map.py")
    blob, report = world.prepare(source, flat=(source / "build.json").is_file())
    if report["sha256"] != PIN or hashlib.sha256(blob).hexdigest() != PIN:
        raise ValueError("Unexpected Bern cells")
    image, roofs = relief.render(blob)
    if roofs != 80999:
        raise ValueError("Phone map coverage mismatch")
    return {"preview.bin": bytes(blob), "field.png": image,
            "manifest.json": json.dumps(report, indent=2).encode("utf8")}


def publish(files):
    target = ROOT / "Content/Geo/Bern"
    if target.resolve() != target or target.is_symlink():
        raise ValueError("Invalid survey destination")
    if target.exists():
        for name, data in files.items():
            entry = target / name
            if entry.is_symlink() or not entry.is_file() or entry.read_bytes() != data:
                raise FileExistsError("Conflicting survey data. Review " + str(target))
        return
    target.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=target.parent) as temp:
        working = Path(temp) / "Bern"
        working.mkdir()
        for name, data in files.items():
            (working / name).write_bytes(data)
        if target.exists():
            raise FileExistsError("Concurrent survey creation")
        working.rename(target)


def run():
    from unreal import ScopedSlowTask, log
    bootstrap = local_module(ROOT / "Content/Python/bootstrap_bern.py")
    bootstrap.check_session()
    with ScopedSlowTask(3, "Bern wird vorbereitet") as task:
        task.make_dialog(True)
        task.enter_progress_frame(1, "Vermessung und Stadtplan prüfen")
        files = collect()
        if task.should_cancel():
            return
        task.enter_progress_frame(1, "Lokale Geländedaten bereitstellen")
        publish(files)
        if task.should_cancel():
            return
        task.enter_progress_frame(1, "Materialien und Level erstellen")
        bootstrap.generate()
    log("Bern ist bereit für den Test im Editor. Mit Play starten.")




def region_data(folder):
    """Offline LV95 crop. Each row starts on the west edge and runs east."""
    import array
    import zipfile
    survey = local_module(ROOT / 'Tools/survey_inputs.py')
    world = local_module(ROOT / 'Tools/prepare_world.py')
    pins = [
        '30287ec8783016fb5e7f56d6780da3f1ef014b932723fad989c8a77ca7608dc7',
        'a17d6b2e2493c2ef695d3da1d73135e691599d8b75717001008f64dd2f9a6db6',
        '6ff56c22f334a65e83f8e603d8510236098b515b22d6d110d9ea9d2fd5caf5c5',
        '8a652222e50a7fc50ad9e092e9616d788b2d5e1cdd7a0088ca8aeabb26f1cbdb',
        'c2a61a93326754bd50a90be6500a87a8b7bdbb8f6cbd7ea64d93f7ef246aedf1',
        survey.ARCHIVES[0][1],
        '54d6062ee1258aad4d63b27bce2a961fc67b07f17149db90de7d37ad6e57f03c',
        '1e407839d7e88d29031c85870d91f2b7445aa829a0838829157b3a760c9c95e8',
        survey.ARCHIVES[1][1]]
    heights = array.array('i', [0])*2250000
    for i, pin in enumerate(pins):
        tx,ty = 2599+i//3,1197+i%3
        path = folder / f'swissalti3d_2025_{tx}-{ty}_2_2056_5728.xyz.zip'
        world.read(path,pin)
        with zipfile.ZipFile(path) as archive:
            member, = [k for k in archive.namelist() if k.lower().endswith('.xyz')]
            with archive.open(member) as stream:
                if next(stream).split() != [b'X',b'Y',b'Z']:
                    raise ValueError('XYZ headers')
                for j,line in enumerate(stream):
                    x,y,z = line.split()
                    row,col = divmod(j,500)
                    if int(x) != tx*1000+1+2*col or int(y) != ty*1000+999-2*row:
                        raise ValueError(path.name)
                    heights[((1199-ty)*500+row)*1500+(tx-2599)*500+col] = round(float(z)*100)-50000
                if j != 249999:
                    raise ValueError('Incomplete height grid')
    path = folder / survey.CITY.rsplit('/',1)[1]
    world.read(path,survey.ARCHIVES[2][1])
    groups = json.loads(survey.city(path,(2599000,1197000,2602000,1200000)))
    blob,meta = world.prepare(ROOT/'Saved/BernInputs',True,flat=True,region=(groups,heights))
    if len(meta['groups']) != 576 or meta['sha256'] != '4cafb712efe7078e4956278cd9fc571c5602e06a55a8197b2847de1d69ab29df':
        raise ValueError('Unexpected Bern region '+meta['sha256'])
    return blob,meta,region_map(heights,groups,meta)


def region_map(heights,groups,meta):
    import math, struct, zlib
    # One map pixel represents a two-metre square. Paint actual surveyed roof triangles.
    roofs = bytearray(2250000)
    for ids in meta['groups'].values():
        for index in ids:
            for kind,*pts in groups[index]:
                if kind != 1:
                    continue
                a,b,c = [((1864+x)*.5,(272+z)*.5) for x,y,z in pts]
                y0,y1 = math.floor(min(a[1],b[1],c[1])),math.ceil(max(a[1],b[1],c[1]))
                for j in range(max(0,y0),min(1500,y1)):
                    s = j+.5
                    edges = [x+(u-x)*(s-y)/(v-y) for (x,y),(u,v) in ((a,b),(b,c),(c,a)) if min(y,v)<=s<max(y,v)]
                    if len(edges)==2:
                        for i in range(max(0,math.ceil(min(edges)-.5)),min(1500,math.ceil(max(edges)-.5))):
                            roofs[1500*j+i] = 1
    pixels = bytearray()
    palette = [bytes(col) for col in [(21,44,45),(26,52,51),(36,63,60),(47,77,70),(63,89,81)]]
    for j in range(1500):
        pixels.append(0)
        for i in range(1500):
            k = 1500*j+i
            h = heights[k]
            d = heights[k+1] if i<1499 else h
            b = heights[k+1500] if j<1499 else h
            if roofs[k]:
                pixels.extend((197,192,174))
            elif h<80 and abs(h-b)+abs(h-d)<15:
                pixels.extend((21,132,151))
            else:
                pixels.extend(palette[max(0,min(4,2+(h*2-d-b)//105))])
    def chunk(t,x):
        return struct.pack('>I',len(x))+t+x+struct.pack('>I',zlib.crc32(t+x))
    return (b'\x89PNG\r\n\x1a\n'+chunk(b'IHDR',struct.pack('>IIBBBBB',1500,1500,8,2,0,0,0))+
            chunk(b'IDAT',zlib.compress(pixels,6))+chunk(b'IEND',b''))



def install_crowns():
    # Only these nine official swissSURFACE3D (2023) + swissALTI3D (2025) tiles.
    # Crown centres are estimates, not surveyed stems. Exclude the roof mask,
    # flat bridge decks and discontinuities before local maximum suppression.
    import zipfile, zlib, struct, math, unreal
    dest = ROOT / 'Content/Geo/Bern'
    src = ROOT / 'Saved/BernInputs'
    if dest.resolve() != dest or (dest/'crowns.bin').exists():
        return
    raw = (dest/'region.png').read_bytes()
    if raw[37:41] != b'IDAT' or struct.unpack_from('>II',raw,16)!=(1500,1500):
        raise ValueError('Expected local region_map encoding')
    rgb = zlib.decompress(raw[41:41+struct.unpack_from('>I',raw,33)[0]])
    if len(rgb)!=4501*1500:
        raise ValueError('Region mask size')
    heights = bytearray(2250000)
    cover = bytearray(2250000)
    occupied = bytearray(2250000)
    for yy in range(1500):
        for xx in range(1500):
            if rgb[yy*4501+1+xx*3]==197:
                for r in range(max(0,yy-2),min(1500,yy+3)):
                    left,right=max(0,xx-2), min(1500,xx+3)
                    occupied[1500*r+left:1500*r+right]=bytes([1])*(right-left)
    def lines(arc, count):
        entry, = [m for m in arc.infolist() if m.filename.lower().endswith('.xyz')]
        if entry.file_size>count*44+100:
            raise ValueError('Unexpected grid')
        with arc.open(entry) as stream:
            if next(stream).decode('utf-8-sig').lower().split()!=['x','y','z']:
                raise ValueError(entry.filename)
            for line in stream:
                yield line
    for e in range(2599,2602):
        for n in range(1197,1200):
            dsm=src/f'swisssurface3d-raster_2023_{e}-{n}_0.5_2056_5728.xyz.zip'
            if not dsm.exists():
                dsm=Path.home()/'Downloads'/dsm.name
            if not dsm.is_file() or dsm.is_symlink():
                unreal.log_warning('Missing local swisstopo surface '+dsm.name)
                return
            dtm=src/f'swissalti3d_2025_{e}-{n}_2_2056_5728.xyz.zip'
            with zipfile.ZipFile(dsm) as surface,zipfile.ZipFile(dtm) as bare:
                unreal.log('SL_CROWNS '+dsm.name)
                samples=lines(surface,4000000)
                terrain=lines(bare,250000)
                for row in range(500):
                    peaks = [0.]*500
                    lows = [9999.]*500
                    for j in range(4):
                        for k in range(2000):
                            line=next(samples)
                            if k in (0,1999):
                                x,y,z=map(float,line.split())
                                if x!=e*1000+.25+.5*k or y!=n*1000+999.75-2*row-.5*j:
                                    raise ValueError('Unaligned DSM')
                            h=float(line.rsplit(None,1)[-1]); col=k//4
                            if h>peaks[col]: peaks[col]=h
                            if h<lows[col]: lows[col]=h
                    for col in range(500):
                        x,y,z=map(float,next(terrain).split())
                        if x!=e*1000+1+2*col or y!=n*1000+999-2*row:
                            raise ValueError('Unaligned DTM')
                        i=((1199-n)*500+row)*1500+(e-2599)*500+col
                        h=peaks[col]-z
                        if not occupied[i] and 2.2<h<38 and peaks[col]-lows[col]>.44:
                            heights[i]=round(h*5)
                if next(samples,None) or next(terrain,None):
                    raise ValueError('Oversized tile')
    trees=[]
    for i in sorted((i for i,v in enumerate(heights) if v),key=heights.__getitem__,reverse=True):
        y,x=divmod(i,1500)
        if not (4<=y<1496 and 4<=x<1496) or occupied[i]: continue
        h=heights[i]
        neighbours=sum(heights[i+j]>h*.4 for j in (-1501,-1500,-1499,-1,1,1499,1500,1501))
        if neighbours < (3 if h>33 else 5): continue
        xm,ym=2*x-2000,2*y-500
        if -615<xm<-530 and -104<ym<-26: continue
        if -56<xm<49 and -112<ym<-58: continue
        if -4<xm<31 and -56<ym<-39: continue
        if -32<xm<40 and abs(ym+.09*xm+21)<2.4: continue
        if -12<xm<38 and -53<ym<-20 and (abs(xm-14)<3.2 or abs(xm-33)<3.2): continue
        r=max(3,min(7,round(h*.052)))
        trees.append(struct.pack('<HHB',x,y,h))
        for dy in range(-r,r+1):
            for dx in range(-r,r+1):
                if not(0<=x+dx<1500 and 0<=y+dy<1500): continue
                d2=dx*dx+dy*dy
                if d2>r*r: continue
                q=i+dy*1500+dx
                if occupied[q]!=1:
                    occupied[q]=2
                    if not (-85<xm<48 and -120<ym<0):
                        cover[q]=max(cover[q],int(248*(1.-d2/(r*r))))
    if not 1500<len(trees)<120000: raise ValueError(len(trees))
    with (dest/'crowns.bin').open('xb') as f:
        f.write(b'SLC1'+struct.pack('<I',len(trees))+cover+b''.join(trees))
    unreal.log('SL_CROWNS_COMPLETE count='+str(len(trees)))

def install_region():
    import unreal
    dest = ROOT / 'Content/Geo/Bern'
    if dest.resolve()==dest and (dest/'region.bin').exists():
        install_crowns()
        return
    if dest.resolve()!=dest:
        return
    unreal.log('SL_REGION validating swisstopo tiles')
    folder = ROOT / 'Saved/BernInputs'
    blob,report,image = region_data(folder)
    for name,payload in [('region.png',image),('region.json',json.dumps(report).encode()),('region.bin',blob)]:
        target = dest/name
        if target.is_file() and target.read_bytes()==payload:
            continue
        with target.open('xb') as stream:
            stream.write(payload)
    unreal.log('SL_REGION verified buildings='+str(sum(map(len,report['groups'].values()))))

if __name__ == "__main__":
    run()
