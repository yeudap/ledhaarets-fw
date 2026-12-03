r"""
prefs_write_test.py — tests the preference write entry point of each model on the PC (stage 2b.1).

Compiles a model's real registry code (<src>/Preferences/*.cpp, as tools/prefs_contract.py does) with
tools/prefs_write_test/main.cpp, against the host stubs of tools/prefs_contract/stub, runs it, and
checks every write case. The firmware sources are only read, never changed. Needs the 2b.2 registry
(UserPreferences::write / writeBytes, UserPref<T>::decode since 2b.1; registerAction, registerApplier,
writeAndApply / writeBytesAndApply since 2b.2); does not compile against older trees.

What is tested (main.cpp, one line per case: PASS / FAIL, result, value after the write, NVS puts):
    * writing the value already in RAM (every default, through toBytes -> writeBytes) returns
      UNCHANGED and saves nothing (owner's decision 2 of the 2b plan);
    * the six registered checks at their boundaries: shita < numOfShitot, ofek < numOfOfeks, the four
      zeet keys <= numOfZeetCochavin with 0 accepted (P8); the typed entry write<T> as well;
    * a preference without a check accepts any value of its type (as before 2b.1, P1);
    * short lengths per type (BAD_BYTES), negative I8 / I16, double, String with and without \0, a
      String cut at \0, a 70-byte String, a text slot;
    * a change saves exactly once, with the new value; a rejected or bad write leaves the value and NVS;
    * (2b.2) write / writeBytes never derive or apply; writeBytesAndApply / writeAndApply run the
      registered derivation and then the applier, with the registered classes, the derivation's feedback
      and the origin: on a change, or always for ofek and shita; never on a rejected or bad write; the
      derivation runs before the applier; a key without an action does not call the applier.

The checks, the derivations and the applier live in DB/Place.cpp, DB/Shita.cpp and Logic.cpp, which
cannot be compiled on the host. main.cpp has copies of the checks and recording stubs of the
derivations and of the applier. This script first verifies in the model's source that the check bodies,
the derivation bodies and the registrations are exactly the expected code, that main.cpp calls
registerPlacePrefs() and registerShitaPrefs() before initBluetooth() and bl.servicePrefFeedback() first
in loop(), that Logic::init registers Logic::applyPrefs, and that handlePref writes through
writeBytesAndApply(..., PO_BLE) with no getIndex() == left, and passes the model's bounds to the build:
numOfOfeks = the number of entries in places[] (DB/Place.cpp; initPlace sets it the same way),
numOfShitot and numOfZeetCochavin from DB/Shita.h.

Since Sync 8 (production 7.11, the place model):
    * the table: every city of places[] (DB/Place.cpp) holds values within the range of the preference
      it is written to (writeCityToFields): textPlace (the name, in bytes), nz_hul and homa from their
      PR_MIN_MAX range in Preferences/DataPrefs.cpp; for the PR_OPEN ones a fixed domain (DOMAINS below);
      height, timezone and nerot are whole numbers; the last index is within the range of ofek;
    * the source: initPlace builds place from places[0] with the tables of places[ofek]; setup runs
      migratePlaceFields() before initPlace(); the two coordinate editors write the default textPlace before
      ofek = 0; the bodies of writeCityToFields, migratePlaceFields and ofekDerive equal the copies in
      main.cpp, which run on the model's cities (place_table.h, generated here from places[]):
      every city fills the 8 place fields, a second write saves nothing, the derivation writes hul = nz_hul
      for a city and for ofek 0, and the conversion runs once, saves forceWrite last and is safe to repeat.

Usage (Python 3.8+, no packages needed; run from the repo root, Git Bash):

    python -I tools/prefs_write_test.py [<model> ...] [--cxx auto|msvc|g++]

    <model>   JC6416, JC4020 or JC6432 (all three if none given)
    --cxx     as in prefs_contract.py

Exit code 1 if any check or case fails, 2 on a tool error. Builds in a temporary folder outside the
repo. Writes nothing in the repo. No bytecode is written.
"""
import os
import re
import shutil
import subprocess
import sys
import tempfile

sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import prefs_contract as pc  # noqa: E402  (same folder; ToolError, source_files, find_vcvars)

