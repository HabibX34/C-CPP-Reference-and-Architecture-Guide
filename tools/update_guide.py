#!/usr/bin/env python3
"""Rebuild the index and complete later-domain listings from the curated workflows.

The JSON catalog owns IDs and contracts; Guide/Examples owns shared workflows.
Foundation programs are edited in their indexed folders. Generated later-domain
programs are complete source listings, so opening an entry never hides its main
program behind an include of a .cpp file.
"""
from __future__ import annotations

import argparse
import json
import os
from pathlib import Path
import re
import textwrap
import xml.etree.ElementTree as ET
import zipfile

ROOT = Path(__file__).resolve().parents[1]
CATALOG = ROOT / "Guide/guide-index.json"


def comment(text: str, marker: str = "///") -> str:
    return "\n".join(marker + (" " + line if line else "")
                     for paragraph in text.splitlines() or [""]
                     for line in textwrap.wrap(paragraph, 94, break_long_words=False,
                                               break_on_hyphens=False) or [""])


def write(path: str, text: str) -> None:
    target = ROOT / path
    target.parent.mkdir(parents=True, exist_ok=True)
    contents=text.rstrip()+"\n"
    if not target.exists() or target.read_text(encoding='utf-8')!=contents:
        target.write_text(contents, encoding="utf-8")


def header(title: str) -> str:
    return ("//! " + "=" * 76 + "\n//! C AND C++ REFERENCE GUIDE\n//! " + title +
            "\n//! " + "=" * 76 + "\n")


# Explicit spellings for conceptual index labels and APIs reached through adapters.
EVIDENCE = {
    "3.03.09": "ParseInput", "3.04.01": "command", "3.04.02": "command",
    "3.04.03": "command", "3.05.01": "ShellFunctionWriter",
    "3.05.02": "ShellFunctionWriter", "3.05.03": "ShellFunctionWriter",
    "3.05.04": "ShellFunctionWriter", "3.05.05": "ShellFunctionWriter",
    "3.05.06": "PosixShortcutInstaller", "3.05.07": "ShellIntegrationTests",
    "4.05.07": "QSystemTrayIcon", "4.05.09": "GlobalShortcuts",
    "5.03.15": "CreateCpu", "5.03.16": "AppendExecutionProvider_CUDA",
    "5.03.17": "OrtSessionOptionsAppendExecutionProvider_DML",
    "5.03.18": "OrtSessionOptionsAppendExecutionProvider_CoreML",
    "5.04.08": "GgufModelManifest", "5.04.09": "OnnxModelManifest",
    "7.03.17": "VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR",
}

