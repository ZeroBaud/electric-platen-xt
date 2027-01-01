"""Runs the real EP.EXE on an emulated 8086 (DOSBox-X) and compares what it does with the build for Linux.

Both get the same keys. Saved documents, printed text and PDF files must be the same, byte for byte. After menus and boxes were
opened and closed, the screen must be the same as without them. Speed isn't checked here: the emulated PC is faster than an XT.
Usage: tests/dos_check.py [WORD ...]   (only the checks whose name holds one of the words)"""
import os, pty, select, shutil, struct, subprocess, sys, tempfile, termios, fcntl, time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

MEMORY = '392'  # In KB: the 384 that the program must do with, and 8 for KEYS.COM. The variable KB gives another size.
ROOT = Path(__file__).resolve().parent.parent
CTRL, ALT = 0x1d, 0x38
CODES = dict(zip('qwertyuiopasdfghjklzxcvbnm', [*range(0x10, 0x1a), *range(0x1e, 0x27), *range(0x2c, 0x33)]))
CODES.update({' ': 0x39, '\r': 0x1c, '\x1b': 0x01, '\t': 0x0f, '\b': 0x0e, 'Shift': 0x2a, 'F7': 0x41})
CODES.update(zip('1234567890', range(2, 12)))
SECOND = 100


def key(letter, held=0, wait=60, only=None):
    """One key: the letter, Ctrl or Alt held with it, how long DOS may work on it, and the only system that gets it."""
    return letter, held, wait, only


def typed(text):
    return [key(letter, wait=25) for letter in text]


START = [key('Shift', wait=8 * SECOND, only='dos')]  # Does nothing; the pages are counted meanwhile.
EDIT = typed('hello there\r') + [key('z', CTRL, 200), key('y', CTRL, 200)] + typed('ab\b\b')
LOOKS = [key('a', CTRL, 400), key('b', CTRL, 12 * SECOND)]
SAVE = [key('s', CTRL, 60 * SECOND)]
PRINT = [key('f', ALT, 100), key('p', wait=200), key('\r', wait=200)]
PDF = [key('f', ALT, 100), key('d', wait=200), key('\r', wait=300), key('\r', wait=250 * SECOND, only='dos')]
MENUS = []
for menu, item in ('o', 'c'), ('o', 'p'), ('f', 'o'), ('e', 's'), ('v', 'e'), ('f', 'p'):  # Character, Paragraph, Open, Find, Preferences, Print
    MENUS += [key(menu, ALT, 150), key(item, wait=250), key('\x1b', wait=200)]
for menu in 'fevioh':
    MENUS += [key(menu, ALT, 120), key('\x1b', wait=120)]

# Name, document, keys, the file to compare, and whether a printer is at LPT1.
FILES = []
for name in 'HANDBOOK NEWSLET TERMPAPR INVOICE CHARACTR RECIPES'.split():
    FILES.append(('save ' + name, name + '.DOC', START + EDIT + SAVE, name + '.DOC', False))
for name in 'NEWSLET CHARACTR'.split():
    FILES.append(('bold ' + name, name + '.DOC', START + LOOKS + SAVE, name + '.DOC', False))
for name in 'TERMPAPR INVOICE NEWSLET'.split():
    FILES.append(('print ' + name, name + '.DOC', START + PRINT + [key('\r', wait=150 * SECOND)], name + '.PRN', False))
FILES.append(('port INVOICE', 'INVOICE.DOC', START + PRINT + [key('\x1b', wait=60 * SECOND, only='dos'), key('\r', only='linux')], 'INVOICE.PRN', True))
for name in 'TERMPAPR STYLES'.split():
    FILES.append(('pdf ' + name, name + '.DOC', START + PDF, name + '.PDF', False))