REPO = pc.REPO
TOOL_DIR = os.path.join(HERE, 'prefs_write_test')
STUB_DIR = pc.STUB_DIR
FORMAT_DIR = pc.TOOL_DIR
ToolError = pc.ToolError


def read(path):
    with open(path, encoding='utf-8', errors='replace') as f:
        return f.read()


def ws(s):
    """Whitespace-insensitive regex for a code fragment."""
    return r'\s*'.join(re.escape(t) for t in s.split())


def model_bounds(src):
    """numOfOfeks, numOfShitot, numOfZeetCochavin of the model, from its sources."""
    place = read(os.path.join(src, 'DB', 'Place.cpp'))
    m = re.search(r'^Place places\[\] = \{(.*?)^\};', place, re.S | re.M)
    if not m:
        raise ToolError('places[] not found in DB/Place.cpp')
    body = re.sub(r'//[^\n]*', '', m.group(1))
    ofeks = len(re.findall(r'\bPlace\s*\(', body))
    shita_h = read(os.path.join(src, 'DB', 'Shita.h'))
    vals = {}
    for name in ('numOfShitot', 'numOfZeetCochavin'):
        m = re.search(r'const int %s = (\d+);' % name, shita_h)
        if not m:
            raise ToolError('%s not found in DB/Shita.h' % name)
        vals[name] = int(m.group(1))
    return ofeks, vals['numOfShitot'], vals['numOfZeetCochavin']


def split_args(s):
    """The top-level arguments of a call, split at commas outside string literals."""
    out, cur, quote = [], '', False
    for ch in s:
        if ch == '"':
            quote = not quote
        if ch == ',' and not quote:
            out.append(cur.strip())
            cur = ''
        else:
            cur += ch
    out.append(cur.strip())
    return out


def place_entries(src):
    """The entries of places[] (DB/Place.cpp), in order: None for Place(), else its arguments as written."""
    place = read(os.path.join(src, 'DB', 'Place.cpp'))
    m = re.search(r'^Place places\[\] = \{(.*?)^\};', place, re.S | re.M)
    if not m:
        raise ToolError('places[] not found in DB/Place.cpp')
    body = re.sub(r'//[^\n]*', '', m.group(1))
    return [split_args(a) if a.strip() else None for a in re.findall(r'\bPlace\s*\(([^()]*)\)', body)]


def place_table_h(entries):
    """place_table.h for main.cpp: the first eight arguments of every entry (the tables left out)."""
    lines = ['// generated by prefs_write_test.py from places[] of the model; not part of the firmware',
             'Place places[] = {']
    for e in entries:
        lines.append('    Place(),' if e is None else '    Place(%s),' % ', '.join(e[:8]))
    lines.append('};')
    return '\n'.join(lines) + '\n'


# The domain of a preference whose range is PR_OPEN, for the values that writeCityToFields writes into it.
DOMAINS = {
    'nz_lat': (-90, 90),        # geographic
    'nz_long': (-180, 180),     # geographic
    'timezone': (-12, 14),      # the comment of timezoneDef in DataPrefs.cpp
    'nz_height': (-500, 5000),  # owner's decision (3.12.2026); the menu editor still has -200..990 (P3)
    'nerot': (0, 120),          # owner's decision (3.12.2026); the menu editor still has 0..60 (P3)
}


def pref_range(dataprefs, key):
    """(lo, hi) of a PR_MIN_MAX entry in DataPrefs.cpp, else None (PR_OPEN)."""
    m = re.search(r'PrefDef<[^>]+>\s+%sDef\(([^;]*)\);' % key, dataprefs)
    if not m:
        raise ToolError('%sDef not found in Preferences/DataPrefs.cpp' % key)
    r = re.search(r'PR_MIN_MAX\s*,\s*(-?\d+)\s*,\s*(-?\d+)', m.group(1))
    return (int(r.group(1)), int(r.group(2))) if r else None