WORKFLOW_NOTES = {
    "stdlib_fs": "Use a fresh fixture directory. The program writes a four-byte record, inspects it, publishes it by rename and removes its own files. A filesystem path is lexical data until an operation uses it.",
    "posix_files": "Descriptors own kernel references. Retry interrupted I/O where appropriate, handle short transfers and synchronize the staged file before publishing its name. A successful rename alone does not promise crash durability.",
    "win_files": "Wide paths cross the Win32 boundary. The Handle owner closes each kernel handle. Flush the replacement before publishing it; a flush and a namespace replacement have separate failure states.",
    "win_launch": "The parent drains stdout and stderr concurrently so a full pipe cannot deadlock the child. Only the explicitly listed child handles are inherited. A Job object bounds the process lifetime; readers join before their buffers are consumed.",
    "posix_spawn_pipes": "File actions construct the child's descriptor table before exec. Close unused pipe ends in both processes or EOF will never arrive. argv is an argument vector, with no shell expansion.",
    "posix_ipc": "The pipe-only test exercises readiness without requiring a Unix socket. The full mode adds Unix sockets and shared memory. epoll is Linux-specific; kqueue is the macOS/BSD path. Each object is unlinked or closed by its owner.",
    "plugins": "Resolve a versioned C ABI table rather than a C++ class. Validate its size and function pointers before calling. Destroy plugin-owned objects before unloading the module that contains their code.",
    "crt_pipes": "popen and _popen create a shell-connected stream; their calls are synchronous at the caller. Waiting on pclose can block. Use the explicit asynchronous process runner for cancellation and independent stdin, stdout and stderr.",
    "shortcut_model": "A navigation action must run inside the current shell to change that shell's directory. Validate shortcut names before rendering code, keep program arguments separate, and use an install receipt to detect conflicting edits.",
    "cmd_install": "Preview is the default test mode. The command builder quotes a constrained absolute macro-file path. Installation owns one HKCU AutoRun value and refuses to replace a foreign value. DOSKEY macros expand in interactive CMD; cmd.exe /d bypasses AutoRun.",
    "sdl_window": "Initialize SDL on the UI thread, route events by window ID, and destroy textures and renderers before their windows. The worker posts a UI task; the UI thread owns window operations. Dirty state prevents unnecessary redraws.",
    "imgui_overlay": "Process every SDL event before starting the next ImGui frame. Pair Begin with End even when Begin returns false. Render draw data before presenting, and destroy backend state before the ImGui context.",
    "win_tray": "WndProc handles messages on the UI thread. Keep the tray icon data and its owner window alive, handle taskbar recreation, and remove the icon and hotkey before window teardown. GetMessageW has error, quit and message states.",
    "qt_tray": "QApplication owns the GUI event loop. QObject parent ownership handles widgets and actions. A tray is optional at runtime; QSystemTrayIcon delegates to the platform integration, including StatusNotifierItem when supported by the Linux desktop.",
    "http_inference": "JSON serialization and parsing allocate; they are not zero-overhead operations. Keep the request bytes alive through curl_easy_perform. The write callback receives arbitrary byte fragments, not complete SSE records, and must not throw through libcurl's C stack.",
    "llama_native": "Load a pinned-compatible model and context, apply the chat template, tokenize the resulting text, then decode prompt and generated batches. The sampler chain owns added samplers. Keep the model alive longer than the context and release both before the backend.",
    "onnx_inference": "The array backing a non-owning tensor must outlive Run. Shape, element count, dtype and memory location are separate contracts. CPU is the default provider; CUDA, DirectML and CoreML branches require matching enabled provider libraries.",
    "tensor_infer": "Check shape products before allocation. TensorView borrows bytes; TensorBuffer owns storage. A device lease pins its owner until completion. The manifest validators demonstrate metadata validation rather than cryptographic file verification.",
    "cpu_tensor": "Tensor storage owns contiguous memory; views retain shape and strides. Matrix dimensions are M by K times K by N. Stable log-sum-exp and softmax subtract the maximum before exponentiating to avoid overflow.",
    "autodiff": "The tape records scalar operations in forward order and accumulates derivatives in reverse order. Clear gradients between optimization steps. A finite-difference comparison checks the derivative independently of the backpropagation implementation.",
    "dense_models": "Training updates every learnable parameter from a bounded fixture. Training-only dropout changes the forward pass; evaluation disables it. Report task metrics in addition to the loss so a decreasing objective is not mistaken for correct classification.",
    "vision": "Image layout and convolution dimensions are explicit. The backward pass accumulates overlapping contributions. Crop randomness is seeded for reproducibility. Detection metrics are evaluated on matched boxes and labels, separate from image classification.",
    "language": "Split documents before building counts or vocabulary to avoid evaluation leakage. BPE token IDs and merges must be saved together. Bound sampling temperature and probability mass; a next-token model is trained on shifted targets.",
    "transformer": "This is a small educational decoder trained on a deterministic fixture. It demonstrates embeddings, positional rotation, causal attention, normalization, an MLP, optimization, checkpointing and generation. Its scale does not establish real-world language-model quality.",
    "gpu_core": "This workflow is a CPU execution model of GPU ownership, budgets and fences. It validates contracts before selecting a native backend. It does not measure GPU speed. A submitted command retains its buffers until its completion future resolves.",
    "cuda_gemm": "Allocate device buffers and associate cuBLAS with the same stream as the copies and kernel. The tiled kernel handles edge tiles. CUDA events measure device work; host enqueue time alone is not GPU execution time. Validate the GPU result against the CPU reference.",
    "vulkan_gemm": "Choose a compute queue and supported memory type, bind buffers, create descriptors and a compute pipeline, then record dispatch and synchronization. Host visibility and execution order are distinct. The optional presentation path also needs a compatible surface and swapchain.",
    "metal_gemm": "Objective-C++ expresses Metal's retained object ownership. Encode computation into a command buffer, commit it, and observe completion before reading shared output or recycling resources. MPSMatrixMultiplication is the optimized library alternative to the sample shader.",
    "SDL_gpu": "SDL's GPU backend still requires backend-compatible shader binaries. Encode compute and render passes in order, end each pass, acquire a swapchain texture and submit. Resource bindings, shader metadata and dispatch dimensions must match the compiled shaders.",
}


def token(entry: dict) -> str:
    return EVIDENCE.get(entry["id"], entry["title"].split("::")[-1])