for name in 'LETTER HANDBOOK'.split():  # The suggestions stop when a key waits, so DOS gets time for them. Esc leaves the next word alone.
    FILES.append(('spell ' + name, name + '.DOC', START + typed('teh ') + [key('a', CTRL, 400), key('F7', wait=40 * SECOND), key('\r', wait=40 * SECOND), key('\x1b', wait=200)] + SAVE,
                  name + '.DOC', False))
SCREENS = ['HANDBOOK.DOC', 'NEWSLET.DOC', 'LETTER.DOC']


def prepare(folder, document):
    """Copies a document and the pictures and style sheets that the examples use."""
    folder.mkdir(parents=True)
    for path in (ROOT / 'demos').iterdir():
        if path.suffix in ('.STY', '.SCR') or path.name == document:
            shutil.copy(path, folder)


def run_dos(folder, document, keys, has_printer=False):
    """Types the keys in EP.EXE. Returns the last screen, or None if it didn't get that far."""
    drive = folder / 'c'
    prepare(drive, document)
    (folder / 'home').mkdir()
    shutil.copy(os.environ.get('EXE', ROOT / 'build/bin/dos/EP.EXE'), drive / 'EP.EXE')  # EXE: another build to try.
    shutil.copy(WORK / 'KEYS.COM', drive)
    (drive / 'PRINTERS').mkdir()
    for path in (ROOT / 'build/bin/dos/printers').iterdir():
        shutil.copy(path, drive / 'PRINTERS' / path.name.upper())
    (drive / 'WORDS').mkdir()
    shutil.copy(ROOT / 'build/bin/dos/words/american.lex', drive / 'WORDS/AMERICAN.LEX')
    keys = [each for each in keys if each[3] != 'linux']
    (drive / 'KEYS.BIN').write_bytes(b''.join(struct.pack('<BBH', held, CODES[letter], wait) for letter, held, wait, _ in keys))
    port = f'file file:{folder}/LPT1.PRN timeout:2000' if has_printer else 'disabled'
    settings = folder / 'run.conf'
    settings.write_text(f'''[dosbox]
memsize=0
memsizekb={os.environ.get('KB', MEMORY)}
machine=cga
[cpu]
core=normal
cputype=8086
fpu=false
cycles=fixed 3000
turbo=true
stop turbo on key=false
[parallel]
parallel1={port}
[serial]
serial1=disabled
serial2=disabled
[dos]
ver=6.22
lfn=false
xms=false
ems=false
umb=false
[autoexec]
mount c {drive}
c:
KEYS 05 05
EP {document}
''')
    process = subprocess.Popen(['dosbox-x', '-conf', settings, '-nogui', '-nomenu', '-fastlaunch'], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
                               env=dict(os.environ, HOME=str(folder / 'home'), SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy'))
    result, size, end = drive / 'TIMES.BIN', 4 * len(keys) + 4000, time.time() + 240
    while time.time() < end and process.poll() is None and not (result.exists() and result.stat().st_size == size):
        time.sleep(.2)
    process.kill()
    process.wait()
    if not result.exists() or result.stat().st_size != size:
        return None
    return result.read_bytes()[-4000:]


def run_linux(folder, document, keys, file):
    """Types the keys in the build for Linux, each when the screen has come to rest, and waits for the file."""
    prepare(folder / 'work', document)
    before = (folder / 'work' / file).read_bytes() if (folder / 'work' / file).exists() else None
    child, terminal = pty.fork()
    if not child:
        os.chdir(folder / 'work')
        os.environ.update(HOME=str(folder), TERM='xterm', LANG='C.UTF-8')
        os.environ.pop('XDG_CONFIG_HOME', None)
        os.execv(ROOT / 'build/bin/linux/ep', [str(ROOT / 'build/bin/linux/ep'), document])  # It finds its printers by this name.
    fcntl.ioctl(terminal, termios.TIOCSWINSZ, struct.pack('HHHH', 25, 80, 0, 0))

    def rest(quiet):
        while select.select([terminal], [], [], quiet)[0]:
            try:
                os.read(terminal, 65536)
            except OSError:
                return
    select.select([terminal], [], [], 20)  # Before the first output, the terminal would take Ctrl+S for itself.
    rest(1)
    for letter, held, _, only in keys:
        if only == 'dos':
            continue
        code = b'\x1b[18~' if letter == 'F7' else bytes([ord(letter) & 31]) if held == CTRL else b'\x1b' + letter.encode() if held == ALT else letter.encode()
        os.write(terminal, b'\x7f' if letter == '\b' else code)
        rest(.6 if letter == '\x1b' else .25)
    path, end, last = folder / 'work' / file, time.time() + 30, None
    while time.time() < end:
        now = path.read_bytes() if path.exists() else None
        if now and now != before and now == last:
            break
        last = now
        rest(.3)
    os.kill(child, 9)
    os.waitpid(child, 0)
    os.close(terminal)
    return last if last != before else None


def show(screen):
    text = screen[::2].decode('cp437')
    return '\n'.join('    |' + text[row * 80:row * 80 + 80].rstrip() for row in range(25))


def check_file(job):
    name, document, keys, file, has_printer = job
    folder = WORK / name.replace(' ', '-')
    wanted = run_linux(folder / 'linux', document, keys, file)
    if wanted is None:
        return name, 'the build for Linux wrote no file'
    screen = run_dos(folder / 'dos', document, keys, has_printer)
    if screen is None:
        return name, 'EP.EXE stopped, or took too long'
    if has_printer:
        found = [path for path in (folder / 'dos').iterdir() if path.name.upper().startswith('LPT1')]
    else:
        found = [path for path in (folder / 'dos/c').iterdir() if path.name.upper() == file]
    if not found:
        return name, 'EP.EXE wrote no file\n' + show(screen)
    got = found[0].read_bytes()
    if got != wanted:
        place = next((n for n, (a, b) in enumerate(zip(got, wanted)) if a != b), min(len(got), len(wanted)))
        return name, f'differs from byte {place} on: {len(got)} bytes, on Linux {len(wanted)}\n    {got[place:place + 40]}\n    {wanted[place:place + 40]}\n' + show(screen)
    return name, None


def check_screen(document):
    name = 'menus ' + document[:-4]
    folder = WORK / name.replace(' ', '-')
    plain = run_dos(folder / 'plain', document, START)
    after = run_dos(folder / 'menus', document, START + MENUS)
    if plain is None or after is None:
        return name, 'EP.EXE stopped, or took too long'
    if plain != after:
        return name, f'{sum(plain[n:n + 2] != after[n:n + 2] for n in range(0, 4000, 2))} places on the screen are wrong\n' + show(plain) + '\n' + show(after)
    return name, None


def main():
    global WORK
    words, began, failed = sys.argv[1:], time.time(), 0
    with tempfile.TemporaryDirectory(prefix='ep-dos-') as work:
        WORK = Path(work)
        subprocess.run(['as', '--32', '-o', WORK / 'keys.o', ROOT / 'tests/dos_keys.s'], check=True)
        subprocess.run(['ld', '-m', 'elf_i386', '-Ttext', '0x100', '--oformat', 'binary', '-o', WORK / 'KEYS.COM', WORK / 'keys.o'], check=True)
        jobs = [(check_file, job, job[0]) for job in FILES] + [(check_screen, document, 'menus ' + document) for document in SCREENS]
        jobs = [job for job in jobs if not words or any(word in job[2] for word in words)]
        with ThreadPoolExecutor(int(os.environ.get('JOBS', '5'))) as pool:
            for name, problem in pool.map(lambda job: job[0](job[1]), jobs):
                print(('FAILED ' if problem else 'ok     ') + name + (': ' + problem if problem else ''), flush=True)
                failed += bool(problem)
    print(f'{len(jobs)} checks on DOS; {time.time() - began:.0f} seconds; {f"{failed} failed" if failed else "passed"}.')
    return failed > 0


sys.exit(main())
