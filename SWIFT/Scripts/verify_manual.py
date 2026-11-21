#!/usr/bin/env python3
"""Independent completeness, link and OOXML navigation audit for the full manual."""
from collections import Counter
import json,re,xml.etree.ElementTree as ET
from pathlib import Path
from zipfile import ZipFile
ROOT=Path(__file__).resolve().parents[1]
NS={'w':'http://schemas.openxmlformats.org/wordprocessingml/2006/main'}
W='{'+NS['w']+'}'
def main():
    nodes=json.loads((ROOT/'ManualSources/catalog.json').read_text())['nodes']
    content=json.loads((ROOT/'ManualSources/content.json').read_text())
    by_id={n['id']:n for n in nodes};counts=Counter(n['level'] for n in nodes)
    assert len(by_id)==len(nodes)==591
    assert dict(counts)=={1:5,2:22,3:95,4:469}
    assert set(content['entries'])=={n['id'] for n in nodes if n['level']==4}
    assert len(content['sections'])==22
    with ZipFile(ROOT/'Swift_Reference_Complete.docx') as package:
        xml=ET.fromstring(package.read('word/document.xml'))
        styles=ET.fromstring(package.read('word/styles.xml'))
        settings=ET.fromstring(package.read('word/settings.xml'))
    starts=xml.findall('.//w:bookmarkStart',NS);ends=xml.findall('.//w:bookmarkEnd',NS)
    names=[x.attrib[W+'name'] for x in starts]
    assert len(names)==len(set(names))
    assert {x.attrib[W+'id'] for x in starts}=={x.attrib[W+'id'] for x in ends}
    assert {n['bookmark'] for n in nodes}.issubset(names)
    assert settings.find('w:updateFields',NS).attrib[W+'val']=='true'
    instructions=' '.join(x.text or '' for x in xml.findall('.//w:instrText',NS))
    assert 'TOC \\o "1-4" \\h \\z \\u' in instructions
    refs=[r for r in xml.findall('.//w:fldSimple',NS) if r.attrib[W+'instr'].startswith('PAGEREF ')]
    assert len(refs)==len(nodes)
    pages=json.loads((ROOT/'ManualSources/page-map.json').read_text())
    expected={n['bookmark']:pages[n['id']] for n in nodes}
    assert {r.attrib[W+'instr'].split()[1] for r in refs}==set(expected)
    for r in refs:assert int(''.join(r.itertext()))==expected[r.attrib[W+'instr'].split()[1]]
    for h in xml.findall('.//w:hyperlink',NS):
        if W+'anchor' in h.attrib:assert h.attrib[W+'anchor'] in names,h.attrib
    paragraphs=xml.findall('.//w:p',NS)
    def plain(p):return ''.join(t.text or '' for t in p.findall('.//w:t',NS))
    all_text='\n'.join(plain(p) for p in paragraphs)
    headings=[]
    for p in paragraphs:
        style=p.find('w:pPr/w:pStyle',NS)
        if style is not None and style.attrib[W+'val'] in ['Heading1','Heading2','Heading3','Heading4']:
            headings.append((int(style.attrib[W+'val'][-1]),plain(p)))
    assert len(headings)==len(nodes)
    master=(ROOT/'Master_Index.md').read_text();tree=(ROOT/'Architectural_Tree.txt').read_text()
    for n,(level,text) in zip(nodes,headings):
        assert level==n['level'] and n['title'] in text,n
        assert n['status']=='generated'
        if n['parent']:assert by_id[n['parent']]['level']==n['level']-1
        assert f'id="{n["bookmark"]}"' in master
        prefix=f'Pillar {n["id"]} ' if n['level']==1 else n['id']+' '
        assert prefix in tree
        path=ROOT/n['reference_path'];assert path.is_file()
        text=path.read_text()
        for target in re.findall(r'\]\(([^)]+)\)',text):
            if '://' not in target:
                destination=target.split('#')[0]
                assert (path.parent/destination).resolve().is_file(),(path,target)
        if level==4:
            entry=content['entries'][n['id']]
            for key in ['declaration','mechanics','contract']:
                assert entry[key] and entry[key] in all_text,(n['id'],key)
    for level in range(1,5):
        heading=styles.find(f'w:style[@w:styleId="Heading{level}"]',NS)
        assert heading.find('w:pPr/w:outlineLvl',NS).attrib[W+'val']==str(level-1)
        toc=styles.find(f'w:style[@w:styleId="TOC{level}"]',NS)
        assert toc.find('w:pPr/w:tabs/w:tab',NS).attrib[W+'leader']=='dot'
    status=json.loads((ROOT/'Manual_Status.json').read_text())
    assert status['edition']=='complete-reference' and status['index_complete']
    assert all(s=='generated' for s in status['implementation_status'].values())
    assert status['platform_validation']['swift_apple']=='not_run_compiler_sdk_unavailable'
    # Every printed source line must survive in native Word text, including code comments.
    import importlib.util
    spec=importlib.util.spec_from_file_location('specs',ROOT/'ManualSources/specifications.py')
    specs=importlib.util.module_from_spec(spec);spec.loader.exec_module(specs)
    files=set(p for paths in specs.FILES.values() for p in paths)
    for source in files:
        for line in (ROOT/'Examples'/source).read_text().splitlines():
            assert not line.strip() or line.expandtabs(4) in all_text,(source,line)
    report={'pillars':5,'sections':22,'categories':95,'expanded_reference_entries':469,
            'native_toc_levels':4,'indexed_page_fields':len(refs),'bookmarks':len(names),
            'complete_source_listings':len(files),'nested_reference_pages':len(nodes)}
    (ROOT/'ManualSources/document-audit.json').write_text(json.dumps(report,indent=2)+'\n')
    print(json.dumps(report))
if __name__=='__main__':main()
