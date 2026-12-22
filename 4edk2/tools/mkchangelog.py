"""docs/release-notes/v*.md -> the plain changelog 42EDK II shows (newest first; "# version", "## heading", "- item")."""
import pathlib
import re
import sys

notes, out = map(pathlib.Path, sys.argv[1:3])
releases = []
for p in notes.glob('v*.md'):
    m = re.fullmatch(r'v(\d+)\.(\d+)\.(\d+)(?:b(\d*))?', p.stem)
    if not m or int(m[1]) < 1:
        continue
    beta = 99 if m[4] is None else int(m[4] or 1)
    releases.append((tuple(map(int, m.groups()[:3])) + (beta,), p))
text = ''
for _, p in sorted(releases, reverse=True):
    text += f'# {p.stem}\n'
    for line in p.read_text(encoding='utf-8').splitlines():
        line = re.sub(r'\[([^]]*)\]\([^)]*\)', r'\1', line).strip()
        if re.fullmatch(r'\*\*[^*]+\*\*|#+ .*', line):
            text += '## ' + line.strip('*# ') + '\n'
        elif line:
            text += line.replace('**', '').replace('`', '') + '\n'
data = text.encode()
if not 0 < len(data) <= 65536:
    sys.exit('invalid changelog size')
out.write_bytes(data)
