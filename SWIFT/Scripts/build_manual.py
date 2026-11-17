#!/usr/bin/env python3
"""Build the index edition without generating any pillar implementation bodies.

Usage: python build_manual.py [--page-map path/to/pages.json]
Requires python-docx. The optional page map caches accurate Word PAGEREF values;
all native fields remain editable and can be refreshed with Update Table.
"""
from __future__ import annotations
import argparse
from collections import Counter
from datetime import datetime, timezone
import json
from pathlib import Path
import textwrap

from docx import Document
from docx.enum.style import WD_STYLE_TYPE
from docx.enum.table import WD_TABLE_ALIGNMENT, WD_CELL_VERTICAL_ALIGNMENT
from docx.enum.text import WD_ALIGN_PARAGRAPH, WD_BREAK, WD_TAB_ALIGNMENT, WD_TAB_LEADER
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.shared import Inches, Pt, RGBColor
from docx.opc.constants import RELATIONSHIP_TYPE as RT

ROOT=Path(__file__).resolve().parents[1]
NAVY='17324F'; SLATE='475569'; PALE='EDF2F7'; LINE='D9D9D9'
DATE='17 November 2026'


def load_outline():
    nodes=[]; current={}; counts={}
    for number,line in enumerate((ROOT/'ManualSources/outline.txt').read_text().splitlines(),1):
        if not line.strip() or line.startswith('#'):continue
        parts=line.split('|');kind=parts[0]
        if kind=='P':
            id,title=parts[1:3];level=1;parent=None;current={1:id};pillar=id
        elif kind=='S':
            id,title=parts[1:3];level=2;parent=current[1];current[2]=id
        elif kind=='C':
            parent=current[2];counts[parent]=counts.get(parent,0)+1
            id=f'{parent}.{counts[parent]}';title=parts[1];level=3;current[3]=id
        elif kind in ['E','D']:
            parent=current[3];counts[parent]=counts.get(parent,0)+1
            id=f'{parent}.{counts[parent]:02}';title=parts[1];level=4
        else:raise ValueError((number,line))
        node={'id':id,'title':title,'level':level,'parent':parent,'pillar':pillar,
              'kind':'reference_design' if kind=='D' else 'api_or_mechanism' if kind=='E' else 'category',
              'gate':parts[2] if kind in ['E','D'] and len(parts)>2 else None,
              'bookmark':'sw_'+id.replace('.','_'),'status':'indexed'}
        nodes.append(node)
    assert len({n['id'] for n in nodes})==len(nodes)
    assert Counter(n['level'] for n in nodes)[1]==5
    assert Counter(n['level'] for n in nodes)[2]==22
    return nodes


def label(n, gate=True):
    s=(f'Pillar {n["id"]} ' if n['level']==1 else n['id']+' ')+n['title']
    if n['kind']=='reference_design':s+=' [design]'
    if gate and n['gate']:s+=' ['+n['gate']+']'
    return s


def architectural_tree(nodes):
    by_parent={}
    for n in nodes:by_parent.setdefault(n['parent'],[]).append(n)
    lines=['Swift_Reference_Complete/']
    def walk(parent,prefix):
        children=by_parent.get(parent,[])
        for i,n in enumerate(children):
            last=i==len(children)-1
            branch='`-- ' if last else '|-- '
            value=label(n)
            wrapped=textwrap.wrap(value, width=max(35,96-len(prefix)-4),
                                  break_long_words=False,break_on_hyphens=False) or ['']
            lines.append(prefix+branch+wrapped[0])
            for rest in wrapped[1:]:lines.append(prefix+('    ' if last else '|   ')+rest)
            walk(n['id'],prefix+('    ' if last else '|   '))
    walk(None,'')
    return lines


def style_font(style,name,size,color=NAVY,bold=False):
    style.font.name=name;style.font.size=Pt(size);style.font.color.rgb=RGBColor.from_string(color);style.font.bold=bold
    style.font.italic=False
    rpr=style.element.get_or_add_rPr();fonts=rpr.find(qn('w:rFonts'))
    if fonts is None:fonts=OxmlElement('w:rFonts');rpr.insert(0,fonts)
    for key in ['ascii','hAnsi','eastAsia','cs']:fonts.set(qn('w:'+key),name)


