# Swift systems architecture reference

The master index is complete: **5 pillars, 22 sections, 95 category clusters and 469 reference entries**.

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
