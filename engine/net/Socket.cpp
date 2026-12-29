// See Socket.h. The sockets and addresses are Fledge code (engine/system/fledge/sockets.fdg); here are only the classes.
#ifndef __EMSCRIPTEN__
#include "Socket.h"
#include "engine/system/fledge/Memory.h"
#include <algorithm>
#include <cstring>
#include <limits>

namespace nemi::net {
namespace {

using native::Memory;
constexpr SocketHandle kNone = SocketHandle(-1);

fl_arr_u8 bytes(const Address& a) { return {const_cast<uint8_t*>(a.storage), int64_t(sizeof(a.storage))}; }
void* given(const uint8_t* data) { return const_cast<uint8_t*>(data); }
int32_t count(size_t n) { return int32_t(std::min(n, size_t(std::numeric_limits<int32_t>::max()))); }
int64_t number(SocketHandle s) { return s == kNone ? -1 : int64_t(s); }
void closeAny(SocketHandle& s) {
    if (s != kNone) nemi_system_fdg_close(number(s));
    s = kNone;
}
uint16_t portOf(SocketHandle s) {
    const Memory memory;
    return uint16_t(nemi_system_fdg_port(number(s)));
}

} // namespace

int Address::family() const {
    const Memory memory;
    return len ? nemi_system_fdg_family(bytes(*this)) : 0;
}

// The port, then the host: 4 bytes behind it, or 16 behind 4 others. A server asks this of every peer for each packet.
bool Address::operator==(const Address& o) const {
    if (len != o.len || std::memcmp(storage + 2, o.storage + 2, 2) != 0) return false;
    return len == 28 ? std::memcmp(storage + 8, o.storage + 8, 16) == 0 : std::memcmp(storage + 4, o.storage + 4, 4) == 0;
}

std::string Address::str() const {
    if (!len) return "?";
    const Memory memory;
    uint8_t out[96];
    return std::string(reinterpret_cast<const char*>(out), size_t(nemi_system_fdg_text(bytes(*this), {out, sizeof(out)})));
}

bool Address::resolve(const std::string& host, uint16_t port, Address& out, bool preferIpv4) {
    const Memory memory;
    Address found;
    found.len = uint32_t(nemi_system_fdg_resolve({host.c_str(), int64_t(host.size())}, port, preferIpv4, bytes(found)));
    if (found.len) out = found;
    return found.len != 0;
}

// ---------------------------------------------------------------- UDP
bool UdpSocket::open(uint16_t port, int family, bool loopbackOnly) {
    const Memory memory;
    close();
    s_ = SocketHandle(nemi_system_fdg_udp_open(port, family, loopbackOnly, false));
    v6_ = isOpen() && nemi_system_fdg_is_v6(number(s_));
    return isOpen();
}
bool UdpSocket::openBroadcast(uint16_t port) {
    const Memory memory;
    close();
    s_ = SocketHandle(nemi_system_fdg_udp_open(port, 2, false, true));
    v6_ = false;
    return isOpen();
}
void UdpSocket::close() { closeAny(s_); }
bool UdpSocket::isOpen() const { return s_ != kNone; }
bool UdpSocket::sendBroadcast(const Address& to, const uint8_t* data, size_t n) {
    const Memory memory;
    return isOpen() && nemi_system_fdg_udp_broadcast(number(s_), v6_, bytes(to), given(data), count(n));
}
bool UdpSocket::sendTo(const Address& to, const uint8_t* data, size_t n) {
    const Memory memory;
    return isOpen() && nemi_system_fdg_udp_send(number(s_), v6_, bytes(to), given(data), count(n));
}
int UdpSocket::recvFrom(Address& from, uint8_t* buf, size_t cap) {
    const Memory memory;
    if (!isOpen()) return -1;
    const int n = nemi_system_fdg_udp_recv(number(s_), bytes(from), buf, count(cap));
    if (n < 0) return -1;
    from.len = uint32_t(n & 31);
    return n >> 5;
}
uint16_t UdpSocket::localPort() const { return portOf(s_); }

// ---------------------------------------------------------------- TCP
bool TcpSocket::connect(const Address& to) {
    const Memory memory;
    close();
    s_ = SocketHandle(nemi_system_fdg_tcp_connect(bytes(to)));
    return isOpen();
}
int TcpSocket::pollConnected() { return isOpen() ? nemi_system_fdg_tcp_state(number(s_)) : -1; }
int TcpSocket::send(const uint8_t* data, size_t n) { return isOpen() ? nemi_system_fdg_tcp_send(number(s_), given(data), count(n)) : -1; }
int TcpSocket::recv(uint8_t* buf, size_t cap) { return isOpen() ? nemi_system_fdg_tcp_recv(number(s_), buf, count(cap)) : -1; }
void TcpSocket::close() { closeAny(s_); }
bool TcpSocket::isOpen() const { return s_ != kNone; }

bool TcpListener::listen(uint16_t port, bool loopbackOnly) {
    const Memory memory;
    close();
    s_ = SocketHandle(nemi_system_fdg_tcp_listen(port, loopbackOnly));
    return s_ != kNone;
}
std::unique_ptr<TcpSocket> TcpListener::accept(Address* from) {
    if (s_ == kNone) return nullptr;
    const Memory memory;
    Address peer;
    const auto s = SocketHandle(nemi_system_fdg_tcp_accept(number(s_), bytes(peer)));
    if (s == kNone) return nullptr;
    peer.len = uint32_t(nemi_system_fdg_size(bytes(peer)));
    if (from) *from = peer;
    return std::make_unique<TcpSocket>(s);
}
void TcpListener::close() { closeAny(s_); }
uint16_t TcpListener::localPort() const { return portOf(s_); }

} // namespace nemi::net
#endif
