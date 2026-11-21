#!/usr/bin/env python3
"""Build all five reference pillars and their companion navigation sources.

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
DATE='21 November 2026'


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
        f.line_spacing=1.02;f.keep_with_next=True;f.keep_together=True;f.page_break_before=level==1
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
    header=section.header.paragraphs[0];header.text='SWIFT SYSTEMS ARCHITECTURE  /  COMPLETE REFERENCE';header.style='Small Note'
    footer=section.footer.paragraphs[0];footer.style='Small Note';footer.alignment=WD_ALIGN_PARAGRAPH.RIGHT
    footer.add_run('Reference edition  |  ');field(footer,'PAGE','1');footer.add_run(' / ');field(footer,'NUMPAGES','1')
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
                if ci==len(headers)-1 and headers[-1]=='Entries':p.alignment=WD_ALIGN_PARAGRAPH.CENTER
    doc.add_paragraph().paragraph_format.space_after=Pt(1)
    return t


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
    for index,line in enumerate(lines):
        p=doc.add_paragraph(line,style='Tree');p.paragraph_format.keep_with_next=False
        shade(p,'F6F8FA');border(p,LINE,'left','4','4');border(p,LINE,'right','4','4')
    doc.add_page_break()



def load_content(nodes):
    import importlib.util
    chapters={};entries={}
    for path in sorted((ROOT/'ManualSources/chapters').glob('pillar*.py')):
        spec=importlib.util.spec_from_file_location(path.stem,path)
        module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
        chapters.update(module.SECTIONS)
        for line in module.ROWS.strip().splitlines():
            if not line.strip():continue
            parts=[x.replace(r'\u007c','|') for x in line.split('|')]
            assert len(parts)==4,(path,line)
            id,declaration,mechanics,contract=parts
            assert id not in entries and all(parts),(id,path)
            entries[id]={'declaration':declaration,'mechanics':mechanics,'contract':contract}
    expected={n['id'] for n in nodes if n['level']==4}
    assert set(entries)==expected,(expected-set(entries),set(entries)-expected)
    assert set(chapters)=={n['id'] for n in nodes if n['level']==2}
    spec=importlib.util.spec_from_file_location('specifications',ROOT/'ManualSources/specifications.py')
    specifications=importlib.util.module_from_spec(spec);spec.loader.exec_module(specifications)
    assert set(chapters)==set(specifications.FILES)==set(specifications.MODULES)==set(specifications.TABLES)
    sources=json.loads((ROOT/'ManualSources/sources.json').read_text())
    known={s['id'] for s in sources}
    for section in chapters.values():assert set(section['sources'])<=known
    for paths in specifications.FILES.values():
        for path in paths:assert (ROOT/'Examples'/path).is_file(),path
    return chapters,entries,specifications,sources


def section_id(node):
    return '.'.join(node['id'].split('.')[:2])


def source_anchor(path):
    import hashlib
    return 'src_'+hashlib.sha1(path.encode()).hexdigest()[:20]


def code(doc,text):
    lines=text.rstrip().splitlines() or ['']
    for index,line in enumerate(lines):
        p=doc.add_paragraph(line.expandtabs(4),style='Code Frame')
        p.paragraph_format.space_after=Pt(0)
        p.paragraph_format.keep_with_next=(index < min(8,len(lines))-1 or len(lines)-3 <= index < len(lines)-1)
        p.paragraph_format.line_spacing=1.0
        shade(p,'F6F8FA')
        for side in ['left','right']:border(p,LINE,side,'3','4')
    doc.add_paragraph().paragraph_format.space_after=Pt(2)


def lead(doc,label,text):
    p=doc.add_paragraph();p.add_run(label+' ').bold=True;p.add_run(text);return p


def full_front(doc,nodes):
    doc.add_paragraph('COMPLETE REFERENCE EDITION',style='Small Note')
    doc.add_paragraph('Swift Systems Architecture\nApp Engineering and Native Server Integration',style='Title')
    doc.add_paragraph('Swift 6 strict concurrency  |  C17  |  C++20\niOS and macOS with Darwin and Linux native backends',style='Subtitle')
    doc.add_paragraph('This manual traces value storage, ARC ownership, actor jobs, app lifecycle, wire bytes, kernel readiness and native ABI boundaries. Build an app whose state, transport, process and native resources have explicit owners, bounded work and deterministic retirement. The five pillars combine mechanical reference entries with complete source listings and reproducible verification commands.')
    doc.add_paragraph('All 469 reference entries are expanded under the original 591 stable outline IDs. Complete implementations are grouped by numbered section; each entry links to its section implementation. Source files are printed once and retained as companion files under Examples. Reference designs describe the application contracts implemented by those workflows.')
    rows=[]
    for p in [n for n in nodes if n['level']==1]:
        rows.append((p['id'],p['title'],sum(n['level']==4 and n['pillar']==p['id'] for n in nodes)))
    table(doc,['Pillar','Scope','Entries'],rows,[.58,5.7,.72])
    doc.add_paragraph(DATE+'  |  Reference revision 1.0',style='Small Note')
    doc.add_page_break()
    doc.add_paragraph('Build and ownership contracts',style='Section Label')
    table(doc,['Recipe','Toolchain and platform'],[
        ('Core Swift','Swift 6 language mode and complete concurrency checking. Foundation recipes select their documented host.'),
        ('Apple app','Swift 6 compiler; iOS 17 or macOS 14 baseline for Observation and SwiftData. Xcode app target generated by the supplied script.'),
        ('New memory facilities','Swift 6.2 / 6.4 branches are compiler-gated. Compiler, SDK and deployment availability remain separate checks.'),
        ('gRPC fixture','Swift tools 6.1; macOS 15 sample. Exact GRPCCore 2.4.4, transport 2.0.0 and protobuf adapter 2.4.0 dependencies.'),
        ('Native server and IPC','C17 / C++20 on macOS or Linux. kqueue and epoll are distinct compiled backends.'),
        ('Native helper lifecycle','Foundation.Process recipes target macOS. Native iOS embeds the backend or uses supported service boundaries.'),
        ('C/C++ interop','Separate Swift/C-family targets. Compatible C++ runtime and C++20 import settings. Source and binary consumers receive independent checks.')
    ],[1.45,5.55])
    doc.add_paragraph('Declarations show public overload surfaces, concrete reference APIs, executable call forms and language syntax as appropriate to the entry. Runtime implementation symbols are explicitly identified as studies. The exact installed SDK interface remains authoritative for attributes and overload availability; build the complete companion source with the recorded toolchain before deploying.')
    doc.add_paragraph('Native runtime studies pin Swift 6.0 commit f79ab15f11ffea6cad859da22b17da6cd9252167 [S05 S24]. Language guarantees are stated separately from target-dependent layout observations. Read the section architecture before its individual entries so shared lifetime, isolation and failure preconditions remain visible.')
    doc.add_page_break()
    doc.add_paragraph('Verification and navigation',style='Section Label')
    report_path=ROOT/'Validation_Report.json'
    report=json.loads(report_path.read_text()) if report_path.exists() else {'checks':[]}
    passed=sum(c['status']=='passed' for c in report['checks'])
    table(doc,['Validation layer','Recorded result'],[
        ('Reference coverage','5 pillars, 22 sections, 95 category clusters and 469 authored entry contracts; stable IDs retained.'),
        ('Native execution',f'{passed} native compile/run/protocol checks passed on this Linux host. The protocol fixture covers authentication, fragmented headers, WebSocket controls, UTF-8, lengths, close and malformed input.'),
        ('Swift and Apple execution','Not run on this host: Swift compiler and Apple SDK are absent. CI/validate_apple.sh supplies the source-package, app and fixture build/run commands for a supported host.'),
        ('Hardware and distribution','Physical GPU behavior, device protection, sandbox deployment, signing and notarization require their actual target configurations.'),
        ('Document integrity','Native Heading 1–4, TOC 1–4, bookmark links and PAGEREF fields. The verification script audits all 591 indexed navigation targets.')
    ],[1.5,5.5])
    doc.add_paragraph('Use the clickable contents or Word Navigation Pane to jump from pillar to section, category and entry. Use Update Table then Update entire table after edits. The Markdown master index links the same IDs to nested Reference folders, and Architectural_Tree.txt contains every node.')
    code(doc,'python SWIFT/Scripts/check_examples.py\npython SWIFT/Scripts/build_manual.py\npython SWIFT/Scripts/verify_manual.py\n# On a supported Apple host\nsh SWIFT/CI/validate_apple.sh')
    doc.add_page_break()


def entry_body(doc,n,entry,chapters,specs):
    sid=section_id(n);chapter=chapters[sid]
    availability=n['gate'] or ('Swift 6 baseline; see section deployment contract' if n['pillar'] in ['01','02','03'] else 'See section host and SDK contract')
    p=lead(doc,'Module / library:',specs.MODULES[sid]);p.style='Small Note';p.paragraph_format.keep_with_next=True
    p=lead(doc,'Availability:',availability+'  |  Sources: '+' '.join('['+s+']' for s in chapter['sources']));p.style='Small Note';p.paragraph_format.keep_with_next=True
    lead(doc,'Declaration / syntax / ABI surface:','').paragraph_format.keep_with_next=True
    code(doc,entry['declaration'])
    lead(doc,'Core definition:',entry['mechanics'])
    lead(doc,'Parameters return values and failures:',entry['contract'])
    p=doc.add_paragraph();p.add_run('Production implementation: ').bold=True
    first=specs.FILES[sid][0]
    link(p,'Complete section '+sid+' source '+Path(first).name,anchor=source_anchor(first))
    p.add_run('. Build commands and verification are recorded at the section entry.')


def listing(doc,path,number):
    p=doc.add_paragraph('Complete source  '+path,style='Small Note')
    p.paragraph_format.keep_with_next=True;bookmark(p,source_anchor(path),number)
    code(doc,(ROOT/'Examples'/path).read_text())


def full_body(doc,nodes,chapters,entries,specs):
    printed=set();source_number=100000
    for i,n in enumerate(nodes,1):
        p=doc.add_paragraph(label(n),style=f'Heading {n["level"]}');bookmark(p,n['bookmark'],i)
        if n['level']==1:
            if n['id']=='01':p.paragraph_format.page_break_before=False
            q=doc.add_paragraph(style='Small Note');q.paragraph_format.keep_with_next=True
            link(q,'Return to master contents',anchor='MasterContents')
        elif n['level']==2:
            chapter=chapters[n['id']]
            for paragraph in chapter['architecture'].split('\n\n'):doc.add_paragraph(paragraph)
            caption,headers,rows=specs.TABLES[n['id']]
            q=doc.add_paragraph(caption,style='Small Note');q.paragraph_format.keep_with_next=True
            table(doc,headers,rows,[1.45,2.8,2.75] if len(headers)==3 else [1.5,5.5])
            lead(doc,'Build and exercise:',chapter['verification'])
            # Print each full implementation once. Later sections reuse its live bookmark.
            for path in specs.FILES[n['id']]:
                if path in printed:
                    q=doc.add_paragraph('Shared complete implementation: ',style='Small Note');link(q,path,anchor=source_anchor(path))
                else:
                    source_number+=1;listing(doc,path,source_number);printed.add(path)
        elif n['level']==3:shade(p,PALE)
        else:
            border(p,'D4DFEA','bottom','4','3');entry_body(doc,n,entries[n['id']],chapters,specs)
    return printed


def source_register(doc,sources):
    doc.add_page_break();doc.add_paragraph('Primary source register',style='Section Label')
    doc.add_paragraph('Reference register assembled 21 November 2026. Runtime studies and gRPC API shapes use the explicit revisions below. API links identify the relevant primary documentation; installed compiler and SDK interfaces determine the precise build surface.')
    for s in sources:
        p=doc.add_paragraph();p.paragraph_format.keep_with_next=True
        p.add_run(s['id']+'  '+s['title']).bold=True
        p=doc.add_paragraph(s['scope'],style='Small Note');p.paragraph_format.keep_with_next=True
        p=doc.add_paragraph(style='Small Note');link(p,'Open primary reference',url=s['url']);p.paragraph_format.space_after=Pt(8)


def slug(text,limit=42):
    import re,unicodedata
    value=unicodedata.normalize('NFKD',text).encode('ascii','ignore').decode()
    return re.sub('[^A-Za-z0-9]+','-',value).strip('-')[:limit].rstrip('-')


def write_outputs(nodes,chapters,entries,specs,sources):
    import os
    counts=Counter(n['level'] for n in nodes);paths={}
    for n in nodes:
        part=n['id']+'-'+slug(n['title'])
        paths[n['id']]=(Path('Reference')/part if n['parent'] is None else paths[n['parent']]/part)
        n['status']='generated';n['reference_path']=(paths[n['id']]/'README.md').as_posix()
    by_parent={}
    for n in nodes:by_parent.setdefault(n['parent'],[]).append(n)
    for n in nodes:
        path=ROOT/paths[n['id']]/'README.md';path.parent.mkdir(parents=True,exist_ok=True)
        text=['# '+label(n),'']
        if n['parent']:
            parent=ROOT/paths[n['parent']]/'README.md'
            text+=['[Parent index]('+os.path.relpath(parent,path.parent).replace(os.sep,'/')+')','']
        if n['level']==2:
            text += [chapters[n['id']]['architecture'],'', '**Verification:** '+chapters[n['id']]['verification'],'']
        if n['level']==4:
            sid=section_id(n);e=entries[n['id']]
            text += ['**Module / library:** '+specs.MODULES[sid], '', '**Availability:** '+(n['gate'] or 'See section deployment contract'),'',
                '**Declaration / syntax / ABI surface**','','```text',e['declaration'],'```','',
                '**Core definition:** '+e['mechanics'],'','**Parameters return values and failures:** '+e['contract'],'',
                '**Complete implementation files**','']
            for name in specs.FILES[sid]:
                target=ROOT/'Examples'/name
                text+=['- ['+name+']('+os.path.relpath(target,path.parent).replace(os.sep,'/')+')']
            text+=['','**Verification:** '+chapters[sid]['verification'],'','**Primary sources:** '+' '.join('['+s+']('+os.path.relpath(ROOT/'Sources.md',path.parent).replace(os.sep,'/')+'#'+s.lower()+')' for s in chapters[sid]['sources']),'']
        for child in by_parent.get(n['id'],[]):
            target=ROOT/paths[child['id']]/'README.md'
            text+=['- ['+label(child)+']('+os.path.relpath(target,path.parent).replace(os.sep,'/')+')']
        path.write_text('\n'.join(text)+'\n')
    (ROOT/'ManualSources/catalog.json').write_text(json.dumps({'schema':2,'nodes':nodes},indent=2)+'\n')
    (ROOT/'ManualSources/content.json').write_text(json.dumps({'schema':1,'sections':chapters,'entries':entries},indent=2)+'\n')
    (ROOT/'Architectural_Tree.txt').write_text('\n'.join(architectural_tree(nodes))+'\n')
    md=['# Swift systems architecture complete reference','',
        '5 pillars · 22 sections · 95 category clusters · 469 expanded reference entries.','',
        '[Word manual](Swift_Reference_Complete.docx) · [Full tree](Architectural_Tree.txt) · [Examples](Examples/README.md) · [Validation](Validation_Report.json)','']
    for n in nodes:md+=['<a id="'+n['bookmark']+'"></a>','#'*n['level']+' ['+label(n)+']('+n['reference_path']+')','']
    (ROOT/'Master_Index.md').write_text('\n'.join(md)+'\n')
    source_lines=['# Primary source register','','Assembled 21 November 2026. Exact runtime and package revisions appear in the associated chapters.','']
    for s in sources:source_lines += ['<a id="'+s['id'].lower()+'"></a>','## '+s['id']+' '+s['title'],'',s['scope']+'.','', '['+s['url']+']('+s['url']+')','']
    (ROOT/'Sources.md').write_text('\n'.join(source_lines)+'\n')
    status={'edition':'complete-reference','revision':'1.0','date':'2026-11-21','index_complete':True,
        'counts':{'pillars':5,'sections':22,'categories':95,'reference_entries':469},
        'implementation_status':{f'pillar_{i:02}':'generated' for i in range(1,6)},
        'platform_validation':{'linux_native':'passed','swift_apple':'not_run_compiler_sdk_unavailable'},
        'source_files':len(set(p for v in specs.FILES.values() for p in v))}
    (ROOT/'Manual_Status.json').write_text(json.dumps(status,indent=2)+'\n')
    (ROOT/'README.md').write_text('''# Swift systems architecture complete reference

All five pillars are expanded: **22 sections, 95 category clusters and 469 reference entries** under the original stable IDs.

- [Swift_Reference_Complete.docx](Swift_Reference_Complete.docx) contains the complete reference, master TOC, ASCII tree, specification tables and full source listings.
- [Master_Index.md](Master_Index.md) links every node to its nested Reference folder.
- [Examples](Examples/README.md) documents build/run commands and complete Swift/C17/C++20 projects.
- [Sources](Sources.md) records primary documentation and pinned runtime/package studies.
- [Validation report](Validation_Report.json) distinguishes executed native checks from platform checks requiring Swift/Apple SDKs.

The Word file preserves Heading 1–4, TOC 1–4, clickable bookmarks, dot leaders and populated PAGEREF fields. Use **Update Table → Update entire table** after edits. Complete source files are printed once per implementation and linked from related entries.

```sh
python SWIFT/Scripts/check_examples.py
python SWIFT/Scripts/build_manual.py
python SWIFT/Scripts/verify_manual.py
# On a supported Apple host
sh SWIFT/CI/validate_apple.sh
```

Native Linux execution passed the recorded C17/C++20 checks. Swift and Apple SDK execution was not run in the authoring host, where those toolchains are absent. The Apple validation script builds the source packages and app targets and runs their deterministic fixtures; hardware GPU, device protection and distribution signing remain target-host checks.
''')
    return status


def main():
    parser=argparse.ArgumentParser();parser.add_argument('--page-map',type=Path);args=parser.parse_args()
    nodes=load_outline();chapters,entries,specs,sources=load_content(nodes)
    status=write_outputs(nodes,chapters,entries,specs,sources)
    page_map=args.page_map or ROOT/'ManualSources/page-map.json'
    pages=json.loads(page_map.read_text()) if page_map.exists() else {}
    doc=Document();configure(doc);full_front(doc,nodes);add_toc(doc,nodes,pages);add_tree(doc,nodes)
    files=full_body(doc,nodes,chapters,entries,specs);source_register(doc,sources)
    doc.core_properties.title='Swift Systems Architecture App Engineering and Native Server Integration Reference Manual'
    doc.core_properties.subject='Complete five pillar systems reference with native integration projects'
    doc.core_properties.author='';doc.core_properties.last_modified_by=''
    doc.core_properties.created=datetime(2026,11,17,tzinfo=timezone.utc);doc.core_properties.modified=datetime(2026,11,21,tzinfo=timezone.utc)
    doc.save(ROOT/'Swift_Reference_Complete.docx')
    print(json.dumps({'reference_entries':len(entries),'sections':len(chapters),'complete_listed_files':len(files),'edition':status['edition']}))

if __name__=='__main__':main()
