// Minimal HTTP/2 connection state machine (RFC 9113) for gRPC: framing, SETTINGS, flow control,
// HPACK, PING, RST_STREAM, GOAWAY. No server push, no priorities. Used by the client transport
// and the in-process test server (role = server). The code is Fledge (engine/fledge/grpc_link.fdg).
#pragma once
#include "Hpack.h"
#include <cstdint>
#include <map>
#include <string>
#include <string_view>

namespace nemi::grpc::h2 {

enum ErrorCode : uint32_t {
    NoError = 0, ProtocolError = 1, InternalError = 2, FlowControlError = 3, SettingsTimeout = 4,
    StreamClosed = 5, FrameSizeError = 6, RefusedStream = 7, Cancel = 8, CompressionError = 9,
    ConnectError = 10, EnhanceYourCalm = 11, InadequateSecurity = 12, Http11Required = 13,
};

class Connection {
  public:
    struct Handler {
        virtual ~Handler() = default;
        virtual void onHeaders(uint32_t sid, hpack::HeaderList headers, bool endStream) = 0;
        virtual void onData(uint32_t sid, std::string_view data, bool endStream) = 0;
        virtual void onReset(uint32_t sid, uint32_t code) = 0;
        virtual void onGoaway(uint32_t lastSid, uint32_t code, const std::string &debug) = 0;
    };

    Connection(bool client, Handler *handler);
    // Client: connection preface + SETTINGS; server: SETTINGS. Appends to out.
    void start(std::string &out);
    // Consumes complete frames from inbox. False = connection error (error() says why; a GOAWAY
    // was already appended to out).
    bool receive(std::string &inbox, std::string &out);

    uint32_t newStreamId(); // client: 1, 3, 5, ...
    bool canOpenStream() const { return link_.open < link_.mostOpen; }
    void sendHeaders(uint32_t sid, const hpack::HeaderList &headers, bool endStream, std::string &out);
    // Queues DATA; flow-controlled. Pending bytes are written as windows open (receive / flush).
    void sendData(uint32_t sid, std::string_view data, bool endStream, std::string &out);
    void reset(uint32_t sid, uint32_t code, std::string &out);
    void goaway(uint32_t code, const std::string &debug, std::string &out);
    void ping(std::string &out);
    void flush(std::string &out);
    bool streamPending(uint32_t sid) const; // queued DATA not yet sent
    const std::string &error() const { return error_; }
    bool goawayReceived() const { return link_.leaving; }

  private:
    // Laid out as in grpc_link.fdg, which changes them in place.
    struct Link {
        int64_t window, firstWindow, taken, next, last, mostOpen, reading;
        int32_t mostFrame, open, heads;
        bool client, greeted, headsLast, leaving;
    };
    struct Stream {
        int64_t id, window, taken, waits;
        bool ends, saidAll, heardAll;
    };
    struct Waiting {
        std::string bytes; // from `at` on not sent yet
        size_t at = 0;
    };
    bool fail(int fault, std::string &out);
    // Writes what may be sent now. `fresh`: bytes of stream `sid` that are not in waiting_ yet; they go there if they have to wait.
    void send(uint32_t sid, std::string_view fresh, std::string &out);
    void makeRoom();

    Handler *handler_;
    Link link_;
    std::vector<Stream> streams_; // the first link_.open of them, in the order of their numbers
    std::map<uint32_t, Waiting> waiting_;
    hpack::Decoder decoder_;
    std::string headerBlock_;
    std::string error_;
};

} // namespace nemi::grpc::h2
