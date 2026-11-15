//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! ONNX C API and CPU or provider tensor execution
//! ============================================================================
/// Target  Windows, Linux and macOS · matching ONNX Runtime 1.22 package
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// The generated model returns its four input floats through normal Run and I/O binding. Provider
/// flags require matching build exports, headers and runtime libraries.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>
#include <string_view>

void varint(std::string &out, std::uint64_t n) {
    while (n >= 128) {
        out.push_back(static_cast<char>((n & 127) | 128));
        n >>= 7;
    }
    out.push_back(static_cast<char>(n));
}
void integer(std::string &out, unsigned field, std::uint64_t value) {
    varint(out, field * 8);
    varint(out, value);
}
void message(std::string &out, unsigned field, std::string_view bytes) {
    varint(out, field * 8 + 2);
    varint(out, bytes.size());
    out.append(bytes);
}
std::string value(std::string_view name) {
    std::string shape, tensor, type, info;
    for (unsigned extent : {1, 4}) {
        std::string dim;
        integer(dim, 1, extent);
        message(shape, 1, dim);
    }
    integer(tensor, 1, 1); // FLOAT
    message(tensor, 2, shape);
    message(type, 1, tensor);
    message(info, 1, name);
    message(info, 2, type);
    return info;
}
/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main(int argc, char **argv) {
    if (argc != 2)
        return 2;
    std::string node, graph, opset, model;
    message(node, 1, "x");
    message(node, 2, "y");
    message(node, 4, "Identity");
    message(graph, 1, node);
    message(graph, 2, "reference_identity");
    message(graph, 11, value("x"));
    message(graph, 12, value("y"));
    integer(opset, 2, 13);
    integer(model, 1, 8);
    message(model, 2, "ccref");
    message(model, 7, graph);
    message(model, 8, opset);
    std::ofstream out(argv[1], std::ios::binary | std::ios::trunc);
    out.write(model.data(), static_cast<std::streamsize>(model.size()));
    out.close();
    return out ? 0 : 1;
}
