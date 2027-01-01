// PHYSIS Stage 26: bounded, checksummed, write-ahead receipt journal.
// One authoritative server process owns the path. No editor/game dependency.
// The World checkpoint and this sidecar are NOT one cross-file transaction:
// when replay cannot prove outcome, report Unknown/Conflict, never fake Applied.
#pragma once
#include "PhysisRemoteServer.h"
#ifndef _WIN32
#include "engine/physis/PhysisJournalPosixIO.h"
#endif
#include "engine/net/Crypto.h"
#include <algorithm>
#include <cerrno>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <string>
#include <system_error>
#include <utility>
#include <vector>
#ifndef _WIN32
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#else
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace nemi::physis::remote {

class FileJournal {
public:
    static constexpr std::size_t kMaxDiskBytes=16u*1024u*1024u;
#ifndef _WIN32
    static_assert(kMaxDiskBytes==posix_journal::kMaxJournalBytes,
                  "PHYSIS journal serialization and POSIX I/O bounds must match");
#endif
    explicit FileJournal(std::filesystem::path file):file_(std::move(file)){}
    const std::filesystem::path& path() const {return file_;}

    // The bytes are written and read by engine/fledge/field_edits.fdg; here every record is held against its original request.
    static bool encodeEntries(const std::map<ServerGateway::Key,ServerGateway::Entry>& entries,
                              net::Bytes& output,std::string* error=nullptr) {
        std::vector<fledge::edits::Record> rows;
        std::vector<fledge::edits::Field> fields;
        net::Bytes texts;
        const auto put=[&](const auto& text,std::int32_t& at,std::int32_t& size) {
            at=std::int32_t(texts.size());size=std::int32_t(text.size());
            texts.insert(texts.end(),text.begin(),text.end());
        };
        for(const auto& [key,entry]:entries) {
            if(texts.size()>2*kMaxDiskBytes || rows.size()>ServerGateway::kMaxEntries)break; // too much in any case
            fledge::edits::Record r;
            r.editor=key.instance;r.request=key.request;
            r.revision=entry.receipt.revision;r.expected=entry.expectedRevision;r.touched=entry.lastTouchedMs;
            r.planned=entry.receipt.scheduledTick;r.seen=entry.observedTick;
            r.result=std::int32_t(entry.receipt.result);
            put(key.principal,r.who,r.whoSize);
            put(entry.originalFrame,r.frame,r.frameSize);
            put(entry.receipt.detail,r.text,r.textSize);
            r.fields=std::int32_t(fields.size());r.many=std::int32_t(entry.desired.size());
            for(const auto& [id,typed]:entry.desired) {
                auto& f=fields.emplace_back();
                put(id,f.id,f.idSize);put(typed.second,f.print,f.printSize);
                f.kind=std::int32_t(typed.first);
            }
            r.fault=unlike(key,entry);
            rows.push_back(r);
        }
        net::Bytes bytes;
        if(const int fault=fledge::edits::journal(rows,fields,texts,bytes))return protocolError(error,fault);
        output=std::move(bytes);
        if(error)error->clear();
        return true;
    }

    static bool decodeEntries(const net::Bytes& buffer,
                              std::map<ServerGateway::Key,ServerGateway::Entry>& result,
                              std::string* error=nullptr) {
        const auto text=[&](std::int32_t at,std::int32_t size) {
            return std::string(reinterpret_cast<const char*>(buffer.data())+at,std::size_t(size));
        };
        std::map<ServerGateway::Key,ServerGateway::Entry> temporary;
        for(const auto& r:fledge::edits::records(buffer)) {
            if(r.fault)return protocolError(error,r.fault);
            ServerGateway::Key key{text(r.who,r.whoSize),r.editor,r.request};
            ServerGateway::Entry entry;
            const auto frame=std::span(buffer).subspan(std::size_t(r.frame),std::size_t(r.frameSize));
            entry.originalFrame.assign(frame.begin(),frame.end());
            entry.receipt={Result(r.result),std::uint32_t(r.planned),r.revision,text(r.text,r.textSize)};
            entry.expectedRevision=r.expected;
            entry.observedTick=std::uint32_t(r.seen);
            entry.lastTouchedMs=r.touched;
            for(const auto& f:fledge::edits::fields(buffer,r.fields,r.many))
                if(!entry.desired.emplace(text(f.id,f.idSize),std::make_pair(AuthoredFieldKind(f.kind),text(f.print,f.printSize))).second)
                    return protocolError(error,96);
            if(const int fault=unlike(key,entry))return protocolError(error,fault==84 ? 98 : 97);
            if(!temporary.emplace(std::move(key),std::move(entry)).second)return protocolError(error,99);
        }
        result=std::move(temporary);
        if(error)error->clear();
        return true;
    }

    bool load(ServerGateway& gateway,std::string* error=nullptr) const {
        std::error_code ec;
        const bool exists=std::filesystem::exists(file_,ec);
        if(ec) {if(error)*error=ec.message();return false;}
        if(!exists) {
            if(error)error->clear();
            return true;
        }
        const auto length=std::filesystem::file_size(file_,ec);
        if(ec || length>kMaxDiskBytes || length<18) {
            if(error)*error="PHYSIS journal file size invalid";
            return false;
        }
        std::ifstream input(file_,std::ios::binary);
        if(!input) {
            if(error)*error="PHYSIS journal file cannot be opened";
            return false;
        }
        net::Bytes bytes(std::size_t(length),0);
        if(!input.read(reinterpret_cast<char*>(bytes.data()),
                       std::streamsize(length))) {
            if(error)*error="PHYSIS journal file truncated";
            return false;
        }
        std::map<ServerGateway::Key,ServerGateway::Entry> decoded;
        if(!decodeEntries(bytes,decoded,error))return false;
        return gateway.restoreJournal(std::move(decoded),error);
    }

    bool save(const std::map<ServerGateway::Key,ServerGateway::Entry>& entries,
              std::string* error=nullptr) const {
        net::Bytes bytes;
        if(!encodeEntries(entries,bytes,error))return false;
        // Single-server path ownership is mandatory: never reuse the journal
        // across two independent server processes or trust a user path.
        const auto parent=file_.parent_path();
        if(parent.empty() || !std::filesystem::is_directory(parent)) {
            if(error)*error="PHYSIS journal parent directory does not exist";
            return false;
        }
        // Secure, unpredictable temp basename. The containing directory
        // MUST be owned by the single authorized server process.
        const auto nonce=net::randomKey();
        const auto temporary=std::filesystem::path(
            file_.string()+".next-"+net::toHexString(nonce.data(),16));
#ifndef _WIN32
        const int fd=::open(temporary.c_str(),
                            O_WRONLY|O_CREAT|O_EXCL,0600);
        if(fd<0) {
            if(error)*error="PHYSIS journal safe temp creation failed";
            return false;
        }
        std::size_t offset=0;
        bool good=true;
        while(offset<bytes.size()) {
            const auto written=::write(fd,bytes.data()+offset,bytes.size()-offset);
            if(written<0 && errno==EINTR)continue;
            if(written<=0) {good=false;break;}
            offset+=std::size_t(written);
        }
        if(good && ::fsync(fd)!=0)good=false;
        if(::close(fd)!=0)good=false;
        if(!good) {
            std::error_code ignored;
            std::filesystem::remove(temporary,ignored);
            if(error)*error="PHYSIS journal write or fsync failed";
            return false;
        }
        std::error_code ec;
        std::filesystem::rename(temporary,file_,ec);
        if(ec) {
            std::error_code ignored;
            std::filesystem::remove(temporary,ignored);
            if(error)*error="PHYSIS journal atomic rename failed: "+ec.message();
            return false;
        }
        // A successful rename is not crash-durable until the containing
        // directory is synced. Do not silently accept open() failure.
        const int dir=::open(parent.c_str(),O_RDONLY);
        if(dir<0) {
            if(error)*error="PHYSIS journal directory open for fsync failed";
            return false;
        }
        const bool synced=(::fsync(dir)==0);
        const bool closed=(::close(dir)==0);
        if(!synced || !closed) {
            if(error)*error="PHYSIS journal directory fsync/close failed";
            return false;
        }
#else
        HANDLE fd=CreateFileW(temporary.wstring().c_str(),GENERIC_WRITE,
                              0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
        if(fd==INVALID_HANDLE_VALUE) {
            if(error)*error="PHYSIS Windows journal temp create failed";
            return false;
        }
        std::size_t offset=0;
        bool good=true;
        while(offset<bytes.size()) {
            DWORD written=0;
            const DWORD wanted=DWORD(std::min<std::size_t>(
                bytes.size()-offset,1024u*1024u));
            if(!WriteFile(fd,bytes.data()+offset,wanted,&written,nullptr) ||
               written==0) {good=false;break;}
            offset+=written;
        }
        if(good && !FlushFileBuffers(fd))good=false;
        if(!CloseHandle(fd))good=false;
        if(!good ||
           !MoveFileExW(temporary.wstring().c_str(),file_.wstring().c_str(),
                        MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)) {
            std::error_code ignored;
            std::filesystem::remove(temporary,ignored);
            if(error)*error="PHYSIS Windows journal flush/replace failed";
            return false;
        }
#endif
        if(error)error->clear();
        return true;
    }

#ifndef _WIN32
    // The canonical admin endpoint pins its already verified journal parent.
    // Keep receipt serialization separate from the POSIX I/O primitives so
    // the filesystem contract can be compiled and tested without ECS.
    bool loadPinned(int parentFd,ServerGateway& gateway,
                    std::string* error=nullptr) const {
        net::Bytes bytes;
        bool missing=false;
        if(!posix_journal::read(parentFd,file_.filename().string(),
                                18,kMaxDiskBytes,bytes,missing,error))
            return false;
        if(missing)return true;
        std::map<ServerGateway::Key,ServerGateway::Entry> decoded;
        if(!decodeEntries(bytes,decoded,error))return false;
        return gateway.restoreJournal(std::move(decoded),error);
    }

    bool savePinned(int parentFd,
                    const std::map<ServerGateway::Key,ServerGateway::Entry>& entries,
                    std::string* error=nullptr) const {
        net::Bytes bytes;
        if(!encodeEntries(entries,bytes,error))return false;
        const auto nonce=net::randomKey();
        return posix_journal::write(parentFd,file_.filename().string(),
            bytes,net::toHexString(nonce.data(),16),error);
    }
#endif

    // Load FIRST, then set the writer, then allow privileged connections.
    // A corrupt journal rejects startup rather than silently losing dedupe.
    bool attach(ServerGateway& gateway,std::string* error=nullptr) const {
        if(!load(gateway,error))return false;
        const auto path=file_;
        gateway.setJournalWriter([path](
            const std::map<ServerGateway::Key,ServerGateway::Entry>& entries,
            std::string* why) {
            return FileJournal(path).save(entries,why);
        });
        return true;
    }

private:
    // Whether a record is the one of its original request: 0, or the number of a fault.
    static int unlike(const ServerGateway::Key& key,const ServerGateway::Entry& entry) {
        Packet p;
        FieldEditBatch batch;
        if(!decode(entry.originalFrame,p) || p.kind!=Message::Submit ||
           p.clientInstance!=key.instance || p.requestId!=key.request ||
           !decodeFieldEditCommand(p.command,batch) ||
           batch.expectedRevision!=entry.expectedRevision)return 82;
        if(batch.desired.size()!=entry.desired.size())return 83;
        for(const auto& field:batch.desired) {
            const auto it=entry.desired.find(field.id);
            if(it==entry.desired.end() || it->second.first!=field.kind ||
               it->second.second!=authoredFingerprint(field))return 84;
        }
        return 0;
    }
    std::filesystem::path file_;
};

} // namespace nemi::physis::remote
