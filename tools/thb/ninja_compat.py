"""Compatibility for the generated Ninja rules in the RC1 MinGW toolchain."""

def fix_archive_flags(build_dir, report, preview=False):
    """Rewrite MSVC forced archives after CMake generation and before Ninja runs."""
    import os
    import re
    import tempfile
    # Preserve Ninja escapes ($: and $ ) and quotes. Process bytes to keep original EOLs.
    token = re.compile(
        rb'(?<!\S)(?:"[-/]WHOLEARCHIVE:([^"\r\n]+?\.(?:lib|a))"'
        rb'|[-/]WHOLEARCHIVE:"([^"\r\n]+?\.(?:lib|a))"'
        rb'|[-/]WHOLEARCHIVE:((?:\$ |[^\s"])+?\.(?:lib|a)))(?=\s|$)', re.I)
    def convert(m):
        arg = m.group(1) or m.group(2) or m.group(3)
        if m.group(3) is None:
            arg = b'"'+arg+b'"'
        return b'-Wl,--whole-archive '+arg+b' -Wl,--no-whole-archive'
    plans = []
    files = (build_dir/'build.ninja',build_dir/'CMakeFiles'/'rules.ninja')
    if not files[0].is_file():
        raise FileNotFoundError(files[0])
    for file in files:
        if not file.is_file():
            continue
        if file.is_symlink() or not file.resolve().is_relative_to(build_dir.resolve()):
            raise RuntimeError('Unexpected Ninja path: '+str(file))
        before = file.read_bytes()
        if b'wholearchive:' not in before.lower():
            continue
        # Skip comment lines. Reject unknown forms instead of silently dropping an archive.
        result = []
        count = 0
        for line in before.splitlines(keepends=True):
            if b'wholearchive:' in line.lower() and not line.lstrip().startswith(b'#'):
                line,n = token.subn(convert,line)
                count += n
                bad = re.search(rb'[-/]WHOLEARCHIVE:',line,re.I)
                if bad:
                    raise RuntimeError('Unrecognized archive syntax: '+
                        line[max(0,bad.start()-50):bad.end()+220].decode('utf-8','replace'))
            result.append(line)
        if count:
            plans.append((file,before,b''.join(result),count))
    for file,before,after,count in plans:
        if not preview:
            with tempfile.NamedTemporaryFile(dir=file.parent,delete=False) as f:
                tmp = type(file)(f.name)
                f.write(after)
            try:
                if file.read_bytes()!=before:
                    raise RuntimeError('Ninja file changed during fix. Stop other builds first.')
                os.chmod(tmp,file.stat().st_mode & 0o777)
                os.replace(tmp,file)
            finally:
                tmp.unlink(missing_ok=True)
        report('THB: '+('recognized ' if preview else 'converted ')+str(count)+
               ' whole-archive flag(s) in '+file.name)
    return sum(plan[3] for plan in plans)

def fix_sdl_startup(build, say, preview=False):
    """Remove the SDL2main startup wrapper only from the two native main link rules."""
    import os
    import re
    import tempfile
    path = build / 'build.ninja'
    if path.is_symlink() or not path.is_file():
        raise RuntimeError('Expected regular file: '+str(path))
    raw = path.read_bytes()
    rule = re.compile(rb'^build (?:[^\r\n]*[/\\])?(ZAPD|2ship)[.]exe(?:\s+\|[^\r\n]*?)?:\s+\S*EXECUTABLE_LINKER\S*',re.I)
    binding = re.compile(rb'^\s+(?:LINK_LIBRARIES|LINK_FLAGS|FLAGS|LINK_PATH)\s*=')
    # Preserve literal Ninja escapes in all other tokens, including $: and $ .
    wrapper = re.compile(
        rb'(?<!\S)(?:"(?:[^"\r\n]*[/\\])?(?:lib)?SDL2main(?:[.]dll)?[.](?:a|lib)"'
        rb'|(?:(?:\$ |[^\s"])*[/\\])?(?:lib)?SDL2main(?:[.]dll)?[.](?:a|lib)'
        rb'|"-lSDL2main"|-lSDL2main)(?=\s|$)', re.I)
    winmain = re.compile(rb'(?<!\S)"?-Wl,(?:--undefined[=,]|-u,)_?WinMain(?:@16)?"?(?=\s|$)',re.I)
    out = []
    active = None
    counts = {}
    for line in raw.splitlines(keepends=True):
        if not line.startswith((b' ',b'\t')):
            match = rule.match(line)
            active = match[1].decode('ascii').lower() if match else None
            if active:
                counts.setdefault(active, [0,0])
        if active and binding.match(line):
            line,a = wrapper.subn(b'',line)
            line,b = winmain.subn(b'',line)
            counts[active][0] += a
            counts[active][1] += b
            if re.search(rb'SDL2main|--undefined[=,]_?WinMain',line,re.I):
                raise RuntimeError('Unknown SDL startup token in '+active+' link rule. No write.')
        out.append(line)
    if 'zapd' not in counts:
        raise RuntimeError('ZAPD executable rule not found. No write.')
    fixed=b''.join(out)
    if not preview and fixed!=raw:
        with tempfile.NamedTemporaryFile(dir=build,delete=False) as f:
            tmp=type(path)(f.name)
            f.write(fixed)
        try:
            if path.read_bytes()!=raw:
                raise RuntimeError('Another process edited build.ninja. Close other builds.')
            os.chmod(tmp,path.stat().st_mode & 0o777)
            os.replace(tmp,path)
        finally:
            tmp.unlink(missing_ok=True)
    for name,(a,b) in counts.items():
        if a or b or preview:
            say('THB: '+name+': '+('found' if preview else 'removed')+
                f' {a} SDL2main and {b} forced WinMain argument(s)')
    return counts