CPP_CHUNKS = r'R"([^ ()\\\t\r\n]{0,16})\(.*?\)\1"|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|//[^\n]*|/\*.*?\*/'


def cpp_code_only(text: str) -> str:
    """Mask comments and string literals without turning URL text into comments."""
    return re.sub(CPP_CHUNKS, lambda m: "\n" * m.group().count("\n") + " ", text,
                  flags=re.S)


def cpp_without_comments(text: str) -> str:
    return re.sub(CPP_CHUNKS, lambda m: (' ' if m.group().startswith(('//','/*')) else m.group()),
                  text, flags=re.S)


def annotate(code: str, entries: list[dict], focus: str | None = None) -> str:
    """Add ownership/API notes at actual source lines; never alter instructions."""
    result = []
    seen = set()
    lines = code.splitlines()
    for index, line in enumerate(lines):
        stripped = line.lstrip()
        indent = line[:len(line)-len(stripped)]
        if not stripped.startswith(("//", "/*", "*", "#")):
            for e in entries:
                key = token(e)
                if e["id"] in seen or not re.search(r'(?<![\w$])'+re.escape(key)+r'(?![\w])', line):
                    continue
                # Descriptions are attached once at the first declaration or use.
                seen.add(e["id"])
                marker = "//#" if e["id"] == focus else "///"
                note = f'[{e["id"]}] {e["title"]}: {e["definition"]}'
                result.extend(indent+x for x in comment(note, marker).splitlines())
            if re.match(r'(int (w?main)\(|int main\()', stripped):
                result.append(indent+'/// Entry point: zero means success; nonzero reports usage or a failed contract.')
            elif stripped.startswith('} catch (const std::exception'):
                result.append(indent+'/// Stack unwinding releases RAII owners before this error reaches the console.')
            elif 'std::move(' in stripped and not stripped.startswith('return'):
                result.append(indent+'/// std::move permits ownership transfer; the receiving operation performs the move.')
        result.append(line)
    return "\n".join(result) + "\n"


def source_body(text: str) -> str:
    lines = text.splitlines()
    while lines and (not lines[0].strip() or lines[0].lstrip().startswith('//')):
        lines.pop(0)
    return '\n'.join(lines) + '\n'


def rewrite_includes(code: str, source: str, destination: str) -> str:
    def replace(match):
        filename = match.group(1)
        if filename.endswith('.moc'):
            return '#include "'+Path(destination).stem+'.moc"'
        target = ROOT / source
        included = target.parent / filename
        if not included.exists():
            return match.group(0)
        relative = os.path.relpath(included, (ROOT/destination).parent).replace(os.sep, '/')
        return '#include "'+relative+'"'
    return re.sub(r'#include "([^"\n]+)"', replace, code)


def ref_text(entry: dict) -> str:
    text = header(f'[{entry["id"]}] {entry["title"]}')
    text += comment('Index category: '+entry['category'])+'\n'
    text += comment('Header / Library: '+entry['header'])+'\n'
    text += '\n//! Signature / Prototype\n'
    text += '\n'.join('/// '+s for s in entry['signature'])+'\n'
    text += '\n//! Definition and cost\n'+comment(entry['definition'])+'\n'
    text += '\n//! Parameters, return value and failure states\n'
    text += '\n'.join(comment(s) for s in entry['contract'])+'\n'
    text += '\n//! Platform and build\n'+comment(entry['platform'])+'\n'
    text += comment('From the repository root: cmake --build build --target '+entry['target'])+'\n'
    text += '//# Complete program: '+entry['program']+'\n'
    if 'native_script' in entry:
        text += '//# Native shell companion: '+entry['native_script']+'\n'
        text += comment('The C++ program displays the native script. Execute that companion in the named shell to exercise shell-specific builtins in their own process.')+'\n'
    if entry['id']=='3.04.03':
        text += comment('DOSKEY expansion is supplied in macros.txt. A child process cannot change its parent shell directory; type the macro in interactive CMD.')+'\n'
    if entry['id'] in ['3.04.01','3.04.02','3.04.03']:
        text += '//# Interactive CMD companion: '+entry['path']+'/Example.cmd\n'
    if entry['id']=='4.05.07':
        text += comment('Qt owns the StatusNotifierItem integration. This listing uses QSystemTrayIcon rather than implementing that D-Bus protocol itself; availability is checked at runtime.')+'\n'
    if entry['id']=='3.03.06':
        text += comment('Set-Alias is demonstrated by the explicit -SessionAlias switch. Dot-source the script to retain a session function and alias; persistent navigation is rendered into the profile by the installer.')+'\n'
    for extra in json.loads(CATALOG.read_text()).get('extra_examples',[]):
        if extra['entry']==entry['id']:
            text += '//# Additional example: '+extra['file']+'\n'
    return text


