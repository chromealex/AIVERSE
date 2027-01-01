// The numbers and layouts of Windows that engine/system/fledge/tls_schannel.fdg has by heart, held against the headers of Windows.
#ifdef _WIN32
#define SECURITY_WIN32
#include <winsock2.h>
#include <windows.h>
#include <wincrypt.h>
#include <winternl.h>
#define SCHANNEL_USE_BLACKLISTS
#include <schannel.h>
#include <security.h>
#include <sspi.h>
#include <cstddef>
#include <cstdint>

#define AT(type, field, place) static_assert(offsetof(type, field) == place)
static_assert(sizeof(CredHandle) == 16 && sizeof(CtxtHandle) == 16 && sizeof(SecBuffer) == 16 && sizeof(SecBufferDesc) == 16);
AT(SecBuffer, BufferType, 4); AT(SecBuffer, pvBuffer, 8); AT(SecBufferDesc, cBuffers, 4); AT(SecBufferDesc, pBuffers, 8);
static_assert(sizeof(SCH_CREDENTIALS) == 72 && SCH_CREDENTIALS_VERSION == 5);
AT(SCH_CREDENTIALS, dwVersion, 0); AT(SCH_CREDENTIALS, dwFlags, 52);
static_assert(sizeof(SCHANNEL_CRED) == 80 && SCHANNEL_CRED_VERSION == 4 && SP_PROT_TLS1_2_CLIENT == 0x800);
AT(SCHANNEL_CRED, grbitEnabledProtocols, 56); AT(SCHANNEL_CRED, dwFlags, 72);
AT(CERT_CONTEXT, hCertStore, 32); AT(CERT_CHAIN_CONTEXT, cChain, 12); AT(CERT_CHAIN_CONTEXT, rgpChain, 16);
AT(CERT_SIMPLE_CHAIN, cElement, 12); AT(CERT_SIMPLE_CHAIN, rgpElement, 16); AT(CERT_CHAIN_ELEMENT, pCertContext, 8);
static_assert(sizeof(CERT_CHAIN_PARA) >= 32 && sizeof(CERT_CHAIN_POLICY_PARA) == 16 && sizeof(CERT_CHAIN_POLICY_STATUS) == 24);
static_assert(sizeof(SSL_EXTRA_CERT_CHAIN_POLICY_PARA) == 24 && AUTHTYPE_SERVER == 2);
AT(SSL_EXTRA_CERT_CHAIN_POLICY_PARA, dwAuthType, 4); AT(SSL_EXTRA_CERT_CHAIN_POLICY_PARA, fdwChecks, 8);
AT(SSL_EXTRA_CERT_CHAIN_POLICY_PARA, pwszServerName, 16); AT(CERT_CHAIN_POLICY_PARA, pvExtraPolicyPara, 8); AT(CERT_CHAIN_POLICY_STATUS, dwError, 4);
AT(SecPkgContext_ApplicationProtocol, ProtocolIdSize, 8); AT(SecPkgContext_ApplicationProtocol, ProtocolId, 9);
static_assert(sizeof(SecPkgContext_ApplicationProtocol) <= 264 && SecApplicationProtocolNegotiationStatus_Success == 1 && SecApplicationProtocolNegotiationExt_ALPN == 2);
static_assert(sizeof(SecPkgContext_StreamSizes) == 20);
AT(SecPkgContext_StreamSizes, cbTrailer, 4); AT(SecPkgContext_StreamSizes, cbMaximumMessage, 8);

static_assert(uint32_t(SEC_I_CONTINUE_NEEDED) == 0x00090312 && uint32_t(SEC_I_CONTEXT_EXPIRED) == 0x00090317 && uint32_t(SEC_I_INCOMPLETE_CREDENTIALS) == 0x00090320 &&
              uint32_t(SEC_I_RENEGOTIATE) == 0x00090321 && uint32_t(SEC_E_INCOMPLETE_MESSAGE) == 0x80090318);
static_assert(SECBUFFER_DATA == 1 && SECBUFFER_TOKEN == 2 && SECBUFFER_EXTRA == 5 && SECBUFFER_STREAM_TRAILER == 6 && SECBUFFER_STREAM_HEADER == 7 &&
              SECBUFFER_APPLICATION_PROTOCOLS == 18 && SECBUFFER_VERSION == 0 && SECPKG_CRED_OUTBOUND == 2);
static_assert(SECPKG_ATTR_STREAM_SIZES == 4 && SECPKG_ATTR_APPLICATION_PROTOCOL == 35 && SECPKG_ATTR_REMOTE_CERT_CONTEXT == 0x53);
static_assert(SCH_CRED_NO_DEFAULT_CREDS == 0x10 && SCH_CRED_MANUAL_CRED_VALIDATION == 0x8 && SCH_CRED_AUTO_CRED_VALIDATION == 0x20 && SCH_USE_STRONG_CRYPTO == 0x400000);
static_assert((ISC_REQ_SEQUENCE_DETECT | ISC_REQ_REPLAY_DETECT | ISC_REQ_CONFIDENTIALITY | ISC_REQ_ALLOCATE_MEMORY | ISC_REQ_STREAM | ISC_REQ_EXTENDED_ERROR) == 0xc11c &&
              ISC_REQ_MANUAL_CRED_VALIDATION == 0x80000);
static_assert(X509_ASN_ENCODING == 1 && CERT_STORE_ADD_ALWAYS == 4 && CERT_FIND_EXISTING == 0xd0000 && CRYPT_STRING_BASE64HEADER == 0);
static_assert(FORMAT_MESSAGE_FROM_SYSTEM == 0x1000 && FORMAT_MESSAGE_IGNORE_INSERTS == 0x200);
#endif

int main() {
#ifdef _WIN32
    return CERT_STORE_PROV_MEMORY == LPCSTR(2) && CERT_STORE_PROV_COLLECTION == LPCSTR(11) && CERT_CHAIN_POLICY_SSL == LPCSTR(4) ? 0 : 1;
#endif
}