def table_checks(src, entries):
    """Every city's values within the range of the preference they are written to. Returns error lines."""
    dp = read(os.path.join(src, 'Preferences', 'DataPrefs.cpp'))
    rng = {k: pref_range(dp, k) for k in ('textPlace', 'ofek', 'nz_hul', 'homa', 'nz_lat', 'nz_long',
                                          'timezone', 'nz_height', 'nerot')}
    for k, v in DOMAINS.items():
        rng[k] = rng[k] or v
    errors = []
    if entries[0] is not None:
        errors.append('places[0] is not Place()')
    if not rng['ofek'][0] <= len(entries) - 1 <= rng['ofek'][1]:
        errors.append('the last index %d is outside the range of ofek %s' % (len(entries) - 1, rng['ofek']))

    def num(tok):
        return float(tok)
    for i, e in enumerate(entries[1:], 1):
        if e is None or len(e) != 11:
            errors.append('city %d: expected 11 arguments' % i)
            continue
        name, lat, lon, tz, h, ner, homa, hul = e[:8]
        where = 'city %d (%s)' % (i, name)
        if not (name.startswith('"') and name.endswith('"')):
            errors.append('%s: the name is not a string literal' % where)
        elif not rng['textPlace'][0] <= len(name[1:-1].encode('latin-1')) <= rng['textPlace'][1]:
            errors.append('%s: name length %d outside textPlace %s' % (where, len(name) - 2, rng['textPlace']))
        for key, tok, whole in (('nz_lat', lat, False), ('nz_long', lon, False), ('timezone', tz, True),
                                ('nz_height', h, True), ('nerot', ner, True)):
            try:
                v = num(tok)
            except ValueError:
                errors.append('%s: %s is not a number: %s' % (where, key, tok))
                continue
            if whole and v != int(v):
                errors.append('%s: %s %s is not whole' % (where, key, tok))
            if not rng[key][0] <= v <= rng[key][1]:
                errors.append('%s: %s %s outside %s' % (where, key, tok, rng[key]))
        for key, tok in (('homa', homa), ('nz_hul', hul)):
            if tok not in ('true', 'false'):
                errors.append('%s: %s is not true / false: %s' % (where, key, tok))
            elif not rng[key][0] <= (tok == 'true') <= rng[key][1]:
                errors.append('%s: %s outside %s' % (where, key, rng[key]))
    return errors


def function_body(text, name):
    """The body of a function definition (comments removed, whitespace normalized), or None."""
    m = re.search(r'\b%s\s*\([^()]*\)\s*\{' % name, text)
    if not m:
        return None
    i, depth = m.end() - 1, 0
    for j in range(i, len(text)):
        if text[j] == '{':
            depth += 1
        elif text[j] == '}':
            depth -= 1
            if depth == 0:
                return ' '.join(text[i + 1:j].split())
    return None