def example_prefix(e: dict) -> str:
    text=header(f'[{e["id"]}] {e["title"]} — complete worked example')
    text+=comment('Read Reference.cpp for the exact declaration, parameters and error contract.')+'\n'
    if 'lab' in e:
        text+=comment('Workflow: '+WORKFLOW_NOTES.get(e['lab'],e['expected']))+'\n'
        text+=comment('Expected result: '+e['expected'])+'\n'
        text+=comment('The surrounding APIs are kept here so this entry includes complete initialization, useful work and cleanup. The //# focus note marks this entry inside that workflow.')+'\n'
        text+=comment('Maintained workflow source: '+e['source'])+'\n'
    text+=comment('Platform: '+e['platform'])+'\n'
    text+=comment('Build target: '+e['target'])+'\n'
    if e.get('requires'):
        text+=comment('Required build switch: '+e['requires'])+'\n'
    text+='\n'
    return text


def native_script_example(e: dict, entries: list[dict]) -> None:
    source = 'Guide/Examples/'+e['lab']+'/install'+('.ps1' if e['lab']=='powershell_profile' else '.sh')
    if e['id']=='3.05.07':
        source='Guide/Examples/posix_rc/check.sh'
        write(e['path']+'/install.sh',(ROOT/'Guide/Examples/posix_rc/install.sh').read_text())
    script=(ROOT/source).read_text()
    write(e['native_script'],script)
    # This preview cannot accidentally edit a profile simply by running a lesson.
    program=example_prefix(e)
    program+=comment('This C++ view emits the exact native companion. Run the .ps1 or .sh file with the documented arguments when studying the shell operations themselves.')+'\n'
    program+='#include <iostream>\n#include <string_view>\n\n'
    program+='int main() {\n'
    program+='    /// A raw string preserves shell quotes, dollar signs and newlines verbatim.\n'
    program+='    constexpr std::string_view script = R"GUIDE_NATIVE('+script+')GUIDE_NATIVE";\n'
    program+='    /// Writing a recipe is a preview; the native shell is responsible for executing it.\n'
    program+='    std::cout << script;\n    return std::cout ? 0 : 1;\n}\n'
    write(e['program'],program)