def shade(paragraph,fill):
    ppr=paragraph._p.get_or_add_pPr();element=OxmlElement('w:shd');element.set(qn('w:fill'),fill);ppr.append(element)


def border(paragraph,color=LINE,side='bottom',size='4',space='3'):
    ppr=paragraph._p.get_or_add_pPr();box=ppr.find(qn('w:pBdr'))
    if box is None:box=OxmlElement('w:pBdr');ppr.append(box)
    rule=OxmlElement('w:'+side)
    for k,v in [('val','single'),('sz',size),('space',space),('color',color)]:rule.set(qn('w:'+k),v)
    box.append(rule)


def bookmark(paragraph,name,number):
    start=OxmlElement('w:bookmarkStart');start.set(qn('w:id'),str(number));start.set(qn('w:name'),name)
    end=OxmlElement('w:bookmarkEnd');end.set(qn('w:id'),str(number))
    paragraph._p.insert(1 if paragraph._p.pPr is not None else 0,start);paragraph._p.append(end)


def field(paragraph,instruction,cached):
    node=OxmlElement('w:fldSimple');node.set(qn('w:instr'),instruction)
    run=OxmlElement('w:r');text=OxmlElement('w:t');text.text=str(cached);run.append(text);node.append(run);paragraph._p.append(node)


def link(paragraph,text,anchor=None,url=None):
    h=OxmlElement('w:hyperlink')
    if anchor:h.set(qn('w:anchor'),anchor)
    else:h.set(qn('r:id'),paragraph.part.relate_to(url,RT.HYPERLINK,is_external=True))
    r=OxmlElement('w:r');pr=OxmlElement('w:rPr');color=OxmlElement('w:color');color.set(qn('w:val'),NAVY);pr.append(color);r.append(pr)
    t=OxmlElement('w:t');t.text=text;r.append(t);h.append(r);paragraph._p.append(h)


def configure(doc):
    section=doc.sections[0];section.page_width=Inches(8.5);section.page_height=Inches(11)
    section.top_margin=Inches(.66);section.bottom_margin=Inches(.66)
    section.left_margin=Inches(.75);section.right_margin=Inches(.75)
    section.header_distance=Inches(.25);section.footer_distance=Inches(.28)
    normal=doc.styles['Normal'];style_font(normal,'Calibri',11,SLATE)
    normal.paragraph_format.space_after=Pt(7);normal.paragraph_format.line_spacing=1.08
    style_font(doc.styles['Title'],'Calibri',27,NAVY,True)
    doc.styles['Title'].paragraph_format.space_after=Pt(13)
    style_font(doc.styles['Subtitle'],'Calibri',12,SLATE)
    for name in ['Normal','Title','Subtitle']:
        ppr=doc.styles[name].element.get_or_add_pPr()
        for old in list(ppr.findall(qn('w:pBdr'))):ppr.remove(old)
    sizes={1:21,2:15,3:11.5,4:10.5}
    for level,size in sizes.items():
        s=doc.styles[f'Heading {level}'];style_font(s,'Calibri',size,NAVY,True)
        f=s.paragraph_format;f.space_before=Pt({1:0,2:12,3:8,4:1}[level]);f.space_after=Pt({1:9,2:7,3:4,4:2}[level])
        f.line_spacing=1.02;f.keep_with_next=level<4;f.keep_together=True;f.page_break_before=level==1
        outline=s.element.get_or_add_pPr().find(qn('w:outlineLvl'))
        if outline is None:outline=OxmlElement('w:outlineLvl');s.element.get_or_add_pPr().append(outline)
        outline.set(qn('w:val'),str(level-1))
    for level in range(1,5):
        name=f'TOC {level}'
        s=doc.styles[name] if name in doc.styles else doc.styles.add_style(name,WD_STYLE_TYPE.PARAGRAPH)
        style_font(s,'Calibri',10.5,NAVY if level<=2 else SLATE,level<=2)
        f=s.paragraph_format;f.left_indent=Inches((level-1)*.14);f.space_before=Pt(3 if level==1 else 0);f.space_after=Pt(1)
        f.line_spacing=Pt(12.0);f.space_after=Pt(.5);f.keep_with_next=False
        f.tab_stops.add_tab_stop(Inches(7),WD_TAB_ALIGNMENT.RIGHT,WD_TAB_LEADER.DOTS)
    custom=[('Section Label','Calibri',18,NAVY,True),('Small Note','Calibri',9,SLATE,False),
            ('Tree','Courier New',8.8,SLATE,False),('Code Frame','Courier New',9.5,SLATE,False)]
    for name,font,size,color,bold in custom:
        s=doc.styles.add_style(name,WD_STYLE_TYPE.PARAGRAPH);style_font(s,font,size,color,bold)
        s.paragraph_format.space_after=Pt(0 if name=='Tree' else 5)
        s.paragraph_format.line_spacing=1.0
        s.paragraph_format.keep_together=True
    header=section.header.paragraphs[0];header.text='SWIFT SYSTEMS ARCHITECTURE  /  MASTER INDEX';header.style='Small Note'
    footer=section.footer.paragraphs[0];footer.style='Small Note';footer.alignment=WD_ALIGN_PARAGRAPH.RIGHT
    footer.add_run('Index edition  |  ');field(footer,'PAGE','1');footer.add_run(' / ');field(footer,'NUMPAGES','1')
    settings=doc.settings.element
    update=OxmlElement('w:updateFields');update.set(qn('w:val'),'true');settings.append(update)


