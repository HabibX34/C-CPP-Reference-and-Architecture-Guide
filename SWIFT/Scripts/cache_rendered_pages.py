#!/usr/bin/env python3
"""Cache native TOC pages from a rendered PDF outline; never guess page values."""
import argparse,json
from pathlib import Path
import fitz
ROOT=Path(__file__).resolve().parents[1]
def main():
 p=argparse.ArgumentParser();p.add_argument('pdf',type=Path);args=p.parse_args()
 nodes=json.loads((ROOT/'ManualSources/catalog.json').read_text())['nodes']
 document=fitz.open(args.pdf);outline=document.get_toc()
 assert len(outline)==len(nodes),(len(outline),len(nodes))
 pages={}
 for node,(level,title,page) in zip(nodes,outline):
  assert level==node['level'] and node['id'] in title,(node,title)
  pages[node['id']]=page
 target=ROOT/'ManualSources/page-map.json'
 old=json.loads(target.read_text()) if target.exists() else {}
 changed=sum(old.get(k)!=v for k,v in pages.items())
 target.write_text(json.dumps(pages,indent=2)+'\n')
 print(json.dumps({'pages':len(document),'outline_targets':len(outline),'cache_changes':changed}))
if __name__=='__main__':main()
