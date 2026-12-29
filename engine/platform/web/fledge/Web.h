// The browser's network for the engine's C++, over the Fledge library of the page (nemi_web_fdg.fdg). Only in WebAssembly.
#pragma once
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::web {

// Something that runs every frame, or polls, calls this: memory of what handlers made goes here.
void breathe();
void hearErrors();   // errors of the library go to the console of the page

// A connection of the browser's WebSocket. Events come between frames.
class Socket {
public:
    virtual ~Socket() { close(); }
    bool connect(const std::string& url, const std::string& protocol = {});   // false: the browser refuses the address
    void send(const void* data, size_t size);
    void close(std::string_view reason = {});
    bool live() const { return socket_ != nullptr; }

    virtual void opened() = 0;
    virtual void* room(size_t size) = 0;   // for a binary message
    virtual void message() = 0;            // it is there
    virtual void closed() = 0;             // by the other side, or by an error

private:
    void* socket_ = nullptr;
};

// A request with the browser's fetch.
struct Answer {
    int status = 0;             // 0: there was none
    bool late = false;          // the time ran out
    std::string heads, body;    // "name: value\r\n" each
};
struct Question {
    std::string url, method = "GET";
    std::vector<std::string_view> heads;   // names and values in turn
    std::string_view body;                 // both are copied at once
    double limit = 0;                      // bytes of the answer, 0: any
    uint32_t timeMs = 0;                   // 0: any
    bool strict = false;                   // without cookies and without the browser's store
    bool stay = false;                     // a redirect is an error
};
class Request {
public:
    Request() = default;
    Request(const Request&) = delete;
    Request& operator=(const Request&) = delete;
    ~Request() { drop(); }
    void start(const Question& q, std::function<void(Answer)> done);   // `done` may delete this
    void drop();                                                       // nothing is heard after it
    uint64_t bytes() const { return got_; }

private:
    friend struct Ears;
    void* call_ = nullptr;
    uint64_t got_ = 0;
    Answer answer_;
    std::function<void(Answer)> done_;
};

} // namespace nemi::web