def table(doc,headers,rows,widths):
    t=doc.add_table(rows=1,cols=len(headers));t.alignment=WD_TABLE_ALIGNMENT.CENTER;t.autofit=False
    for i,width in enumerate(widths):t.columns[i].width=Inches(width)
    for cell,value in zip(t.rows[0].cells,headers):cell.text=value
    repeat=OxmlElement('w:tblHeader');t.rows[0]._tr.get_or_add_trPr().append(repeat)
    for row in rows:
        for cell,value in zip(t.add_row().cells,row):cell.text=str(value)
    borders=OxmlElement('w:tblBorders')
    for side in ['top','bottom','left','right','insideH','insideV']:
        el=OxmlElement('w:'+side)
        for key,value in [('val','single'),('sz','4'),('color',LINE)]:el.set(qn('w:'+key),value)
        borders.append(el)
    t._tbl.tblPr.append(borders)
    for ri,row in enumerate(t.rows):
        for ci,cell in enumerate(row.cells):
            cell.width=Inches(widths[ci]);cell.vertical_alignment=WD_CELL_VERTICAL_ALIGNMENT.CENTER
            tcpr=cell._tc.get_or_add_tcPr();sh=OxmlElement('w:shd');sh.set(qn('w:fill'),NAVY if ri==0 else PALE if ri%2==0 else 'FFFFFF');tcpr.append(sh)
            margins=OxmlElement('w:tcMar')
            for side in ['top','bottom','left','right']:
                el=OxmlElement('w:'+side);el.set(qn('w:w'),'85');el.set(qn('w:type'),'dxa');margins.append(el)
            tcpr.append(margins)
            for p in cell.paragraphs:
                p.paragraph_format.space_after=Pt(1);p.paragraph_format.line_spacing=1.05
                for run in p.runs:run.font.size=Pt(10);run.font.bold=ri==0;run.font.color.rgb=RGBColor.from_string('FFFFFF' if ri==0 else SLATE)
                if ci==len(headers)-1 and len(headers)==3:p.alignment=WD_ALIGN_PARAGRAPH.CENTER
    doc.add_paragraph().paragraph_format.space_after=Pt(1)
    return t


