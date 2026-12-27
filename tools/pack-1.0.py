"""Package the verified SUNSTREAK 0.5.1 payload for 1.0.1 without deploying.

Run it from the v1.0.1 tag. Later releases have their own script."""
from hashlib import sha256
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED

root = Path(__file__).resolve().parents[1]
port = Path(sys.argv[1]).resolve()
work = port.parent / 'work'
version = '1.0.1'
out = root / 'dist' / version

def check(ok, name):
    if not ok:
        raise SystemExit(f'Validation failed: {name}')

def digest(data):
    return sha256(data).hexdigest()

def manifest(tag):
    rows = (port / 'checksums' / (tag + '.sha256')).read_text().splitlines()
    result = {row[66:]: row[:64] for row in rows}
    check(len(rows) == len(result) == 20, tag)
    return result

old, new = manifest('0.5.1'), manifest(version)
check(old.keys() == new.keys(), 'file list')
check({k for k in old if old[k] != new[k]} ==
      {'pinedra/sunstreak/VERSION', 'pinedra/sunstreak-hd/VERSION'}, 'version only')
stamp = (root / 'VERSION').read_bytes()
check(stamp == (port / 'VERSION').read_bytes() == b'1.0.1\n', 'VERSION')
out.parent.mkdir(exist_ok=True)
with tempfile.TemporaryDirectory(dir=out.parent) as tmp:
    temp = Path(tmp)
    shutil.copytree(root / 'src', temp / 'src')
    shutil.copy(root / 'build.mjs', temp)
    subprocess.run(['node', 'build.mjs'], cwd=temp, check=True)
    check((temp/'index.html').read_bytes() == (root/'index.html').read_bytes(), 'web build')
    for folder, files in [('game', [
        ('index.html', 'sunstreak.html', '6445c26c90b4802acf1c1a10bb6a6d1953a2bb883224e8c12593d2c3e9a84d5d'),
        ('gba/sunstreak.gba', 'sunstreak.gba', '9e800e4fb60555c64a77a115883a1e1d61a86179c037f1e4b4670450e4e0acee')
    ]), ('pinedra', [])]:
        dest = temp / 'artifacts' / folder
        dest.mkdir(parents=True)
        for src, name, expected in files:
            data = (root / src).read_bytes()
            check(digest(data) == expected, src)
            (dest / name).write_bytes(data)
        if folder == 'pinedra':
            for suffix, label in [('', 'SD'), ('-hd', 'HD')]:
                card = work / ('sunstreak-card' + suffix)
                names = [name for name in old if (card / name).is_file()]
                check(len(names) == 10, card)
                archive = dest / f'SUNSTREAK-{version}-MiSTer-{label}.zip'
                with ZipFile(archive, 'w') as z:
                    for name in sorted(names):
                        check(not Path(name).is_absolute() and '..' not in Path(name).parts, name)
                        data = (card / name).read_bytes()
                        check(digest(data) in (old[name], new[name]), name)
                        if name.endswith('/VERSION'):
                            data = stamp
                        info = ZipInfo(name)
                        info.create_system = 3
                        info.external_attr = (0o100755 if Path(name).name in ('sunstreak','run.sh') else 0o100644) << 16
                        z.writestr(info, data, compress_type=ZIP_DEFLATED)
                with ZipFile(archive) as z:
                    check(sorted(z.namelist()) == sorted(names), archive)
                    for name in names:
                        check(digest(z.read(name)) == new[name], name)
            shutil.copy(port / 'checksums' / '1.0.1.sha256', dest)
        sums = ''.join(f'{digest(f.read_bytes())}  {f.name}\n' for f in sorted(dest.iterdir()))
        (dest / 'SHA256SUMS').write_text(sums)
    if out.exists():
        def inventory(path):
            return {p.relative_to(path): digest(p.read_bytes()) for p in path.rglob('*') if p.is_file()}
        check(inventory(out) == inventory(temp/'artifacts'), 'existing distribution differs')
    else:
        (temp / 'artifacts').rename(out)
print(out)