def source_checks(src):
    """The registered checks in the model's source equal the copies in main.cpp. Returns error lines."""
    def code(rel):
        # comments removed, so that the checks compare code only
        return re.sub(r'//[^\n]*', '', read(os.path.join(src, *rel.split('/'))))
    place, shita, main = code('DB/Place.cpp'), code('DB/Shita.cpp'), code('main.cpp')
    logic, core = code('Logic.cpp'), code('BLE/CoreService.cpp')
    ofek_state = code('States/OfekState.cpp')
    tool_main = re.sub(r'//[^\n]*', '', read(os.path.join(TOOL_DIR, 'main.cpp')))
    want = [
        # 2b.1: the checks
        ('DB/Place.cpp', place, 'static bool ofekInRange(const uint8_t &value) { return value < numOfOfeks; }'),
        ('DB/Shita.cpp', shita, 'static bool shitaInRange(const uint8_t &value) { return value < numOfShitot; }'),
        ('DB/Shita.cpp', shita, 'static bool zeetInRange(const uint8_t &value) '
                                '{ return value <= numOfZeetCochavin; }'),
        # 2b.1 + 2b.2: the registrations (checks, then the action), as registerChecks / registerActions
        ('DB/Place.cpp', place, 'void registerPlacePrefs() { '
                                'UserPreferences::registerCheck(dataPrefs.place.ofek, ofekInRange); '
                                'UserPreferences::registerAction(dataPrefs.place.ofek, ofekDerive, '
                                'PA_PLACE | PA_CONFIG | PA_DAY, true); }'),
        ('DB/Shita.cpp', shita, 'void registerShitaPrefs() { '
                                'UserPreferences::registerCheck(dataPrefs.zmanim.shita, shitaInRange); '
                                'UserPreferences::registerAction(dataPrefs.zmanim.shita, shitaDerive, '
                                'PA_CONFIG | PA_DAY, true); '
                                'UserPreferences::registerCheck(dataPrefs.zmanim.zeetCochavim, zeetInRange); '
                                'UserPreferences::registerCheck(dataPrefs.zmanim.rabenuTam, zeetInRange); '
                                'UserPreferences::registerCheck(dataPrefs.zmanim.zeetShabat, zeetInRange); '
                                'UserPreferences::registerCheck(dataPrefs.zmanim.zeetZom, zeetInRange); }'),
        # 2b.2: the real derivation of shita (its stub in main.cpp only records the call); ofekDerive: below
        ('DB/Shita.cpp', shita, 'static PrefFeedback shitaDerive() { '
                                'shitot[dataPrefs.zmanim.shita]->setDefault(); return PF_ZMANIM; }'),
        # Sync 8 (production 7.11): place is built from the fields, with the tables of the city ofek
        ('DB/Place.cpp', place, 'if (idx != 0) { places[0].orHachaim = places[idx].orHachaim; '
                                'places[0].kiseRahamim = places[idx].kiseRahamim; '
                                'places[0].luchotChai = places[idx].luchotChai; } place = &places[0];'),
        ('DB/Place.cpp', place, 'static PrefFeedback ofekDerive()'),
        # setup and loop; the conversion runs before initPlace (Sync 8)
        ('main.cpp', main, 'validate_time(); migratePlaceFields(); initPlace(); bl.init();'),
        ('main.cpp', main, 'registerPlacePrefs(); registerShitaPrefs(); '
                           'if(systemPrefs.bt == 1) initBluetooth();'),
        ('main.cpp', main, 'void loop() { bl.servicePrefFeedback(); currentState->stateLoop();'),
        ('Logic.cpp', logic, 'void Logic::init() { configStates(); initStates(); '
                             'UserPreferences::registerApplier(Logic::applyPrefs); }'),
        # BLE: one entry, origin BLE
        ('BLE/CoreService.cpp', core, 'userPreferences.writeBytesAndApply(*pref, valueStart, valueLen, PO_BLE);'),
    ]
    errors = []
    for name, text, frag in want:
        n = len(re.findall(ws(frag), text))
        if n != 1:
            errors.append('%s: expected once, found %d: %s' % (name, n, frag))
    if re.search(r'getIndex\s*\(\s*\)\s*==', core):
        errors.append('BLE/CoreService.cpp: getIndex() == still used')
    # Sync 8: the bodies of the place model functions equal their copies in main.cpp
    for fn in ('writeCityToFields', 'migratePlaceFields', 'ofekDerive'):
        a, b = function_body(place, fn), function_body(tool_main, fn)
        if a is None or b is None or a != b:
            errors.append('DB/Place.cpp: the body of %s differs from main.cpp of the tool (or not found)' % fn)
    # Sync 8: a coordinate edit in the menu makes the place custom (the name), then ofek = 0; both editors
    frag = ('UserPreferences::write(dataPrefs.place.textPlace, dataPrefs.place.textPlace.getDefault()); '
            'UserPreferences::writeAndApply(dataPrefs.place.ofek, 0, PO_MENU);')
    n = len(re.findall(ws(frag), ofek_state))
    if n != 2:
        errors.append('States/OfekState.cpp: expected twice (lon, lat), found %d: %s' % (n, frag))
    # nothing else registers a check or an action, and only setup calls the registration functions
    for root, _, files in os.walk(src):
        for fn in files:
            if not fn.endswith(('.cpp', '.h')):
                continue
            path = os.path.join(root, fn)
            rel = os.path.relpath(path, src).replace('\\', '/')
            text = re.sub(r'//[^\n]*', '', read(path))
            if rel not in ('DB/Place.cpp', 'DB/Shita.cpp', 'Preferences/UserPreferences.h',
                           'Preferences/UserPreferences.cpp') and \
                    re.search(r'\bregister(Check|Action)\s*\(', text):
                errors.append('%s: unexpected registerCheck / registerAction call' % rel)
            calls = len(re.findall(r'\bregister(Place|Shita)Prefs\s*\(\s*\)\s*;', text))
            if rel == 'main.cpp' and calls != 2:
                errors.append('main.cpp: expected 2 registration calls, found %d' % calls)
            elif rel != 'main.cpp' and fn.endswith('.cpp') and calls:   # headers: the declarations
                errors.append('%s: unexpected registration call' % rel)
    return errors