def front_matter(doc,nodes):
    count=Counter(n['level'] for n in nodes)
    doc.add_paragraph('MASTER INDEX EDITION',style='Small Note')
    doc.add_paragraph('Swift Systems Architecture\nApp Engineering and Native Server Integration',style='Title')
    doc.add_paragraph('Swift 6 strict concurrency  |  C17  |  C++20\niOS and macOS',style='Subtitle')
    doc.add_paragraph('This manual is organized for systems engineers tracing ownership, actor isolation, wire bytes, kernel transitions and native ABI boundaries. The master index defines the reference scope and stable IDs before the implementation chapters are written.')
    doc.add_paragraph(f'This edition contains the complete table of contents and architecture tree: {count[1]} pillars, {count[2]} sections, {count[3]} category clusters and {count[4]} reference entries. Pillar bodies and compilable projects are added only after an explicit generation command.')
    rows=[]
    for p in [n for n in nodes if n['level']==1]:
        rows.append((p['id'],p['title'],sum(n['level']==4 and n['pillar']==p['id'] for n in nodes)))
    table(doc,['Pillar','Scope','Entries'],rows,[.58,5.7,.72])
    doc.add_paragraph(DATE+'  |  Index revision 0.1',style='Small Note')
    doc.add_page_break()
    doc.add_paragraph('Reading and expansion contract',style='Section Label')
    doc.add_paragraph('The four outline levels are pillar, section, category and reference entry. A stable ID such as 4.5.2.01 identifies one entry across Word, Markdown and the machine-readable catalog. Labels ending in [design] name implementations to be authored for this manual, rather than public framework APIs.')
    table(doc,['Scope','Contract'],[
        ('Swift 6 baseline','Swift 6 language mode with complete concurrency checking. The compiler, SDK and deployment target are separate recorded constraints.'),
        ('Swift 6.2 and 6.4 extensions','Newer memory and concurrency facilities are labeled by compiler generation and kept separate from the baseline recipes [S03 S04].'),
        ('Apple deployment','SwiftUI Observation recipes use the platform availability of Observation. Every later listing records its exact minimum SDK and OS [S06].'),
        ('Process and background execution','Process recipes target macOS. Native iOS recipes embed the backend or use a supported system service boundary; background work follows the selected framework lifecycle [S08 S09].'),
        ('Kernel and ABI scope','Darwin kqueue and Linux epoll are separate implementations. Swift object layout and C++ object representations are not wire formats or a shared-memory protocol.'),
        ('Native interop','C++20 header imports use Clang modules and a compatible C++ standard library. Exact supported imports are checked against the selected Swift toolchain [S18 S19 S20].')
    ],[1.5,5.5])
    doc.add_paragraph('Each generated reference entry will include its module or header, exact declaration, availability, ownership and runtime mechanics, parameter and failure contracts, complete source files, build commands, expected output, tests and measured limitations. Runtime implementation studies will pin the compiler source revision and distinguish observations from language guarantees.')
    p=doc.add_paragraph('Generate Pillar 01\nContinue to Pillar 03.2',style='Code Frame');shade(p,PALE)
    for side in ['top','left','bottom','right']:border(p,LINE,side,'4','4')
    doc.add_paragraph('Generation boundary: this index edition stops before Pillar 01. No native app, server, IPC transport or FFI implementation is represented as built or tested.',style='Small Note')
    doc.add_page_break()


def add_toc(doc,nodes,pages):
    p=doc.add_paragraph('Master table of contents',style='Section Label');bookmark(p,'MasterContents',90000)
    doc.add_paragraph('Clickable contents use TOC 1 through TOC 4 with dot leaders and page reference fields. In Word, choose Update Table to refresh the entire table after a chapter is expanded.',style='Small Note')
    opening=doc.add_paragraph();opening.paragraph_format.space_after=Pt(0);opening.paragraph_format.line_spacing=Pt(1)
    for kind in ['begin','instruction','separate']:
        run=opening.add_run()
        if kind=='instruction':el=OxmlElement('w:instrText');el.set(qn('xml:space'),'preserve');el.text=' TOC \\o "1-4" \\h \\z \\u '
        else:el=OxmlElement('w:fldChar');el.set(qn('w:fldCharType'),kind)
        run._r.append(el)
    for n in nodes:
        p=doc.add_paragraph(style=f'TOC {n["level"]}');link(p,label(n),anchor=n['bookmark']);p.add_run('\t');field(p,'PAGEREF '+n['bookmark']+' \\h',pages.get(n['id'],1))
    end=OxmlElement('w:fldChar');end.set(qn('w:fldCharType'),'end');doc.paragraphs[-1].add_run()._r.append(end)
    doc.add_page_break()


