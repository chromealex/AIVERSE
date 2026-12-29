#pragma once
#include <cstddef>
#include <cstdint>
typedef const void* CFTypeRef; typedef const void* CFAllocatorRef; typedef const void* CFStringRef; typedef const void* CFArrayRef; typedef void* CFMutableArrayRef; typedef void* CFErrorRef; typedef const void* CFDataRef;
typedef int32_t OSStatus; typedef uint8_t UInt8; typedef long CFIndex; typedef void* SSLContextRef; typedef const void* SSLConnectionRef; typedef void* SecTrustRef; typedef void* SecCertificateRef;
enum { kSSLClientSide = 1, kSSLStreamType = 0, kTLSProtocol12 = 8, kCFStringEncodingASCII = 0x600, kSSLSessionOptionBreakOnServerAuth = 0, noErr = 0, errSSLWouldBlock = -9803, errSSLPeerAuthCompleted = -9841, errSSLXCertChainInvalid = -9807, errSSLBadCert = -9808, errSSLHostNameMismatch = -9843, errSSLClosedGraceful = -9805, errSSLClosedNoNotify = -9816 };
constexpr CFAllocatorRef kCFAllocatorDefault = nullptr;
extern "C" { extern const int64_t kCFTypeArrayCallBacks;
void CFRelease(CFTypeRef); CFMutableArrayRef CFArrayCreateMutable(CFAllocatorRef, CFIndex, const int64_t*); void CFArrayAppendValue(CFMutableArrayRef, const void*); CFIndex CFArrayGetCount(CFArrayRef); const void* CFArrayGetValueAtIndex(CFArrayRef, CFIndex);
CFStringRef CFStringCreateWithCString(CFAllocatorRef, const char*, uint32_t); unsigned char CFStringGetCString(CFStringRef, char*, CFIndex, uint32_t); CFDataRef CFDataCreate(CFAllocatorRef, const UInt8*, CFIndex);
SSLContextRef SSLCreateContext(CFAllocatorRef, int, int); OSStatus SSLSetIOFuncs(SSLContextRef, OSStatus (*)(SSLConnectionRef, void*, size_t*), OSStatus (*)(SSLConnectionRef, const void*, size_t*)); OSStatus SSLSetConnection(SSLContextRef, SSLConnectionRef);
OSStatus SSLSetPeerDomainName(SSLContextRef, const char*, size_t); OSStatus SSLSetProtocolVersionMin(SSLContextRef, int); OSStatus SSLSetALPNProtocols(SSLContextRef, CFArrayRef); OSStatus SSLSetSessionOption(SSLContextRef, int, unsigned char);
OSStatus SSLHandshake(SSLContextRef); OSStatus SSLCopyALPNProtocols(SSLContextRef, CFArrayRef*); OSStatus SSLWrite(SSLContextRef, const void*, size_t, size_t*); OSStatus SSLRead(SSLContextRef, void*, size_t, size_t*); OSStatus SSLCopyPeerTrust(SSLContextRef, SecTrustRef*);
OSStatus SecTrustSetAnchorCertificates(SecTrustRef, CFArrayRef); OSStatus SecTrustSetAnchorCertificatesOnly(SecTrustRef, unsigned char); bool SecTrustEvaluateWithError(SecTrustRef, CFErrorRef*); SecCertificateRef SecCertificateCreateWithData(CFAllocatorRef, CFDataRef); }
