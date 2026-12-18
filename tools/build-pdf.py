"""
Rebuild CP-Reference.pdf from the repo (NOTES.md + every template's .cpp).

    python tools/build-pdf.py

Needs: Windows + Microsoft Word (it updates the TOC and exports the PDF), git, Python 3 (stdlib only).

How: the Word file the PDF was first built from (CP-Reference.docx, commit BASE) gives the styles,
title page, TOC field, page header and footer. Everything after the TOC is regenerated:
  - "Contest Notes" from NOTES.md  (#, ##, ### headings, "- " bullets, **bold**, `code`)
  - one page per template, grouped by folder (CATEGORIES order), sorted by file name ignoring '-'
    header comment -> notes box (lines indented 2+ spaces = monospace), rest -> code.
New template? Add its title to TITLES (else the file name is used). Long lines (> ~105 chars) wrap.
"""
import html, os, re, subprocess, sys, tempfile, zipfile

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = '59eefa0'
CATEGORIES = [('Number Theory', 'Number Theory'), ('Combinatorics', 'Combinatorics'), ('DP', 'DP'),
              ('Graph & Trees', 'Graphs & Trees'), ('Range Queries', 'Range Queries'),
              ('Strings', 'Strings'), ('Geometry', 'Geometry'), ('Other', 'Other')]   # (folder, heading)
CODE8 = {'scc', 'binary-trie', 'trie'}   # smaller code font
TITLES = {
    'divisors': 'Divisors', 'euler-phi': "Euler's Phi (Totient)", 'ext-gcd-crt': 'Extended GCD & CRT',
    'linear-sieve': 'Linear Sieve', 'miller-rabin': 'Miller-Rabin Primality', 'sieve': 'Sieve of Eratosthenes',
    'combinatorics': 'Combinatorics Toolkit', 'euler-pentagonal-partitions': 'Partitions (Pentagonal Theorem)',
    'ncr-pascal': "nCr - Pascal's Triangle",
    'digit-dp': 'Digit DP', 'lis': 'Longest Increasing Subsequence (LIS)', 'matrix-exponentiation': 'Matrix Exponentiation',
    'rerooting': 'Rerooting', 'sos-dp': 'SOS DP (Sum over Subsets)', 'tree-knapsack': 'Tree Knapsack',
    'articulation-points': 'Articulation Points', 'bellman-ford': 'Bellman-Ford', 'bridges-using-tarjan': 'Bridges (Tarjan)',
    'bridge-tree': 'Bridge Tree', 'dijkstra': 'Dijkstra', 'dsu': 'DSU (Union-Find)', 'dsu-rollback': 'DSU with Rollback',
    'floyd-warshall': 'Floyd-Warshall', 'functional-graph': 'Functional Graph',
    'hld': 'Heavy-Light Decomposition (HLD)', 'lca': 'LCA (Binary Lifting)', 'mst-kruskal': 'MST (Kruskal)',
    'scc': 'Strongly Connected Components (SCC)', 'topological-sort': 'Topological Sort', 'virtual-tree': 'Virtual Tree',
    'fenwick-tree-updatepoint-queryrange': 'Fenwick Tree (Point Update, Range Query)',
    'fenwick-tree-updaterange-querypoint': 'Fenwick Tree (Range Update, Point Query)',
    'lazy-seg-tree': 'Lazy Segment Tree', 'mo': "Mo's Algorithm", 'mo-on-tree': 'Mo on Tree',
    'mo-with-rollback': 'Mo with Rollback', 'seg-tree': 'Segment Tree', 'seg-tree-iterative': 'Segment Tree (Iterative)',
    'sliding-window-minmax': 'Sliding Window Min/Max', 'sparse-table': 'Sparse Table', 'sqrt-decomposition': 'Sqrt Decomposition',
    'binary-trie': 'Binary Trie (XOR)', 'hashing': 'String Hashing', 'kmp': 'KMP (Prefix Function)',
    'manacher': 'Manacher (Palindromes)', 'multiset-hashing': 'Multiset Hashing', 'trie': 'Trie',
    'closest-pair': 'Closest Pair of Points', 'geometry-basics': 'Geometry Basics',
    'bit-tricks': 'Bit Tricks', 'coordinate-compression': 'Coordinate Compression', 'ordered-multiset': 'Ordered Multiset (PBDS)',
    'random': 'Random (RNG)', 'xor-basis': 'XOR Basis',
}

# ---------- docx paragraph builders ----------
B = '<w:rPr><w:b/></w:rPr>'
MONO = '<w:rPr><w:rFonts w:ascii="Consolas" w:hAnsi="Consolas"/><w:noProof/><w:sz w:val="16"/><w:szCs w:val="16"/></w:rPr>'
SPACER = '<w:p><w:pPr><w:spacing w:after="0" w:line="160" w:lineRule="exact"/></w:pPr></w:p>'

def run(t, rpr=''):
    sp = ' xml:space="preserve"' if t != t.strip() or '  ' in t else ''
    return f'<w:r>{rpr}<w:t{sp}>{html.escape(t, quote=False)}</w:t></w:r>'

def para(style, runs='', extra=''):
    st = f'<w:pStyle w:val="{style}"/>' if style else ''
    return f'<w:p><w:pPr>{st}{extra}</w:pPr>{runs}</w:p>'

def inline(s):   # **bold** and `code`
    out = []
    for tok in re.split(r'(\*\*[^*]+\*\*|`[^`]+`)', s):
        if tok.startswith('**') and len(tok) > 4: out.append(run(tok[2:-2], B))
        elif tok.startswith('`') and len(tok) > 2: out.append(run(tok[1:-1], MONO))
        elif tok: out.append(run(tok))
    return ''.join(out)