def add_tree(doc,nodes):
    doc.add_paragraph('Master visual ASCII architectural tree',style='Section Label')
    doc.add_paragraph('The full tree contains every indexed node. The plain text edition is Architectural_Tree.txt. Indentation expresses containment; compiler and host requirements appear in brackets.',style='Small Note')
    lines=architectural_tree(nodes)
    for line in lines:
        p=doc.add_paragraph(line,style='Tree');p.paragraph_format.keep_with_next=False
        shade(p,'F6F8FA');border(p,LINE,'left','4','4');border(p,LINE,'right','4','4')
    doc.add_page_break()


def add_catalog(doc,nodes):
    doc.add_paragraph('Reference catalog and navigation targets',style='Section Label')
    doc.add_paragraph('The following native headings are the stable navigation targets for this index. Their implementation bodies will be inserted at these IDs as each pillar is generated.',style='Small Note')
    for i,n in enumerate(nodes,1):
        p=doc.add_paragraph(label(n),style=f'Heading {n["level"]}');bookmark(p,n['bookmark'],i)
        if n['level']==1:
            # This edition is a continuous index. Full implementation chapters
            # may use the Heading 1 style's normal new-page behavior later.
            p.paragraph_format.page_break_before=False
            if i>1:p.paragraph_format.space_before=Pt(18)
        if n['level']==1:
            q=doc.add_paragraph(style='Small Note');q.paragraph_format.keep_with_next=True;link(q,'Return to contents',anchor='MasterContents')
        elif n['level']==3:shade(p,PALE)
        elif n['level']==4:border(p,'E1E7EE','bottom','2','2')


def sources(doc,sources):
    doc.add_page_break();doc.add_paragraph('Primary source register',style='Section Label')
    doc.add_paragraph('Source register checked 17 November 2026. These primary references guide the planned scope and version gates. Full chapter claims and code will receive entry-level source attribution when generated. Package and runtime implementation studies will pin exact revisions.')
    for s in sources:
        p=doc.add_paragraph();p.paragraph_format.space_after=Pt(4);p.paragraph_format.keep_with_next=True
        r=p.add_run(s['id']+'  '+s['title']);r.bold=True
        p=doc.add_paragraph(s['scope'],style='Small Note');p.paragraph_format.space_after=Pt(1);p.paragraph_format.keep_with_next=True
        p=doc.add_paragraph(style='Small Note');link(p,s['url'],url=s['url']);p.paragraph_format.space_after=Pt(9)


