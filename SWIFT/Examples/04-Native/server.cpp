//! ============================================================================
//! SWIFT SYSTEMS REFERENCE | AUTHENTICATED LOOPBACK HTTP AND WEBSOCKET SERVER
//! Build: c++ -std=c++20 -O2 -Wall -Wextra -Wpedantic server.cpp -o server
//! Linux uses epoll; macOS uses kqueue. No external HTTP/TLS library required.
//! ============================================================================
#include <algorithm>
#include <array>
#include <bit>
#include <cerrno>
#include <chrono>
#include <csignal>
#include <cstdint>
#include <cstring>
#include <fcntl.h>
#include <iomanip>
#include <iostream>
#include <map>
#include <netinet/in.h>
#include <sstream>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <unistd.h>
#include <utility>
#include <vector>
#if defined(__APPLE__)
#include <sys/event.h>
#else
#include <sys/epoll.h>
#endif

namespace {
using Clock = std::chrono::steady_clock;
constexpr std::size_t maximum = 1U << 20;
volatile std::sig_atomic_t stopping = 0;
void stop(int) { stopping = 1; }
struct FD {
    int value = -1;
    explicit FD(int fd = -1) : value(fd) {}
    ~FD() { if (value >= 0) ::close(value); }
    FD(const FD&) = delete;
    FD& operator=(const FD&) = delete;
    FD(FD&& other) noexcept : value(std::exchange(other.value, -1)) {}
};
void require(bool success, const char* operation) {
    if (!success) throw std::runtime_error(std::string(operation) + ": " + std::strerror(errno));
}
void configure(int fd) {
    const int status = ::fcntl(fd, F_GETFL);
    require(status >= 0 && ::fcntl(fd, F_SETFL, status | O_NONBLOCK) >= 0, "nonblock");
    const int flags = ::fcntl(fd, F_GETFD);
    require(flags >= 0 && ::fcntl(fd, F_SETFD, flags | FD_CLOEXEC) >= 0, "cloexec");
#if defined(__APPLE__)
    int one = 1;
    require(::setsockopt(fd, SOL_SOCKET, SO_NOSIGPIPE, &one, sizeof(one)) == 0, "nosigpipe");
#endif
}
class Readiness {
    FD fd;
public:
    enum { read = 1, write = 2, error = 4 };
    Readiness() : fd(
#if defined(__APPLE__)
        ::kqueue()
#else
        ::epoll_create1(EPOLL_CLOEXEC)
#endif
    ) { require(fd.value >= 0, "readiness create");
#if defined(__APPLE__)
        require(::fcntl(fd.value, F_SETFD, FD_CLOEXEC) == 0, "kqueue cloexec");
#endif
    }
    void interest(int socket, bool output, bool fresh = false) {
#if defined(__APPLE__)
        (void)fresh;
        struct kevent changes[2];
        EV_SET(&changes[0], socket, EVFILT_READ, EV_ADD | EV_ENABLE, 0, 0, nullptr);
        EV_SET(&changes[1], socket, EVFILT_WRITE, EV_ADD | (output ? EV_ENABLE : EV_DISABLE), 0, 0, nullptr);
        require(::kevent(fd.value, changes, 2, nullptr, 0, nullptr) == 0, "kevent interest");
#else
        epoll_event event{}; event.data.fd = socket;
        event.events = EPOLLIN | (output ? static_cast<unsigned>(EPOLLOUT) : 0U);
        require(::epoll_ctl(fd.value, fresh ? EPOLL_CTL_ADD : EPOLL_CTL_MOD, socket, &event) == 0, "epoll interest");
#endif
    }
    std::vector<std::pair<int, int>> wait() {
        std::vector<std::pair<int, int>> output;
#if defined(__APPLE__)
        struct kevent events[128]; const timespec timeout{0, 100'000'000};
        const int count = ::kevent(fd.value, nullptr, 0, events, 128, &timeout);
        if (count < 0 && errno == EINTR) return output;
        require(count >= 0, "kevent wait");
        for (int i = 0; i < count; ++i) output.emplace_back(static_cast<int>(events[i].ident),
            (events[i].filter == EVFILT_READ ? read : write) | ((events[i].flags & EV_ERROR) ? error : 0));
#else
        epoll_event events[128]; const int count = ::epoll_wait(fd.value, events, 128, 100);
        if (count < 0 && errno == EINTR) return output;
        require(count >= 0, "epoll wait");
        for (int i = 0; i < count; ++i) output.emplace_back(static_cast<int>(events[i].data.fd),
            ((events[i].events & (EPOLLIN | EPOLLHUP)) ? read : 0) |
            ((events[i].events & EPOLLOUT) ? write : 0) | ((events[i].events & EPOLLERR) ? error : 0));
#endif
        return output;
    }
};
std::string base64(const std::vector<std::uint8_t>& bytes) {
    constexpr char alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string result;
    for (std::size_t i = 0; i < bytes.size(); i += 3) {
        const std::uint32_t n = (std::uint32_t(bytes[i]) << 16) |
            (i + 1 < bytes.size() ? std::uint32_t(bytes[i + 1]) << 8 : 0) |
            (i + 2 < bytes.size() ? bytes[i + 2] : 0);
        result += alphabet[(n >> 18) & 63]; result += alphabet[(n >> 12) & 63];
        result += i + 1 < bytes.size() ? alphabet[(n >> 6) & 63] : '=';
        result += i + 2 < bytes.size() ? alphabet[n & 63] : '=';
    }
    return result;
}
// SHA-1 is mandated here only for RFC 6455's accept calculation, not authentication.
std::string websocketAccept(const std::string& key) {
    const std::string input = key + "258EAFA5-E914-47DA-95CA-C5AB0DC85B11";
    std::vector<std::uint8_t> data(input.begin(), input.end());
    const auto bits = static_cast<std::uint64_t>(data.size()) * 8;
    data.push_back(0x80); while (data.size() % 64 != 56) data.push_back(0);
    for (int i = 7; i >= 0; --i) data.push_back(static_cast<std::uint8_t>(bits >> (i * 8)));
    std::array<std::uint32_t, 5> state{0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0};
    for (std::size_t block = 0; block < data.size(); block += 64) {
        std::uint32_t w[80]{};
        for (unsigned i = 0; i < 16; ++i)
            for (unsigned j = 0; j < 4; ++j) w[i] = (w[i] << 8) | data[block + i * 4 + j];
        for (unsigned i = 16; i < 80; ++i) w[i] = std::rotl(w[i-3] ^ w[i-8] ^ w[i-14] ^ w[i-16], 1);
        auto [a,b,c,d,e] = state;
        for (unsigned i = 0; i < 80; ++i) {
            std::uint32_t f, k;
            if (i < 20) { f = (b & c) | (~b & d); k = 0x5A827999; }
            else if (i < 40) { f = b ^ c ^ d; k = 0x6ED9EBA1; }
            else if (i < 60) { f = (b & c) | (b & d) | (c & d); k = 0x8F1BBCDC; }
            else { f = b ^ c ^ d; k = 0xCA62C1D6; }
            const auto t = std::rotl(a, 5) + f + e + k + w[i];
            e=d; d=c; c=std::rotl(b,30); b=a; a=t;
        }
        state[0]+=a; state[1]+=b; state[2]+=c; state[3]+=d; state[4]+=e;
    }
    std::vector<std::uint8_t> digest;
    for (auto word : state) for (int j = 3; j >= 0; --j) digest.push_back(static_cast<std::uint8_t>(word >> (j * 8)));
    return base64(digest);
}
bool utf8(const std::string& value) {
    std::uint32_t scalar = 0, minimum = 0; unsigned needed = 0;
    for (unsigned char byte : value) {
        if (!needed) {
            if (byte < 0x80) continue;
            if (byte >= 0xC2 && byte <= 0xDF) { needed=1; scalar=byte & 31; minimum=0x80; }
            else if (byte >= 0xE0 && byte <= 0xEF) { needed=2; scalar=byte & 15; minimum=0x800; }
            else if (byte >= 0xF0 && byte <= 0xF4) { needed=3; scalar=byte & 7; minimum=0x10000; }
            else return false;
        } else {
            if ((byte & 0xC0) != 0x80) return false;
            scalar = (scalar << 6) | (byte & 63);
            if (--needed == 0 && (scalar < minimum || scalar > 0x10FFFF || (scalar >= 0xD800 && scalar <= 0xDFFF))) return false;
        }
    }
    return needed == 0;
}
std::string lower(std::string text) {
    for (char& c : text) if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + ('a' - 'A'));
    return text;
}
std::string trim(std::string value) {
    const auto first=value.find_first_not_of(" \t"), last=value.find_last_not_of(" \t");
    return first == std::string::npos ? "" : value.substr(first, last-first+1);
}
bool tokenContains(const std::string& value, const std::string& wanted) {
    std::istringstream input(lower(value)); std::string item;
    while (std::getline(input,item,',')) if (trim(item)==wanted) return true;
    return false;
}
bool validKey(const std::string& key) {
    if (key.size()!=24 || key.substr(22)!="==") return false;
    constexpr std::string_view alphabet="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    for (std::size_t i=0;i<22;++i) if (alphabet.find(key[i])==std::string_view::npos) return false;
    return (alphabet.find(key[21]) & 15U)==0; // Canonical 16-byte base64 key.
}
struct Connection {
    FD fd; std::string input, output, fragments; std::size_t sent=0;
    bool websocket=false, closing=false, peerEOF=false; unsigned fragmentKind=0;
    Clock::time_point created=Clock::now(), last=created;
    explicit Connection(int socket):fd(socket){}
    void queue(const std::string& bytes) {
        if (bytes.size() > maximum + 32 - (output.size()-sent)) throw std::runtime_error("output budget");
        if (sent) { output.erase(0,sent); sent=0; } output+=bytes;
    }
    void frame(unsigned kind, const std::string& bytes) {
        std::string encoded(1,static_cast<char>(0x80|kind));
        if (bytes.size()<126) encoded+=static_cast<char>(bytes.size());
        else if (bytes.size()<=65535) { encoded+=char(126); encoded+=char(bytes.size()>>8); encoded+=char(bytes.size()); }
        else { encoded+=char(127); for(int i=7;i>=0;--i) encoded+=char(std::uint64_t(bytes.size())>>(i*8)); }
        queue(encoded+bytes);
    }
    void response(int status, const std::string& body) {
        queue("HTTP/1.1 "+std::to_string(status)+" Result\r\nContent-Type: application/json\r\nContent-Length: "+
              std::to_string(body.size())+"\r\nConnection: close\r\n\r\n"+body); closing=true;
    }
    void http(const std::string& secret, const std::string& host) {
        const auto end=input.find("\r\n\r\n");
        if (end==std::string::npos) { if(input.size()>16384) response(431,"{}"); return; }
        if(end>16384) {response(431,"{}");return;}
        const std::string header=input.substr(0,end); input.erase(0,end+4);
        std::istringstream stream(header); std::string line; std::getline(stream,line);
        if (!line.empty() && line.back()=='\r') line.pop_back();
        const auto requestLine=line;
        std::map<std::string,std::string> fields;
        while(std::getline(stream,line)) {
            if(!line.empty()&&line.back()=='\r')line.pop_back();
            auto colon=line.find(':');
            if(colon==std::string::npos||colon==0) {response(400,"{}");return;}
            auto name=lower(line.substr(0,colon)); auto value=trim(line.substr(colon+1));
            const bool nameOK=std::all_of(name.begin(),name.end(),[](unsigned char c){return (c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='-';});
            const bool valueOK=std::all_of(value.begin(),value.end(),[](unsigned char c){return c=='\t'||(c>=32&&c!=127);});
            if(!nameOK||!valueOK||!fields.emplace(name,value).second) {response(400,"{}");return;}
        }
        if(fields["host"]!=host||fields.contains("transfer-encoding")||
           (fields.contains("content-length")&&fields["content-length"]!="0")) {response(400,"{}");return;}
        if(fields["authorization"]!="Bearer "+secret) {response(401,"{}");return;}
        if(fields.contains("origin")&&fields["origin"]!="http://"+host) {response(403,"{}");return;}
        if(requestLine=="GET /health HTTP/1.1") {response(200,"{\"ready\":true}");return;}
        if(requestLine!="GET /ws HTTP/1.1" || !tokenContains(fields["connection"],"upgrade") ||
           lower(fields["upgrade"])!="websocket" || fields["sec-websocket-version"]!="13" || !validKey(fields["sec-websocket-key"])) {response(400,"{}");return;}
        queue("HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Accept: "+websocketAccept(fields["sec-websocket-key"])+"\r\n\r\n");
        websocket=true;
    }
    void messages() {
        while(!closing&&input.size()>=2) {
            const auto byte=[&](std::size_t i){return static_cast<unsigned char>(input[i]);};
            const bool final=(byte(0)&128)!=0; const unsigned kind=byte(0)&15;
            if((byte(0)&112)||!(byte(1)&128)) throw std::runtime_error("RSV or missing client mask");
            std::uint64_t length=byte(1)&127; std::size_t prefix=2;
            if(length==126) {if(input.size()<4)return; length=(std::uint64_t(byte(2))<<8)|byte(3);prefix=4;if(length<126)throw std::runtime_error("noncanonical length");}
            else if(length==127) {if(input.size()<10)return; length=0;for(unsigned i=2;i<10;++i)length=(length<<8)|byte(i);prefix=10;if(length<65536||(length>>63))throw std::runtime_error("noncanonical length");}
            if(length>maximum)throw std::runtime_error("frame budget");
            if(kind>=8&&(!final||length>125))throw std::runtime_error("control frame");
            if(input.size()<prefix+4+length)return;
            std::string payload=input.substr(prefix+4,static_cast<std::size_t>(length));
            for(std::size_t i=0;i<payload.size();++i)payload[i]^=input[prefix+i%4];
            input.erase(0,prefix+4+static_cast<std::size_t>(length));
            if(kind==8) {
                if(payload.size()==1)throw std::runtime_error("close length");
                if(payload.size()>=2) {
                    const unsigned code=(static_cast<unsigned char>(payload[0])<<8)|static_cast<unsigned char>(payload[1]);
                    if(!((code>=1000&&code<=1014&&code!=1004&&code!=1005&&code!=1006)||(code>=3000&&code<=4999))||!utf8(payload.substr(2)))throw std::runtime_error("close code/UTF8");
                }
                frame(8,payload);closing=true;continue;
            }
            if(kind==9){frame(10,payload);continue;} if(kind==10)continue;
            if(kind==0){if(!fragmentKind)throw std::runtime_error("unexpected continuation");}
            else if(kind==1||kind==2){if(fragmentKind)throw std::runtime_error("interleaved message");fragmentKind=kind;}
            else throw std::runtime_error("opcode");
            if(payload.size()>maximum-fragments.size())throw std::runtime_error("message budget");
            fragments+=payload;
            if(final){if(fragmentKind==1&&!utf8(fragments))throw std::runtime_error("text UTF8");frame(fragmentKind,fragments);fragments.clear();fragmentKind=0;}
        }
    }
};
}
int main() try {
    std::signal(SIGTERM,stop);std::signal(SIGINT,stop);
    FD listener(::socket(AF_INET,SOCK_STREAM,0));require(listener.value>=0,"socket");configure(listener.value);
    sockaddr_in address{};address.sin_family=AF_INET;address.sin_addr.s_addr=htonl(INADDR_LOOPBACK);address.sin_port=0;
#if defined(__APPLE__)
    address.sin_len=sizeof(address);
#endif
    require(::bind(listener.value,reinterpret_cast<sockaddr*>(&address),sizeof(address))==0,"bind");
    require(::listen(listener.value,64)==0,"listen");socklen_t addressSize=sizeof(address);
    require(::getsockname(listener.value,reinterpret_cast<sockaddr*>(&address),&addressSize)==0,"getsockname");
    std::array<unsigned char,16> random{};
    require(::getentropy(random.data(),random.size())==0,"secure random");
    std::ostringstream capability;
    for(auto byte:random)capability<<std::hex<<std::setw(2)<<std::setfill('0')<<static_cast<unsigned>(byte);
    const auto secret=capability.str(),host="127.0.0.1:"+std::to_string(ntohs(address.sin_port));
    std::cout<<"{\"port\":"<<ntohs(address.sin_port)<<",\"token\":\""<<secret<<"\"}"<<std::endl;
    Readiness readiness;readiness.interest(listener.value,false,true);
    std::map<int,Connection> connections;
    bool draining=false;Clock::time_point drainDeadline{};
    while(!stopping||!connections.empty()) {
        if(stopping&&!draining){
            draining=true;drainDeadline=Clock::now()+std::chrono::seconds(1);
            ::close(listener.value);listener.value=-1;
            for(auto& [fd,c]:connections){
                c.closing=true;
                readiness.interest(fd,c.sent<c.output.size());
            }
        }
        if(draining&&Clock::now()>=drainDeadline)break;
        for(auto [fd,events]:readiness.wait()) {
            if(fd==listener.value){
                for(unsigned admitted=0;admitted<64;++admitted){
                    const int client=::accept(fd,nullptr,nullptr);
                    if(client<0){if(errno==EINTR)continue;if(errno==EAGAIN||errno==EWOULDBLOCK)break;require(false,"accept");}
                    FD pending(client);configure(client);
                    if(connections.size()>=64)continue;
                    readiness.interest(client,false,true);connections.try_emplace(client,std::exchange(pending.value,-1));
                }
                continue;
            }
            auto found=connections.find(fd);if(found==connections.end())continue;
            auto& c=found->second;bool failed=(events&Readiness::error)!=0;
            try {
                if((events&Readiness::read)&&!c.closing){
                    std::array<char,8192> buffer{};
                    for(unsigned budget=0;budget<8;++budget){
                        const auto n=::recv(fd,buffer.data(),buffer.size(),0);
                        if(n>0){c.last=Clock::now();if(static_cast<std::size_t>(n)>maximum+32-c.input.size())throw std::runtime_error("input budget");c.input.append(buffer.data(),static_cast<std::size_t>(n));}
                        else if(n==0){c.peerEOF=true;break;}
                        else if(errno==EINTR){continue;}
                        else if(errno==EAGAIN||errno==EWOULDBLOCK)break;
                        else {failed=true;break;}
                    }
                    if(!c.websocket)c.http(secret,host);
                    if(c.websocket)c.messages();
                }
                if(!failed&&c.sent<c.output.size()){
                    const auto n=::send(fd,c.output.data()+c.sent,c.output.size()-c.sent,
#if defined(__APPLE__)
                        0
#else
                        MSG_NOSIGNAL
#endif
                    );
                    if(n>0){c.sent+=static_cast<std::size_t>(n);c.last=Clock::now();}
                    else if(n<0&&errno!=EAGAIN&&errno!=EWOULDBLOCK&&errno!=EINTR)failed=true;
                }
            }catch(const std::exception&){failed=true;}
            if(failed||((c.closing||c.peerEOF)&&c.sent==c.output.size()))connections.erase(found);
            else readiness.interest(fd,c.sent<c.output.size());
        }
        const auto now=Clock::now();
        for(auto it=connections.begin();it!=connections.end();){
            const auto limit=it->second.websocket?std::chrono::seconds(60):std::chrono::seconds(5);
            const bool headerExpired=!it->second.websocket&&now-it->second.created>std::chrono::seconds(5);
            if(headerExpired||now-it->second.last>limit||(draining&&it->second.sent==it->second.output.size()))it=connections.erase(it);else ++it;
        }
    }
    return 0;
}catch(const std::exception& error){std::cerr<<"server: "<<error.what()<<'\n';return 1;}