def generate(catalog: dict) -> None:
    entries=catalog['entries'];by_lab={}
    labs={lab['key']:lab for lab in catalog['labs']}
    for e in entries:
        if 'lab' in e:by_lab.setdefault(e['lab'],[]).append(e)
    for e in entries:
        write(e['reference'],ref_text(e))
        if 'lab' not in e:
            # Foundation sources are maintained directly in their final indexed folders.
            continue
        if 'native_script' in e:
            native_script_example(e,by_lab[e['lab']]);continue
        code=source_body((ROOT/e['source']).read_text())
        # Keep each entry folder independently readable and compilable. In
        # particular, template algorithms and RAII owners live beside its main.
        for original in labs[e['lab']]['files']:
            if original==e['source'] or Path(original).name=='CMakeLists.txt':
                continue
            if Path(original).suffix not in ['.hpp','.h','.c','.cpp','.comp','.vert','.frag','.metal','.txt']:
                continue
            destination=e['path']+'/'+Path(original).name
            contents=(ROOT/original).read_text()
            if Path(original).suffix in ['.hpp','.h','.c','.cpp']:
                contents=annotate(contents,by_lab[e['lab']],e['id'])
            write(destination,contents)
        code=annotate(code,by_lab[e['lab']],e['id'])
        write(e['program'],example_prefix(e)+code)
        if e['lab']=='cmd_install':
            write(e['path']+'/macros.txt',(ROOT/'Guide/Examples/cmd_install/macros.txt').read_text())
            recipes={
                '3.04.01':'@echo off\nrem Open a new interactive CMD with AutoRun disabled.\n"%SystemRoot%\\System32\\cmd.exe" /d /k\n',
                '3.04.02':'@echo off\nrem Load the sibling macro file into this interactive console session.\ndoskey /macrofile="%~dp0macros.txt"\n',
                '3.04.03':'@echo off\nrem Run in an existing CMD; /d changes both drive and directory.\nrem Replace this fixture path with an existing project directory.\ncd /d "C:\\Dev\\Project"\n',
            }
            if e['id'] in recipes:write(e['path']+'/Example.cmd',recipes[e['id']])

    index=header('Complete index — one folder for every numeric prefix')
    index+=comment('The folder nesting follows the dotted IDs. Markdown navigation is in Guide/README.md. Every entry has Reference.cpp and a complete program in its own folder.')+'\n'
    for n in catalog['nodes']:
        index+='\n//! ['+n['id']+'] '+n['title']+'\n//# '+n['path']+'/README.md\n'
        for e in entries:
            if e['parent']==n['id']:
                index+='\n/// ['+e['id']+'] '+e['title']+'\n//# '+e['reference']+'\n//# '+e['program']+'\n'
    write('Guide/00-Index.cpp',index)
    root=['# Guide index','','Folders follow the dotted IDs: every prefix is a directory, and each complete ID has its own reference and complete program. The padding in IDs such as `1.01.01` preserves the original document numbering.','','| Domain | Open |','| --- | --- |']
    for n in catalog['nodes']:
        if n['parent'] is None:root.append(f'| {n["id"]}. {n["title"]} | [Browse]({n["path"].removeprefix("Guide/")}/README.md) |')
    root+=['','Use [00-Index.cpp](00-Index.cpp) for the editor index and [guide-index.json](guide-index.json) for machine-readable IDs, paths and platform requirements. Each entry’s `Reference.cpp` links to its example.','',
           'Build an entry with `cmake --build build --target guide_7_01_05`, or select one later-domain entry during configuration with `-DGUIDE_INDEX_ID=7.01.05`. Optional SDK examples still require the switches in [Examples/README.md](Examples/README.md).','',
           'Each later-domain listing retains its full workflow so resource setup and cleanup are visible together. Edit the maintained workflow in `Examples/`, then run `python tools/update_guide.py` to synchronize those complete listings. Foundation sources live directly in their indexed entry folders. Native C11, CUDA, Objective-C++ and shell examples retain the file extension required by their toolchain.']
    write('Guide/README.md','\n'.join(root))
    for n in catalog['nodes']:
        parent_link='../../README.md' if n['parent'] else '../README.md'
        rows=[f'# [{n["id"]}] {n["title"]}','','[Back to guide index]('+parent_link+')','']
        if n['parent'] is None:
            rows+=['[Architecture notes](00-Architecture.cpp)','','| ID | Topic |','| --- | --- |']
            for child in catalog['nodes']:
                if child['parent']==n['id']:rows.append(f'| {child["id"]} | [{child["title"]}]({Path(child["path"]).name}/README.md) |')
            if n['id']=='1':rows+=['','[Adapted prerequisite lessons](00-Language-Basics)']
        else:
            rows+=['[Overview](00-Overview.cpp)','','| ID | API / component | Reference | Complete program | Build target |','| --- | --- | --- | --- | --- |']
            for e in entries:
                if e['parent']!=n['id']:continue
                name=Path(e['path']).name
                rows.append(f'| {e["id"]} | {e["title"]} | [Read]({name}/Reference.cpp) | [Open]({name}/{Path(e["program"]).name}) | `{e["target"]}` |')
        write(n['path']+'/README.md','\n'.join(rows))
    cmake=['# Generated by tools/update_guide.py from Guide/guide-index.json.',
           'include(${CMAKE_CURRENT_LIST_DIR}/IndexExamplesHelpers.cmake)','']
    for e in entries:
        if 'lab' not in e:
            continue
        cmake += [f'if({e["condition"]})',
                  f'    guide_index_example("{e["id"]}" "{e["program"].removeprefix("Guide/")}" "{e["prototype"]}")']
        if e['test']:
            tail=(' ARGS '+e['test_args']) if e['test_args'] else ''
            cmake.append('    guide_test('+e['target']+tail+')')
        cmake += ['endif()','']
    cmake += ['if(GUIDE_INDEX_ID AND GUIDE_BUILD_INDEX_EXAMPLES)',
              '    get_property(selected GLOBAL PROPERTY GUIDE_SELECTED_INDEX_BUILT)',
              '    if(NOT selected)',
              '        message(FATAL_ERROR "GUIDE_INDEX_ID=${GUIDE_INDEX_ID} is unknown, belongs to foundations, or needs a platform/SDK option that is not enabled. See Guide/Examples/README.md.")',
              '    endif()', 'endif()']
    for extra in catalog.get('extra_examples',[]):
        cmake += [f'guide_example({extra["target"]} 20 "{extra["file"].removeprefix("Guide/")}")',
                  f'guide_test({extra["target"]})']
    write('Guide/cmake/IndexExamples.cmake','\n'.join(cmake))


