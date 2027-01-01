// The numbers and layouts of macOS and iOS that engine/system/fledge/{codecs,tls}_apple.fdg and AppleCalls.c have by heart, held against the headers of
// Apple. Those of camera_apple.fdg are of AVFoundation, which only Objective-C can read.
#ifdef __APPLE__
#include <AudioToolbox/AudioToolbox.h>
#include <CoreMedia/CoreMedia.h>
#include <Security/SecureTransport.h>
#include <VideoToolbox/VideoToolbox.h>
#include <cstddef>

#define AT(type, field, place) static_assert(offsetof(type, field) == place)
static_assert(sizeof(CMTime) == 24);
AT(CMTime, value, 0); AT(CMTime, timescale, 8); AT(CMTime, flags, 12); AT(CMTime, epoch, 16);
static_assert(kCMTimeFlags_Valid == 1 && kCMTimeFlags_HasBeenRounded == 2 && sizeof(CMSampleTimingInfo) == 72);
AT(CMSampleTimingInfo, presentationTimeStamp, 24); AT(CMSampleTimingInfo, decodeTimeStamp, 48);
static_assert(sizeof(CMVideoDimensions) == 8 && sizeof(VTDecompressionOutputCallbackRecord) == 16);
static_assert(sizeof(AudioStreamBasicDescription) == 40 && sizeof(AudioStreamPacketDescription) == 16 && sizeof(AudioBufferList) == 24);
AT(AudioStreamBasicDescription, mFormatID, 8); AT(AudioStreamBasicDescription, mChannelsPerFrame, 28);
AT(AudioStreamPacketDescription, mDataByteSize, 12); AT(AudioBufferList, mBuffers, 8); AT(AudioBuffer, mDataByteSize, 4); AT(AudioBuffer, mData, 8);

static_assert(kCVPixelFormatType_420YpCbCr8BiPlanarVideoRange == 0x34323076 && kCVPixelFormatType_420YpCbCr8BiPlanarFullRange == 0x34323066);
static_assert(kCVPixelFormatType_420YpCbCr10BiPlanarVideoRange == 0x78343230 && kCVPixelFormatType_420YpCbCr10BiPlanarFullRange == 0x78663230);
static_assert(kCVPixelBufferLock_ReadOnly == 1 && kCVAttachmentMode_ShouldPropagate == 1 && kCMBlockBufferAssureMemoryNowFlag == 1);
static_assert(kCMVideoCodecType_H264 == 0x61766331 && kAudioFormatMPEG4AAC == 0x61616320 && kAudioFormatLinearPCM == 0x6c70636d);
static_assert((kAudioFormatFlagIsFloat | kAudioFormatFlagIsPacked) == 9 && kMPEG4Object_AAC_LC == 2);
static_assert(kAudioFormatProperty_FormatInfo == 0x666d7469 && kAudioConverterDecompressionMagicCookie == 0x646d6763 && kAudioConverterEncodeBitRate == 0x62726174 &&
              kAudioConverterPrimeInfo == 0x7072696d && kAudioConverterPropertyMaximumOutputPacketSize == 0x786f7073);
static_assert(kVTInvalidSessionErr == -12903 && kVTDecodeInfo_FrameDropped == 2 && kVTEncodeInfo_FrameDropped == 2);
static_assert(kCFNumberSInt32Type == 3 && kCFNumberDoubleType == 13 && kCFStringEncodingASCII == 0x600 && kCFStringEncodingUTF8 == 0x08000100);

static_assert(kSSLClientSide == 1 && kSSLStreamType == 0 && kTLSProtocol12 == 8 && kSSLSessionOptionBreakOnServerAuth == 0);
static_assert(errSSLWouldBlock == -9803 && errSSLClosedGraceful == -9805 && errSSLClosedNoNotify == -9816 && errSSLXCertChainInvalid == -9807 &&
              errSSLBadCert == -9808 && errSSLPeerAuthCompleted == -9841 && errSSLHostNameMismatch == -9843);
#endif
int main() { return 0; }
