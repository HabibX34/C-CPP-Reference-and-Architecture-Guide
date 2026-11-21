//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.01.08] PROC_THREAD_ATTRIBUTE_HANDLE_LIST — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: The parent drains stdout and stderr concurrently so a full pipe cannot deadlock the
/// child. Only the explicitly listed child handles are inherited. A Job object bounds the process
/// lifetime; readers join before their buffers are consumed.
/// Expected result: The default test checks stdout, stderr, difficult argv quoting and Job
/// timeout. The optional mode invokes the PowerShell installer in preview.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/win_launch/main.cpp
/// Platform: Windows 10 or newer · current SDK
/// Build target: guide_3_01_08

#include "win_handle.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <exception>
#include <filesystem>
#include <future>
#include <iostream>
#include <stdexcept>
#include <stop_token>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

using namespace std::chrono_literals;
/// [3.01.19] CancellationPolicy: Carries the wall-time limit, output byte budget and a
/// cooperative stop token. The supervising loop observes cancellation while the I/O workers
/// drain.
struct CancellationPolicy {
    std::chrono::milliseconds timeout{5000};
    std::size_t bytes_per_output{65536};
    std::stop_token stop;
};
/// [3.01.16] ProcessSpec: Carries an executable, arguments, input bytes, optional cwd and
/// cancellation policy as separate fields. The default environment is inherited by explicit
/// policy.
struct ProcessSpec {
    std::filesystem::path executable;
    std::vector<std::wstring> arguments;
    std::string input;
    std::filesystem::path cwd;
    CancellationPolicy policy;
};
/// [3.01.17] ProcessResult: Owns exit status, termination reason and bounded stdout and stderr
/// captured by dedicated drainers.
struct ProcessResult {
    DWORD exit_code{};
    bool timed_out{}, cancelled{}, truncated{};
    std::string out, err;
};
/// [3.01.20] WindowsArgvEncoder: Encodes one argument for the Microsoft CRT-style parser.
/// Backslashes preceding quotes or the final closing quote are escaped according to that grammar.
struct WindowsArgvEncoder {
    static std::wstring encode(std::wstring_view arg) {
        if (arg.find(L'\0') != arg.npos)
            throw std::invalid_argument("argument NUL");
        if (!arg.empty() && arg.find_first_of(L" \t\"") == arg.npos)
            return std::wstring(arg);
        std::wstring result(1, L'"');
        std::size_t slashes = 0;
        for (wchar_t c : arg) {
            if (c == L'\\') {
                ++slashes;
                continue;
            }
            result.append(c == L'"' ? 2 * slashes + 1 : slashes, L'\\');
            result.push_back(c);
            slashes = 0;
        }
        result.append(2 * slashes, L'\\');
        result.push_back(L'"');
        return result;
    }
};
/// [3.01.21] CmdEscaper: Constructs an argument sequence for a fixed CMD command. The example
/// uses an allowlisted operation with /d.
struct CmdEscaper {
    static std::vector<std::wstring> echo_ready() {
        return {L"/d", L"/s", L"/c", L"echo READY"};
    }
};
/// [3.01.22] PowerShellInvocation: Constructs argv for a trusted script file using NoProfile,
/// NonInteractive and File. Structured process arguments reach the host before PowerShell binds
/// script parameters.
struct PowerShellInvocation {
    static std::vector<std::wstring> file(const std::filesystem::path &script,
                                          const std::vector<std::wstring> &args) {
        if (!script.is_absolute())
            throw std::invalid_argument("absolute script required");
        std::vector<std::wstring> result{L"-NoProfile", L"-NonInteractive", L"-File",
                                         script.native()};
        result.insert(result.end(), args.begin(), args.end());
        return result;
    }
};

struct Pipe {
    Handle read, write;
    explicit Pipe(bool child_reads) {
        SECURITY_ATTRIBUTES attributes{sizeof attributes, nullptr, TRUE};
        HANDLE r{}, w{};
        /// [2.03.01] CreatePipe: Creates the two endpoints of an anonymous pipe. The size hint does not
        /// establish a protocol or an exact capacity guarantee.
        if (!CreatePipe(&r, &w, &attributes, 0))
            win_error("CreatePipe");
        read = Handle(r);
        write = Handle(w);
        const auto parent = child_reads ? w : r;
        /// [2.03.02] SetHandleInformation: Updates selected handle flags, including inheritance. It
        /// changes the handle entry in the caller's process.
        if (!SetHandleInformation(parent, HANDLE_FLAG_INHERIT, 0))
            win_error("SetHandleInformation");
    }
};

