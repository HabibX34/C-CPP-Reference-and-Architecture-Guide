//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Win32 overlapped named pipe and mapping
//! ============================================================================
/// Target  Windows
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// One overlapped read succeeds, a second is cancelled and drained, and a mapped view is checked.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#include "win_handle.hpp"
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <string>

class Operation {
  public:
    OVERLAPPED ov{};
    explicit Operation(HANDLE pipe)
        : pipe_(pipe), event_(CreateEventW(nullptr, TRUE, FALSE, nullptr)) {
        if (!event_)
            win_error("CreateEventW");
        ov.hEvent = event_.get();
    }
    ~Operation() {
        if (outstanding) {
            CancelIoEx(pipe_, &ov);
            DWORD ignored{};
            GetOverlappedResult(pipe_, &ov, &ignored, TRUE);
        }
    }
    Operation(const Operation &) = delete;
    bool outstanding = false;

  private:
    HANDLE pipe_;
    Handle event_;
};

DWORD complete(HANDLE port, Operation &op, DWORD expected_error = ERROR_SUCCESS) {
    DWORD n{};
    ULONG_PTR key{};
    OVERLAPPED *got{};
    const BOOL ok = GetQueuedCompletionStatus(port, &n, &key, &got, 3000);
    const DWORD code = ok ? ERROR_SUCCESS : GetLastError();
    if (got != &op.ov || key != 1)
        throw std::runtime_error("completion identity");
    op.outstanding = false;
    if (code != expected_error)
        win_error("operation result", code);
    return n;
}

int main() try {
    const auto name = L"\\\\.\\pipe\\ccref-" + std::to_wstring(GetCurrentProcessId());
    Handle server(CreateNamedPipeW(
        name.c_str(), PIPE_ACCESS_DUPLEX | FILE_FLAG_OVERLAPPED | FILE_FLAG_FIRST_PIPE_INSTANCE,
        PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_REJECT_REMOTE_CLIENTS, 1, 4096, 4096, 0,
        nullptr));
    if (!server)
        win_error("CreateNamedPipeW");
    Handle port(CreateIoCompletionPort(server.get(), nullptr, 1, 1));
    if (!port)
        win_error("CreateIoCompletionPort");
    Operation connection(server.get());
    if (ConnectNamedPipe(server.get(), &connection.ov)) {
        connection.outstanding = true;
    } else {
        const DWORD code = GetLastError();
        if (code == ERROR_IO_PENDING)
            connection.outstanding = true;
        else if (code != ERROR_PIPE_CONNECTED)
            win_error("ConnectNamedPipe", code);
        else
            throw std::runtime_error("unexpected prior client");
    }
    Handle client(CreateFileW(name.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr, OPEN_EXISTING,
                              0, nullptr));
    if (!client)
        win_error("pipe client");
    complete(port.get(), connection);
    DWORD n{};
    if (!WriteFile(client.get(), "x", 1, &n, nullptr) || n != 1)
        win_error("client write");
    char byte{};
    {
        Operation read(server.get());
        if (!ReadFile(server.get(), &byte, 1, nullptr, &read.ov) &&
            GetLastError() != ERROR_IO_PENDING)
            win_error("ReadFile");
        read.outstanding = true;
        if (complete(port.get(), read) != 1 || byte != 'x')
            return 1;
    }
    {
        Operation pending(server.get());
        if (ReadFile(server.get(), &byte, 1, nullptr, &pending.ov)) {
            pending.outstanding = true;
            throw std::runtime_error("expected pending read");
        }
        if (GetLastError() != ERROR_IO_PENDING)
            win_error("pending read");
        pending.outstanding = true;
        if (!CancelIoEx(server.get(), &pending.ov))
            win_error("CancelIoEx");
        complete(port.get(), pending, ERROR_OPERATION_ABORTED);
    }
    Handle mapping(
        CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, 4096, nullptr));
    if (!mapping)
        win_error("CreateFileMappingW");
    void *view = MapViewOfFile(mapping.get(), FILE_MAP_WRITE, 0, 0, 4096);
    if (!view)
        win_error("MapViewOfFile");
    std::memcpy(view, "ok", 2);
    const bool valid = std::memcmp(view, "ok", 2) == 0;
    if (!UnmapViewOfFile(view))
        win_error("UnmapViewOfFile");
    return valid ? 0 : 1;
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