def write_text_outputs(nodes):
    counts=Counter(n['level'] for n in nodes)
    status={'edition':'master-index','revision':'0.1','date':'2026-11-17','index_complete':True,
            'counts':{'pillars':counts[1],'sections':counts[2],'categories':counts[3],'reference_entries':counts[4]},
            'implementation_status':{f'pillar_{i:02}':'awaiting_explicit_generation_command' for i in range(1,6)}}
    (ROOT/'Manual_Status.json').write_text(json.dumps(status,indent=2)+'\n')
    (ROOT/'ManualSources/catalog.json').write_text(json.dumps({'schema':1,'nodes':nodes},indent=2)+'\n')
    (ROOT/'Architectural_Tree.txt').write_text('\n'.join(architectural_tree(nodes))+'\n')
    md=['# Swift systems architecture master index','',
        f'{counts[1]} pillars · {counts[2]} sections · {counts[3]} category clusters · {counts[4]} reference entries.','',
        'This is the complete index edition. Implementation bodies await an explicit command such as `Generate Pillar 01` or `Continue to Pillar 03.2`. API and mechanism entries are distinguished from custom reference designs.','',
        '[Word manual](Swift_Reference_Complete.docx) · [Complete architectural tree](Architectural_Tree.txt) · [Status](Manual_Status.json) · [Sources](Sources.md)','']
    for n in nodes:
        md += ['<a id="'+n['bookmark']+'"></a>','#'*n['level']+' '+label(n),'']
    (ROOT/'Master_Index.md').write_text('\n'.join(md)+'\n')
    source_data=json.loads((ROOT/'ManualSources/sources.json').read_text())
    (ROOT/'Sources.md').write_text('# Primary source register\n\nChecked 17 November 2026. Entries define the planned scope; chapter-level evidence and version pins are added with each pillar.\n\n'+ '\n\n'.join(f'**{s["id"]} [{s["title"]}]({s["url"]})**\n\n{s["scope"]}.' for s in source_data)+'\n')
    (ROOT/'README.md').write_text(f'''# Swift systems architecture reference

The master index is complete: **{counts[1]} pillars, {counts[2]} sections, {counts[3]} category clusters and {counts[4]} reference entries**.

- [Swift_Reference_Complete.docx](Swift_Reference_Complete.docx) is the canonical Word manual, currently the master-index edition.
- [Master_Index.md](Master_Index.md) is the complete GitHub-readable index.
- [Architectural_Tree.txt](Architectural_Tree.txt) contains the full ASCII tree.
- [Manual_Status.json](Manual_Status.json) records scope and chapter-generation status.
- [Sources.md](Sources.md) lists the primary sources for platform and version boundaries.

The Word file has four native heading levels, TOC 1–4 styles, clickable bookmarks, dot leaders and PAGEREF fields. Use **Update Table → Update entire table** after expanding a pillar. Calibri prose, Courier New tree/code styles and a navy/slate palette define the manual's visual system.

## Sequential generation

The next command is `Generate Pillar 01`. A narrower continuation can be requested with `Continue to Pillar 03.2`. Only the selected scope is expanded. No Swift app, native server or FFI implementation has been generated or claimed as validated in this edition.

Every later reference entry will include its exact declaration, module/header, availability, mechanical runtime explanation, ownership and errors, complete compilable source files, build commands, expected output and meaningful verification. IDs remain stable across the document and source catalog.

## Rebuild and inspect

Use Python 3 with python-docx:

```sh
python SWIFT/Scripts/build_manual.py
python SWIFT/Scripts/verify_manual.py
```

Rebuilds reuse `ManualSources/page-map.json` when present. Pass `--page-map PATH` to use a map produced from a newer layout. Word can always refresh the native fields. Page image rendering is a separate required publishing check.

Foundation.Process recipes target macOS, while native iOS designs use embedded backends or supported services. Newer Swift 6.2/6.4 features, package APIs and Linux-only backend variants are labeled in the index and receive explicit compiler/SDK/host requirements when implemented.
''')


def main():
    parser=argparse.ArgumentParser();parser.add_argument('--page-map',type=Path);args=parser.parse_args()
    nodes=load_outline();write_text_outputs(nodes)
    page_map=args.page_map or ROOT/'ManualSources/page-map.json'
    pages=json.loads(page_map.read_text()) if page_map.exists() else {}
    doc=Document();configure(doc);front_matter(doc,nodes);add_toc(doc,nodes,pages);add_tree(doc,nodes);add_catalog(doc,nodes)
    sources(doc,json.loads((ROOT/'ManualSources/sources.json').read_text()))
    doc.core_properties.title='Swift Systems Architecture App Engineering and Native Server Integration Reference Manual'
    doc.core_properties.subject='Complete master index and architectural tree'
    doc.core_properties.author='';doc.core_properties.last_modified_by=''
    doc.core_properties.created=datetime(2026,11,17,tzinfo=timezone.utc);doc.core_properties.modified=datetime(2026,11,17,tzinfo=timezone.utc)
    doc.save(ROOT/'Swift_Reference_Complete.docx')
    print(json.dumps({'nodes':len(nodes),'reference_entries':sum(n['level']==4 for n in nodes),'path':str(ROOT/'Swift_Reference_Complete.docx')}))


if __name__=='__main__':main()