def notes(md):
    out = []
    for l in md.replace('\r\n', '\n').split('\n'):
        if not l.strip(): continue
        if l.startswith('### '): out.append(para('Heading3', run(l[4:])))
        elif l.startswith('## '): out.append(para('Heading2', run(l[3:])))
        elif l.startswith('# '): out.append(para('Heading1', run(l[2:]), '<w:pageBreakBefore/>'))
        elif l.startswith('- '): out.append(para('Bullet', inline('• ' + l[2:])))
        elif l.startswith('  '): out.append(para('Bullet', inline(l.strip()), '<w:ind w:firstLine="0"/>'))
        else: out.append(para('', inline(l)))
    return out

def template(path, title, code_style):
    src = open(path, encoding='utf-8').read().replace('\r\n', '\n').split('\n')
    assert src[0].startswith('/*'), f'{path}: must start with a /* header comment */'
    end = next(i for i, l in enumerate(src) if l.strip().endswith('*/'))
    out = [para('TemplateHeading', run(title), '<w:pageBreakBefore/>')]
    first = True
    for l in src[1:end]:
        c = l[3:] if l.startswith(' * ') else ('' if l.strip() == '*' else l)
        if re.fullmatch(r'-{3,}', c.strip()): continue          # title underline
        if first: out.append(para('TemplateNotes', run(c, B))); first = False
        elif not c.strip(): out.append(para('TemplateNotes'))
        elif c.startswith('  '): out.append(para('TemplateNotesCode', run(c)))
        else: out.append(para('TemplateNotes', run(c)))
    out.append(SPACER)
    code = [l.rstrip() for l in src[end + 1:]]
    while code and not code[0]: code.pop(0)
    while code and not code[-1]: code.pop()
    for l in code:   # keep block openers and comment-only lines with the next line (no orphans at page end)
        kn = '<w:keepNext/>' if l.endswith('{') or l.lstrip().startswith('//') else ''
        out.append(para(code_style, run(l) if l else '', kn))
    return out

# ---------- build ----------
def main():
    base = subprocess.run(['git', '-C', REPO, 'show', f'{BASE}:CP-Reference.docx'],
                          capture_output=True, check=True).stdout
    tmp = tempfile.mkdtemp(prefix='cpref-')
    open(os.path.join(tmp, 'base.docx'), 'wb').write(base)
    zin = zipfile.ZipFile(os.path.join(tmp, 'base.docx'))
    d = zin.read('word/document.xml').decode('utf-8')

    paras = list(re.finditer(r'<w:p[ >].*?</w:p>|<w:p/>', d, re.S))
    h1 = [m for m in paras if '<w:pStyle w:val="Heading1"/>' in m.group(0)]
    head, tail = d[:h1[0].start()], d[paras[-1].end():]          # title page + TOC | final sectPr
    cat_ppr = re.search(r'<w:pPr>.*?</w:pPr>', h1[1].group(0), re.S).group(0)   # category cover-page heading
    cat_rpr = '<w:rPr><w:sz w:val="72"/><w:szCs w:val="72"/></w:rPr>'

    body = notes(open(os.path.join(REPO, 'NOTES.md'), encoding='utf-8').read())
    count = 0
    for folder, heading in CATEGORIES:
        body.append(f'<w:p>{cat_ppr}{run(heading, cat_rpr)}</w:p>')
        names = sorted((f[:-4] for f in os.listdir(os.path.join(REPO, folder)) if f.endswith('.cpp')),
                       key=lambda s: s.replace('-', ''))
        for n in names:
            if n not in TITLES: print(f'  ! no title for {folder}/{n}.cpp, using the file name')
            body += template(os.path.join(REPO, folder, n + '.cpp'),
                             TITLES.get(n, n.replace('-', ' ').title()), 'Code8' if n in CODE8 else 'Code')
            count += 1
    on_disk = sum(f.endswith('.cpp') for dp, _, fs in os.walk(REPO) if '.git' not in dp for f in fs)
    if count != on_disk: sys.exit(f'{on_disk - count} .cpp file(s) are outside CATEGORIES folders')

    docx = os.path.join(tmp, 'CP-Reference.docx')
    with zipfile.ZipFile(docx, 'w', zipfile.ZIP_DEFLATED) as z:
        for i in zin.infolist():
            z.writestr(i, (head + ''.join(body) + tail).encode('utf-8') if i.filename == 'word/document.xml'
                       else zin.read(i.filename))

    pdf = os.path.join(REPO, 'CP-Reference.pdf')
    ps1 = os.path.join(tmp, 'export.ps1')
    open(ps1, 'w', encoding='utf-8-sig').write(r'''param($docx, $pdf)
$ErrorActionPreference = 'Stop'
$w = New-Object -ComObject Word.Application; $w.Visible = $false; $w.DisplayAlerts = 0
try {
    $d = $w.Documents.Open($docx, $false, $false, $false)
    $d.Repaginate(); foreach ($t in $d.TablesOfContents) { $t.Update() }
    $d.Repaginate(); foreach ($t in $d.TablesOfContents) { $t.UpdatePageNumbers() }
    $d.Save()
    $d.ExportAsFixedFormat($pdf, 17, $false, 0, 0, 1, 1, 0, $true, $true, 0, $true, $true, $false)
    "pages: " + $d.ComputeStatistics(2)
    $d.Close($false)
} finally { $w.Quit() }
''')
    r = subprocess.run(['powershell', '-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', ps1, docx, pdf],
                       capture_output=True, text=True)
    if r.returncode: sys.exit(r.stdout + r.stderr)
    print(f'{count} templates -> {pdf} ({r.stdout.strip()})\nWord file kept at {docx}')

if __name__ == '__main__':
    main()
