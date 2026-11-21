# Swift systems architecture complete reference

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
