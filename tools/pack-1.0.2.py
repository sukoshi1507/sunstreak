"""Prepare the SUNSTREAK 1.0.2 browser and GBA downloads without publishing."""
from hashlib import sha256
from pathlib import Path
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED
import subprocess

root = Path(__file__).resolve().parents[1]
version = '1.0.2'
ROM = '9e800e4fb60555c64a77a115883a1e1d61a86179c037f1e4b4670450e4e0acee'

def check(ok, name):
    if not ok:
        raise SystemExit(f'Validation failed: {name}')

def game(page):
    return page[page.index(b'<style>'):]

page = (root / 'index.html').read_bytes()
rom = (root / 'gba/sunstreak.gba').read_bytes()
previous = subprocess.run(['git', 'show', 'v1.0.1:index.html'], cwd=root,
                          check=True, capture_output=True).stdout
check((root / 'VERSION').read_text() == version + '\n', 'VERSION')
check(game(page) == game(previous), 'game code differs from 1.0.1')
check(sha256(rom).hexdigest() == ROM, 'GBA ROM')

def write(folder, files):
    folder.mkdir(parents=True)
    for name, data in files.items():
        (folder / name).write_bytes(data)
    (folder / 'SHA256SUMS').write_text(''.join(
        f'{sha256(files[n]).hexdigest()}  {n}\n' for n in sorted(files)))

out = root / 'dist' / version
check(not out.exists(), f'{out} already exists')
files = {'sunstreak.html': page, 'sunstreak.gba': rom}
write(out / 'game', files)
archive = out / 'web.tmp'
with ZipFile(archive, 'w') as z:
    info = ZipInfo('index.html')
    info.create_system = 3
    info.external_attr = 0o100644 << 16
    z.writestr(info, page, compress_type=ZIP_DEFLATED)
files[f'SUNSTREAK-{version}-web.zip'] = archive.read_bytes()
archive.unlink()
files['guide-sunstreak.html'] = (root / 'guide-sunstreak.html').read_bytes()
write(out / 'itch', files)
print(out)