class AttributeList {
  public:
    explicit AttributeList(std::array<HANDLE, 3> &child) {
        SIZE_T bytes{};
        /// [3.01.09] InitializeProcThreadAttributeList: Sizes and initializes a caller-owned opaque
        /// attribute buffer. The initial null-buffer call is a sizing probe.
        if (InitializeProcThreadAttributeList(nullptr, 1, 0, &bytes) ||
            GetLastError() != ERROR_INSUFFICIENT_BUFFER || bytes == 0)
            throw std::runtime_error("attribute sizing");
        memory_ = HeapAlloc(GetProcessHeap(), 0, bytes);
        if (!memory_)
            throw std::bad_alloc();
        list = static_cast<LPPROC_THREAD_ATTRIBUTE_LIST>(memory_);
        if (!InitializeProcThreadAttributeList(list, 1, 0, &bytes)) {
            const auto error = GetLastError();
            HeapFree(GetProcessHeap(), 0, memory_);
            win_error("InitializeProcThreadAttributeList", error);
        }
        //# [3.01.08] PROC_THREAD_ATTRIBUTE_HANDLE_LIST: Selects an explicit array of inheritable handles
        //# for the child. It limits this launch's inheritance independently of unrelated inheritable
        //# handles in the parent.
        /// [3.01.10] UpdateProcThreadAttribute: Associates the specified startup attribute with
        /// caller-owned value storage.
        if (!UpdateProcThreadAttribute(list, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, child.data(),
                                       sizeof child, nullptr, nullptr)) {
            const auto error = GetLastError();
            /// [3.01.11] DeleteProcThreadAttributeList: Destroys the initialized list's internal state. It
            /// leaves responsibility for freeing the backing allocation with the caller.
            DeleteProcThreadAttributeList(list);
            HeapFree(GetProcessHeap(), 0, memory_);
            win_error("UpdateProcThreadAttribute", error);
        }
    }
    AttributeList(const AttributeList &) = delete;
    ~AttributeList() {
        DeleteProcThreadAttributeList(list);
        HeapFree(GetProcessHeap(), 0, memory_);
    }
    LPPROC_THREAD_ATTRIBUTE_LIST list{};

  private:
    void *memory_{};
};

struct Capture {
    std::string bytes;
    bool truncated{};
    std::exception_ptr failure;
};
void drain(HANDLE handle, Capture &result, std::size_t limit) noexcept {
    try {
        std::array<char, 4096> bytes;
        for (;;) {
            DWORD n{};
            if (!ReadFile(handle, bytes.data(), static_cast<DWORD>(bytes.size()), &n, nullptr)) {
                const auto code = GetLastError();
                if (code == ERROR_BROKEN_PIPE || code == ERROR_HANDLE_EOF)
                    break;
                win_error("read pipe", code);
            }
            if (!n)
                break;
            const auto take = (std::min)(static_cast<std::size_t>(n), limit - result.bytes.size());
            result.bytes.append(bytes.data(), take);
            result.truncated |= take != n;
        }
    } catch (...) {
        result.failure = std::current_exception();
    }
}
void feed(HANDLE handle, std::string_view data, std::exception_ptr &failure) noexcept {
    try {
        while (!data.empty()) {
            DWORD n{};
            const auto chunk = static_cast<DWORD>((std::min)(data.size(), std::size_t{4096}));
            if (!WriteFile(handle, data.data(), chunk, &n, nullptr)) {
                const auto code = GetLastError();
                if (code == ERROR_BROKEN_PIPE || code == ERROR_NO_DATA)
                    return;
                win_error("write pipe", code);
            }
            if (!n)
                throw std::runtime_error("pipe write made no progress");
            data.remove_prefix(n);
        }
    } catch (...) {
        failure = std::current_exception();
    }
}