def check(catalog: dict) -> None:
    entries=catalog['entries'];assert len(entries)==catalog['entry_count']==585
    ids={e['id'] for e in entries};assert len(ids)==len(entries)
    nodes={n['id']:n for n in catalog['nodes']}
    # Verify coverage against the source document, independently of our JSON count.
    with zipfile.ZipFile(ROOT/catalog['source_document']) as package:
        document=ET.fromstring(package.read('word/document.xml'))
    ns={'w':'http://schemas.openxmlformats.org/wordprocessingml/2006/main'}
    source_ids={}
    for paragraph in document.findall('.//w:p',ns):
        value=''.join(paragraph.itertext())
        found=re.fullmatch(r'\[([1-7]\.\d+\.\d+)\] (.+)',value)
        if found:source_ids[found[1]]=found[2]
    assert source_ids=={e['id']:e['title'] for e in entries},'Source document/index IDs differ'
    for n in nodes.values():
        if n['parent'] is not None:
            assert n['id'].rsplit('.',1)[0]==n['parent'],n['id']
            assert Path(n['path']).parent==Path(nodes[n['parent']]['path']),n['id']
        assert (ROOT/n['path']/'README.md').is_file(),n['path']
    for e in entries:
        assert e['id'].rsplit('.',1)[0]==e['parent'],e['id']
        assert Path(e['path']).parent==Path(nodes[e['parent']]['path']),e['id']
        assert Path(e['path']).name.startswith(e['id']+'-'),e['id']
        assert (ROOT/e['reference']).is_file() and (ROOT/e['program']).is_file(),e['id']
        assert f'[{e["id"]}] {e["title"]}' in (ROOT/e['reference']).read_text(),e['id']
        if 'lab' in e:
            assert '#include "' not in (ROOT/e['program']).read_text() or not re.search(r'#include "[^"\n]*\.cpp"',(ROOT/e['program']).read_text()),e['id']
            # Compare executable tokens with the maintained workflow. Comments and
            # local include paths may differ; no generated program may lose code.
            if 'native_script' not in e:
                normalize=lambda s: re.sub(r'\s+','',cpp_without_comments(re.sub(r'#include "[^"\n]+"','#include "LOCAL"',source_body(s))))
                assert normalize((ROOT/e['program']).read_text())==normalize((ROOT/e['source']).read_text()),e['id']
            # Require executable code or a native companion, rather than a name
            # appearing only in documentation, for each later-domain entry.
            native=e.get('native_script')
            if native:
                evidence=(ROOT/native).read_text()
            else:
                sources=[ROOT/e['program'],*(ROOT/e['path']).glob('*.hpp'),*(ROOT/e['path']).glob('*.h')]
                evidence='\n'.join(cpp_code_only(p.read_text()) for p in sources)
            if e['id']=='4.05.09':
                # This API is a D-Bus interface string, not a C++ identifier.
                evidence='\n'.join(l for l in (ROOT/e['program']).read_text().splitlines() if not l.lstrip().startswith('//'))
            assert token(e) in evidence,(e['id'],'No code evidence for indexed API')
        for p in [e['reference'],e['program']]:
            text=(ROOT/p).read_text()
            assert not any(line.lstrip().startswith('//') and line.endswith('\\') for line in text.splitlines()),p
            for included in re.findall(r'^#include "([^"\n]+)"',text,re.M):
                if included.endswith('.moc'):
                    continue  # Qt AUTOMOC produces this file in the build directory.
                assert ((ROOT/p).parent/included).exists(),(p,included)
    # Readable Markdown links are part of the delivered navigation, not just IDs.
    for p in [ROOT/'README.md',* (ROOT/'Guide').rglob('README.md')]:
        for link in re.findall(r'\]\(([^)]+)\)',p.read_text()):
            if '://' not in link and not link.startswith('#'):
                assert (p.parent/link.split('#')[0]).exists(),(str(p),link)
    for extra in catalog.get('extra_examples',[]):
        assert extra['entry'] in ids and (ROOT/extra['file']).exists(),extra
    print(f'Validated all {len(nodes)} category folders and {len(entries)} indexed references/programs.')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--check',action='store_true',help='Verify hierarchy, code preservation and links without writing files')
    args=parser.parse_args()
    catalog=json.loads(CATALOG.read_text())
    if not args.check:generate(catalog)
    check(catalog)
