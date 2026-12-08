"""Construit le dossier PvE v1.2 : la v1.1 reste intacte, on ajoute une note de version
et la partie IV (fichiers lots/*.md), écrite avec les styles du document d'origine."""
import copy, glob, re, sys, zipfile, shutil
import docx
from docx.enum.text import WD_BREAK

BASE = "/home/claude/pve"
SRC = f"{BASE}/source_v1.1.docx"

INLINE = re.compile(r"(\*\*[^*]+\*\*|`[^`]+`|\*[^*]+\*)")

def runs(par, text):
    for part in INLINE.split(text):
        if not part:
            continue
        if part.startswith("**") and part.endswith("**"):
            r = par.add_run(part[2:-2]); r.bold = True
        elif part.startswith("`") and part.endswith("`"):
            r = par.add_run(part[1:-1]); r.font.name = "Consolas"
        elif part.startswith("*") and part.endswith("*") and len(part) > 2:
            r = par.add_run(part[1:-1]); r.italic = True
        else:
            par.add_run(part)

def table(doc, rows):
    cells = [[c.strip() for c in r.strip().strip("|").split("|")] for r in rows]
    cells = [r for r in cells if not all(re.fullmatch(r":?-{3,}:?", c) for c in r)]
    t = doc.add_table(rows=len(cells), cols=len(cells[0]))
    t.style = doc.styles["Light Shading Accent 1"]
    for i, r in enumerate(cells):
        for j, c in enumerate(r[: len(cells[0])]):
            p = t.cell(i, j).paragraphs[0]
            runs(p, c)

def ajouter_markdown(doc, text):
    lines = text.split("\n")
    i = 0
    while i < len(lines):
        ln = lines[i].rstrip()
        if not ln.strip():
            i += 1; continue
        if ln.startswith("|"):
            block = []
            while i < len(lines) and lines[i].startswith("|"):
                block.append(lines[i]); i += 1
            table(doc, block); continue
        m = re.match(r"^(#{1,4}) (.*)", ln)
        if m:
            lvl = len(m.group(1))
            doc.add_paragraph(m.group(2), style=f"Heading {lvl}")
            i += 1; continue
        m = re.match(r"^( *)- (.*)", ln)
        if m:
            depth = len(m.group(1)) // 2
            style = ["List Bullet", "List Bullet 2", "List Bullet 3"][min(depth, 2)]
            # rubriques numérotées : leurs sous-listes sont indentées de 3 espaces
            if m.group(1) and len(m.group(1)) in (3, 4):
                style = "List Bullet 2"
            if len(m.group(1)) >= 6:
                style = "List Bullet 3"
            runs(doc.add_paragraph(style=style), m.group(2)); i += 1; continue
        m = re.match(r"^( *)(\d+)\. (.*)", ln)
        if m:
            p = doc.add_paragraph(style="Normal")
            if m.group(1):
                p.paragraph_format.left_indent = docx.shared.Cm(1.2)
            r = p.add_run(m.group(2) + ". "); r.bold = True
            runs(p, m.group(3)); i += 1; continue
        # paragraphe : regrouper les lignes contiguës
        buf = [ln.strip()]
        i += 1
        while i < len(lines) and lines[i].strip() and not re.match(r"^( *)(- |\d+\. |#|\|)", lines[i]):
            buf.append(lines[i].strip()); i += 1
        runs(doc.add_paragraph(style="Normal"), " ".join(buf))

def main(out):
    doc = docx.Document(SRC)
    # note de version sous le titre
    note = open(f"{BASE}/note_version.txt", encoding="utf-8").read().strip().split("\n")
    anchor = doc.paragraphs[0]
    for line in reversed(note):
        p = copy.deepcopy(doc.paragraphs[1]._p)
        anchor._p.addnext(p)
        para = docx.text.paragraph.Paragraph(p, anchor._parent)
        for r in para.runs:
            r._r.getparent().remove(r._r)
        runs(para, line)
    # partie IV en fin de document
    doc.add_paragraph().add_run().add_break(WD_BREAK.PAGE)
    for f in sorted(glob.glob(f"{BASE}/lots/*.md")):
        ajouter_markdown(doc, open(f, encoding="utf-8").read())
    doc.save(out)
    # retirer les entrées de dossier du zip
    tmp = out + ".tmp"
    with zipfile.ZipFile(out) as zi, zipfile.ZipFile(tmp, "w", zipfile.ZIP_DEFLATED) as zo:
        for it in zi.infolist():
            if not it.filename.endswith("/"):
                zo.writestr(it, zi.read(it.filename))
    shutil.move(tmp, out)
    print("ok", out)

if __name__ == "__main__":
    main(sys.argv[1])