/// [3.01.18] AsyncProcessRunner: Starts suspended, assigns a kill-on-close Job, resumes, feeds
/// stdin and drains both outputs independently. Worker ownership bridges blocking pipe
/// operations.
struct AsyncProcessRunner {
    static std::future<ProcessResult> start(ProcessSpec spec) {
        return std::async(std::launch::async, [spec = std::move(spec)] { return run(spec); });
    }
    static ProcessResult run(const ProcessSpec &spec) {
        if (!spec.executable.is_absolute() || (!spec.cwd.empty() && !spec.cwd.is_absolute()) ||
            spec.cwd.native().find(L'\0') != std::wstring::npos || spec.policy.timeout <= 0ms ||
            spec.policy.timeout > 1h || spec.policy.bytes_per_output > 8 * 1024 * 1024 ||
            spec.input.size() > 8 * 1024 * 1024)
            throw std::invalid_argument("invalid process specification");
        std::wstring command = WindowsArgvEncoder::encode(spec.executable.native());
        for (const auto &arg : spec.arguments) {
            if (arg.size() >= 32767 || command.size() >= 32767)
                throw std::length_error("command line");
            command += L' ';
            command += WindowsArgvEncoder::encode(arg);
        }
        if (command.size() >= 32767)
            throw std::length_error("command line");
        if (spec.policy.stop.stop_requested()) {
            ProcessResult result;
            result.cancelled = true;
            return result;
        }

        Pipe input(true), output(false), error(false);
        std::array<HANDLE, 3> child{input.read.get(), output.write.get(), error.write.get()};
        AttributeList attributes(child);
        /// [3.01.07] STARTUPINFOEXW: Extends startup information with a process/thread attribute list.
        /// The base structure carries redirected standard handles.
        STARTUPINFOEXW startup{};
        startup.StartupInfo.cb = sizeof startup;
        startup.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
        startup.StartupInfo.hStdInput = child[0];
        startup.StartupInfo.hStdOutput = child[1];
        startup.StartupInfo.hStdError = child[2];
        startup.lpAttributeList = attributes.list;

        /// [2.02.18] CreateJobObjectW: Creates or opens a Job object used to manage a set of processes.
        /// An unnamed job avoids a named-object lookup.
        Handle job(CreateJobObjectW(nullptr, nullptr));
        if (!job)
            win_error("CreateJobObjectW");
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION limit{};
        limit.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        if (!SetInformationJobObject(job.get(), JobObjectExtendedLimitInformation, &limit,
                                     sizeof limit))
            win_error("set Job policy");
        PROCESS_INFORMATION info{};
        /// [2.02.01] CreateProcessW: Creates a process and primary thread. The system can modify the
        /// command-line buffer. The new process parses its own command line.
        /// [3.01.06] CreateProcessW: Launches the chosen program with redirected standard handles and a
        /// constrained inherited-handle set in this runner.
        if (!CreateProcessW(spec.executable.c_str(), command.data(), nullptr, nullptr, TRUE,
                            EXTENDED_STARTUPINFO_PRESENT | CREATE_SUSPENDED, nullptr,
                            spec.cwd.empty() ? nullptr : spec.cwd.c_str(), &startup.StartupInfo,
                            &info))
            win_error("CreateProcessW");
        Handle process(info.hProcess), primary(info.hThread);
        /// [2.02.19] AssignProcessToJobObject: Associates a process with a Job. Nested jobs and process
        /// restrictions can affect assignment.
        if (!AssignProcessToJobObject(job.get(), process.get())) {
            const auto code = GetLastError();
            TerminateProcess(process.get(), 1);
            /// [2.02.06] WaitForSingleObject: Waits for a waitable handle's state or a deadline. A signaled
            /// process handle indicates termination.
            WaitForSingleObject(process.get(), INFINITE);
            win_error("AssignProcessToJobObject", code);
        }
        input.read.reset();
        output.write.reset();
        error.write.reset();

        Capture out, err;
        std::exception_ptr input_failure;
        std::jthread out_reader, err_reader, writer;
        ProcessResult result;
        try {
            out.bytes.reserve(spec.policy.bytes_per_output);
            err.bytes.reserve(spec.policy.bytes_per_output);
            /// std::move permits ownership transfer; the receiving operation performs the move.
            out_reader = std::jthread([h = std::move(output.read), &out, &spec] {
                drain(h.get(), out, spec.policy.bytes_per_output);
            });
            /// std::move permits ownership transfer; the receiving operation performs the move.
            err_reader = std::jthread([h = std::move(error.read), &err, &spec] {
                drain(h.get(), err, spec.policy.bytes_per_output);
            });
            /// std::move permits ownership transfer; the receiving operation performs the move.
            writer = std::jthread([h = std::move(input.write), &input_failure, &spec]() mutable {
                feed(h.get(), spec.input, input_failure);
                h.reset();
            });
            const auto deadline = std::chrono::steady_clock::now() + spec.policy.timeout;
            if (ResumeThread(primary.get()) == DWORD(-1))
                win_error("ResumeThread");
            for (;;) {
                const DWORD waited = WaitForSingleObject(process.get(), 10);
                if (waited == WAIT_OBJECT_0)
                    break;
                if (waited != WAIT_TIMEOUT)
                    win_error("wait process");
                result.cancelled = spec.policy.stop.stop_requested();
                result.timed_out = std::chrono::steady_clock::now() >= deadline;
                if (result.cancelled || result.timed_out) {
                    if (!TerminateJobObject(job.get(), 1))
                        win_error("terminate Job");
                    if (WaitForSingleObject(process.get(), INFINITE) != WAIT_OBJECT_0)
                        win_error("wait terminated process");
                    break;
                }
            }
            /// [2.02.07] GetExitCodeProcess: Reads the process exit status, or STILL_ACTIVE while it is
            /// executing.
            if (!GetExitCodeProcess(process.get(), &result.exit_code))
                win_error("GetExitCodeProcess");
            job.reset(); // Quiesce descendants before joining the pipe workers.
            out_reader.join();
            err_reader.join();
            writer.join();
        } catch (...) {
            job.reset();
            throw;
        }
        for (const auto &failure : {out.failure, err.failure, input_failure})
            if (failure)
                std::rethrow_exception(failure);
        /// std::move permits ownership transfer; the receiving operation performs the move.
        result.out = std::move(out.bytes);
        /// std::move permits ownership transfer; the receiving operation performs the move.
        result.err = std::move(err.bytes);
        result.truncated = out.truncated || err.truncated;
        return result;
    }
};

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int wmain(int argc, wchar_t **argv) try {
    if (argc > 1 && std::wstring_view(argv[1]) == L"child") {
        std::string input;
        std::getline(std::cin, input);
        std::cout << input << '\n';
        std::cerr << "child stderr\n";
        return argc == 4 && std::wstring_view(argv[2]).empty() &&
                       std::wstring_view(argv[3]) == L"a b\\\"c\\"
                   ? 0
                   : 2;
    }
    if (argc > 1 && std::wstring_view(argv[1]) == L"sleep") {
        Sleep(30000);
        return 0;
    }
    if (argc == 6 && std::wstring_view(argv[1]) == L"ps-preview") {
        const auto script = std::filesystem::absolute(argv[3]);
        auto args = PowerShellInvocation::file(
            script, {L"-Action", L"Preview", L"-Directory", argv[4], L"-ProfilePath", argv[5]});
        /// std::move permits ownership transfer; the receiving operation performs the move.
        const auto result = AsyncProcessRunner::start({argv[2], std::move(args), {}, {}, {}}).get();
        std::cout << result.out;
        std::cerr << result.err;
        return !result.cancelled && !result.timed_out && result.exit_code == 0 ? 0 : 1;
    }
    const auto self = std::filesystem::absolute(argv[0]);
    ProcessSpec echo{self, {L"child", L"", L"a b\\\"c\\"}, "sample\n", {}, {}};
    /// std::move permits ownership transfer; the receiving operation performs the move.
    const auto first = AsyncProcessRunner::start(std::move(echo)).get();
    if (first.exit_code || first.timed_out || first.truncated || first.out != "sample\r\n" ||
        first.err != "child stderr\r\n")
        return 1;
    ProcessSpec timeout{self, {L"sleep"}, {}, {}, {100ms, 1024, {}}};
    /// std::move permits ownership transfer; the receiving operation performs the move.
    if (!AsyncProcessRunner::start(std::move(timeout)).get().timed_out)
        return 1;
    wchar_t directory[MAX_PATH]{};
    const auto n = GetSystemDirectoryW(directory, MAX_PATH);
    if (!n || n >= MAX_PATH)
        win_error("GetSystemDirectoryW");
    const auto cmd = std::filesystem::path(directory) / L"cmd.exe";
    ProcessSpec shell{cmd, CmdEscaper::echo_ready(), {}, {}, {}};
    /// std::move permits ownership transfer; the receiving operation performs the move.
    const auto result = AsyncProcessRunner::start(std::move(shell)).get();
    return result.exit_code == 0 && result.out.starts_with("READY") ? 0 : 1;
/// Stack unwinding releases RAII owners before this error reaches the console.
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