def compile_and_run(src, cxx, defines, place_table):
    pdir, files = pc.source_files(src)
    sources = files + [os.path.join(TOOL_DIR, 'main.cpp')]
    if cxx == 'auto':
        cxx = 'g++' if shutil.which('g++') else 'msvc'
    with tempfile.TemporaryDirectory(prefix='prefs_write_test_') as tmp:
        exe = os.path.join(tmp, 'write_test.exe')
        with open(os.path.join(tmp, 'place_table.h'), 'w', encoding='latin-1') as f:
            f.write(place_table)
        if cxx == 'g++':
            cmd = (['g++', '-std=gnu++17', '-I', STUB_DIR, '-I', FORMAT_DIR, '-I', pdir, '-I', tmp] +
                   ['-D%s=%d' % kv for kv in defines.items()] + sources + ['-o', exe])
            res = subprocess.run(cmd, capture_output=True, text=True, errors='replace')
        elif cxx == 'msvc':
            bat = os.path.join(tmp, 'build.bat')
            line = 'cl /nologo /std:c++17 /EHsc /GR /utf-8 /I "%s" /I "%s" /I "%s" /I "%s" %s %s /Fo"%s\\\\" /Fe"%s"' % (
                STUB_DIR, FORMAT_DIR, pdir, tmp, ' '.join('/D%s=%d' % kv for kv in defines.items()),
                ' '.join('"%s"' % s for s in sources), tmp, exe)
            with open(bat, 'w', newline='\r\n') as f:
                f.write('@echo off\n')
                f.write('call "%s" >nul\n' % pc.find_vcvars())
                f.write(line + '\n')
            res = subprocess.run(['cmd', '/d', '/c', bat], capture_output=True, text=True,
                                 errors='replace', cwd=tmp)
        else:
            raise ToolError('unknown --cxx %s' % cxx)
        if res.returncode != 0 or not os.path.exists(exe):
            raise ToolError('compile failed (%s):\n%s%s' % (cxx, res.stdout, res.stderr))
        run = subprocess.run([exe], capture_output=True, cwd=tmp)
        return run.returncode, run.stdout.decode('utf-8', 'replace').replace('\r\n', '\n'), \
            run.stderr.decode('utf-8', 'replace')


def test_model(model, cxx):
    src = os.path.join(REPO, model, 'src')
    ofeks, shitot, zeet = model_bounds(src)
    print('== %s  (numOfOfeks %d, numOfShitot %d, numOfZeetCochavin %d)' % (model, ofeks, shitot, zeet))
    errors = source_checks(src)
    for e in errors:
        print('FAIL\tsource\t%s' % e)
    if not errors:
        print('PASS\tsource: check bodies, registrations and the calls in setup as in main.cpp of the tool')
    entries = place_entries(src)
    terr = table_checks(src, entries)
    for e in terr:
        print('FAIL\ttable\t%s' % e)
    if not terr:
        print('PASS\ttable: %d cities, every value within the range of the preference it is written to'
              % (len(entries) - 1))
    errors += terr
    code, out, err = compile_and_run(src, cxx, {'TEST_NUM_OFEKS': ofeks, 'TEST_NUM_SHITOT': shitot,
                                                'TEST_NUM_ZEET': zeet}, place_table_h(entries))
    sys.stdout.write(out)
    if err:
        sys.stdout.write(err)
    return not errors and code == 0


def main(argv):
    args = argv[1:]
    if args and args[0] in ('-h', '--help'):
        print(__doc__)
        return 0
    cxx = 'auto'
    if '--cxx' in args:
        i = args.index('--cxx')
        cxx = args[i + 1]
        del args[i:i + 2]
    models = args or pc.MODELS
    for m in models:
        if m not in pc.MODELS:
            raise ToolError('unknown model %s' % m)
    bad = [m for m in models if not test_model(m, cxx)]
    print('== %s' % ('FAILED: ' + ', '.join(bad) if bad else 'all passed: ' + ', '.join(models)))
    return 1 if bad else 0


if __name__ == '__main__':
    try:
        sys.exit(main(sys.argv))
    except ToolError as e:
        print('error: %s' % e, file=sys.stderr)
        sys.exit(2)
