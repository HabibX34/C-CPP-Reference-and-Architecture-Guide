//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [2.03.30] GetQueuedCompletionStatus — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: One overlapped read succeeds, a second is cancelled and drained, and a mapped view
/// is checked.
/// Expected result: One overlapped read succeeds, a second is cancelled and drained, and a mapped
/// view is checked.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/win_ipc/main.cpp
/// Platform: Windows
/// Build target: guide_2_03_30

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
            /// [2.03.31] CancelIoEx: Requests cancellation of matching pending operations. Completion can
            /// still succeed if the operation finishes first.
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
    //# [2.03.30] GetQueuedCompletionStatus: Dequeues a completion or waits for a timeout. Failure
    //# with a nonnull operation identifies a completed operation that failed.
    const BOOL ok = GetQueuedCompletionStatus(port, &n, &key, &got, 3000);
    const DWORD code = ok ? ERROR_SUCCESS : GetLastError();
    if (got != &op.ov || key != 1)
        throw std::runtime_error("completion identity");
    op.outstanding = false;
    if (code != expected_error)
        win_error("operation result", code);
    return n;
}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() try {
    const auto name = L"\\\\.\\pipe\\ccref-" + std::to_wstring(GetCurrentProcessId());
    /// [2.03.06] CreateNamedPipeW: Creates a server-side named pipe instance. Mode configures access,
    /// buffering, transmission type and connection behavior.
    Handle server(CreateNamedPipeW(
        name.c_str(), PIPE_ACCESS_DUPLEX | FILE_FLAG_OVERLAPPED | FILE_FLAG_FIRST_PIPE_INSTANCE,
        PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_REJECT_REMOTE_CLIENTS, 1, 4096, 4096, 0,
        nullptr));
    if (!server)
        win_error("CreateNamedPipeW");
    /// [2.03.29] CreateIoCompletionPort: Creates an IOCP or associates an overlapped handle with an
    /// existing port. Completion packets carry the key and operation pointer.
    Handle port(CreateIoCompletionPort(server.get(), nullptr, 1, 1));
    if (!port)
        win_error("CreateIoCompletionPort");
    Operation connection(server.get());
    /// [2.03.07] ConnectNamedPipe: Accepts a client for a named pipe instance. A client can connect
    /// between server creation and this call.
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
        /// [2.03.16] CreateFileMappingW: Creates a mapping object backed by a file or the paging file. A
        /// mapping handle and a mapped view have distinct lifetimes.
        CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, 4096, nullptr));
    if (!mapping)
        win_error("CreateFileMappingW");
    /// [2.03.17] MapViewOfFile: Maps a view of the object into process virtual address space. Offset
    /// alignment follows the system allocation granularity.
    void *view = MapViewOfFile(mapping.get(), FILE_MAP_WRITE, 0, 0, 4096);
    if (!view)
        win_error("MapViewOfFile");
    std::memcpy(view, "ok", 2);
    const bool valid = std::memcmp(view, "ok", 2) == 0;
    /// [2.03.18] UnmapViewOfFile: Removes a view from this process. Other processes and mapping
    /// handles can keep the backing object alive.
    if (!UnmapViewOfFile(view))
        win_error("UnmapViewOfFile");
    return valid ? 0 : 1;
/// Stack unwinding releases RAII owners before this error reaches the console.
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
