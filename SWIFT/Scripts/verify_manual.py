#!/usr/bin/env python3
"""Verify native Word navigation and index coverage without modifying files."""
from collections import Counter
import json
from pathlib import Path
import re
from zipfile import ZipFile
import xml.etree.ElementTree as ET

ROOT=Path(__file__).resolve().parents[1]
NS={'w':'http://schemas.openxmlformats.org/wordprocessingml/2006/main'}
W='{'+NS['w']+'}'


def main():
    catalog=json.loads((ROOT/'ManualSources/catalog.json').read_text())['nodes']
    by_id={n['id']:n for n in catalog};assert len(by_id)==len(catalog)
    counts=Counter(n['level'] for n in catalog)
    assert counts[1]==5 and counts[2]==22 and counts[3]==95 and counts[4]==469,counts
    for n in catalog:
        if n['parent'] is not None:
            assert n['parent'] in by_id,n
            assert by_id[n['parent']]['level']==n['level']-1,n
    with ZipFile(ROOT/'Swift_Reference_Complete.docx') as package:
        xml=ET.fromstring(package.read('word/document.xml'))
        styles=ET.fromstring(package.read('word/styles.xml'))
        settings=ET.fromstring(package.read('word/settings.xml'))
    starts=xml.findall('.//w:bookmarkStart',NS);ends=xml.findall('.//w:bookmarkEnd',NS)
    names=[x.attrib[W+'name'] for x in starts]
    assert len(names)==len(set(names))==len(catalog)+1
    assert {x.attrib[W+'id'] for x in starts}=={x.attrib[W+'id'] for x in ends}
    assert {n['bookmark'] for n in catalog}.issubset(names)
    assert settings.find('w:updateFields',NS).attrib[W+'val']=='true'
    instructions=' '.join(x.text or '' for x in xml.findall('.//w:instrText',NS))
    assert 'TOC \\o "1-4" \\h \\z \\u' in instructions
    refs=xml.findall('.//w:fldSimple',NS)
    page_refs=[r for r in refs if r.attrib[W+'instr'].startswith('PAGEREF ')]
    assert len(page_refs)==len(catalog)
    anchors={r.attrib[W+'instr'].split()[1] for r in page_refs}
    assert anchors=={n['bookmark'] for n in catalog}
    cached_pages=json.loads((ROOT/'ManualSources/page-map.json').read_text())
    expected_pages={n['bookmark']:cached_pages[n['id']] for n in catalog}
    for ref in page_refs:
        anchor=ref.attrib[W+'instr'].split()[1]
        assert int(''.join(ref.itertext()))==expected_pages[anchor],anchor
    for h in xml.findall('.//w:hyperlink',NS):
        if W+'anchor' in h.attrib:assert h.attrib[W+'anchor'] in names,h.attrib
    headings=[]
    for p in xml.findall('.//w:p',NS):
        s=p.find('w:pPr/w:pStyle',NS)
        if s is not None and s.attrib[W+'val'] in ['Heading1','Heading2','Heading3','Heading4']:
            headings.append((int(s.attrib[W+'val'][-1]),''.join(p.itertext())))
    assert len(headings)==len(catalog)
    for (level,text),node in zip(headings,catalog):
        assert level==node['level'] and node['title'] in text,(node,text)
    for level in range(1,5):
        heading=styles.find(f'w:style[@w:styleId="Heading{level}"]',NS)
        assert heading.find('w:pPr/w:outlineLvl',NS).attrib[W+'val']==str(level-1)
        toc=styles.find(f'w:style[@w:styleId="TOC{level}"]',NS)
        assert toc is not None and toc.find('w:pPr/w:tabs/w:tab',NS).attrib[W+'leader']=='dot'
    markdown=(ROOT/'Master_Index.md').read_text();tree=(ROOT/'Architectural_Tree.txt').read_text()
    for n in catalog:
        assert f'id="{n["bookmark"]}"' in markdown,n['id']
        prefix=f'Pillar {n["id"]} ' if n['level']==1 else n['id']+' '
        assert prefix in tree,n['id']
    status=json.loads((ROOT/'Manual_Status.json').read_text())
    assert status['index_complete'] and status['edition']=='master-index'
    assert all(s=='awaiting_explicit_generation_command' for s in status['implementation_status'].values())
    print(json.dumps({'pillars':counts[1],'sections':counts[2],'categories':counts[3],
                      'entries':counts[4],'bookmarks':len(starts),'page_reference_fields':len(page_refs),
                      'native_toc_levels':4,'implementation_bodies_generated':0}))


if __name__=='__main__':main()
