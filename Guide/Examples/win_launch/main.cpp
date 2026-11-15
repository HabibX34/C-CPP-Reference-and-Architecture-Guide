//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Async Win32 subprocess runner and launch tests
//! ============================================================================
/// Target  Windows 10 or newer · current SDK
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// The default test checks stdout, stderr, difficult argv quoting and Job timeout. The optional
/// mode invokes the PowerShell installer in preview.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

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
struct CancellationPolicy {
    std::chrono::milliseconds timeout{5000};
    std::size_t bytes_per_output{65536};
    std::stop_token stop;
};
struct ProcessSpec {
    std::filesystem::path executable;
    std::vector<std::wstring> arguments;
    std::string input;
    std::filesystem::path cwd;
    CancellationPolicy policy;
};
struct ProcessResult {
    DWORD exit_code{};
    bool timed_out{}, cancelled{}, truncated{};
    std::string out, err;
};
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
struct CmdEscaper {
    static std::vector<std::wstring> echo_ready() {
        return {L"/d", L"/s", L"/c", L"echo READY"};
    }
};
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
        if (!CreatePipe(&r, &w, &attributes, 0))
            win_error("CreatePipe");
        read = Handle(r);
        write = Handle(w);
        const auto parent = child_reads ? w : r;
        if (!SetHandleInformation(parent, HANDLE_FLAG_INHERIT, 0))
            win_error("SetHandleInformation");
    }
};

class AttributeList {
  public:
    explicit AttributeList(std::array<HANDLE, 3> &child) {
        SIZE_T bytes{};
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
        if (!UpdateProcThreadAttribute(list, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, child.data(),
                                       sizeof child, nullptr, nullptr)) {
            const auto error = GetLastError();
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
        STARTUPINFOEXW startup{};
        startup.StartupInfo.cb = sizeof startup;
        startup.StartupInfo.dwFlags = STARTF_USESTDHANDLES;
        startup.StartupInfo.hStdInput = child[0];
        startup.StartupInfo.hStdOutput = child[1];
        startup.StartupInfo.hStdError = child[2];
        startup.lpAttributeList = attributes.list;

        Handle job(CreateJobObjectW(nullptr, nullptr));
        if (!job)
            win_error("CreateJobObjectW");
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION limit{};
        limit.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        if (!SetInformationJobObject(job.get(), JobObjectExtendedLimitInformation, &limit,
                                     sizeof limit))
            win_error("set Job policy");
        PROCESS_INFORMATION info{};
        if (!CreateProcessW(spec.executable.c_str(), command.data(), nullptr, nullptr, TRUE,
                            EXTENDED_STARTUPINFO_PRESENT | CREATE_SUSPENDED, nullptr,
                            spec.cwd.empty() ? nullptr : spec.cwd.c_str(), &startup.StartupInfo,
                            &info))
            win_error("CreateProcessW");
        Handle process(info.hProcess), primary(info.hThread);
        if (!AssignProcessToJobObject(job.get(), process.get())) {
            const auto code = GetLastError();
            TerminateProcess(process.get(), 1);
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
            out_reader = std::jthread([h = std::move(output.read), &out, &spec] {
                drain(h.get(), out, spec.policy.bytes_per_output);
            });
            err_reader = std::jthread([h = std::move(error.read), &err, &spec] {
                drain(h.get(), err, spec.policy.bytes_per_output);
            });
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
        result.out = std::move(out.bytes);
        result.err = std::move(err.bytes);
        result.truncated = out.truncated || err.truncated;
        return result;
    }
};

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
        const auto result = AsyncProcessRunner::start({argv[2], std::move(args), {}, {}, {}}).get();
        std::cout << result.out;
        std::cerr << result.err;
        return !result.cancelled && !result.timed_out && result.exit_code == 0 ? 0 : 1;
    }
    const auto self = std::filesystem::absolute(argv[0]);
    ProcessSpec echo{self, {L"child", L"", L"a b\\\"c\\"}, "sample\n", {}, {}};
    const auto first = AsyncProcessRunner::start(std::move(echo)).get();
    if (first.exit_code || first.timed_out || first.truncated || first.out != "sample\r\n" ||
        first.err != "child stderr\r\n")
        return 1;
    ProcessSpec timeout{self, {L"sleep"}, {}, {}, {100ms, 1024, {}}};
    if (!AsyncProcessRunner::start(std::move(timeout)).get().timed_out)
        return 1;
    wchar_t directory[MAX_PATH]{};
    const auto n = GetSystemDirectoryW(directory, MAX_PATH);
    if (!n || n >= MAX_PATH)
        win_error("GetSystemDirectoryW");
    const auto cmd = std::filesystem::path(directory) / L"cmd.exe";
    ProcessSpec shell{cmd, CmdEscaper::echo_ready(), {}, {}, {}};
    const auto result = AsyncProcessRunner::start(std::move(shell)).get();
    return result.exit_code == 0 && result.out.starts_with("READY") ? 0 : 1;
} catch (const std::exception &error) {
    std::cerr << error.what() << '\n';
    return 1;
}
