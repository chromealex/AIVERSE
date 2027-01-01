#pragma once
#include <cstddef>
#include <cstdint>
#define __builtin_available(...) true
typedef const void* CFTypeRef; typedef const void* CFAllocatorRef; typedef const void* CFDictionaryRef; typedef const void* CFNumberRef; typedef const void* CFStringRef; typedef const void* CFBooleanRef; typedef const void* CFArrayRef;
typedef int32_t OSStatus; typedef uint32_t UInt32; typedef uint32_t OSType; typedef uint32_t VTDecodeInfoFlags, VTEncodeInfoFlags; typedef long CFIndex; typedef double Float64;
typedef struct opaqueImage* CVImageBufferRef; typedef CVImageBufferRef CVPixelBufferRef; typedef struct opaquePool* CVPixelBufferPoolRef;
typedef const void* CMFormatDescriptionRef; typedef const void* CMVideoFormatDescriptionRef; typedef struct opaqueBlock* CMBlockBufferRef; typedef struct opaqueSample* CMSampleBufferRef;
typedef struct opaqueVTD* VTDecompressionSessionRef; typedef struct opaqueVTC* VTCompressionSessionRef; typedef struct opaqueAC* AudioConverterRef;
struct CMTime { int64_t value; int32_t timescale; uint32_t flags; int64_t epoch; };
struct CMSampleTimingInfo { CMTime duration, presentationTimeStamp, decodeTimeStamp; };
struct VTDecompressionOutputCallbackRecord { void (*cb)(void*, void*, OSStatus, VTDecodeInfoFlags, CVImageBufferRef, CMTime, CMTime); void* ref; };
struct AudioStreamBasicDescription { Float64 mSampleRate; UInt32 mFormatID, mFormatFlags, mBytesPerPacket, mFramesPerPacket, mBytesPerFrame, mChannelsPerFrame, mBitsPerChannel, mReserved; };
struct AudioStreamPacketDescription { int64_t mStartOffset; UInt32 mVariableFramesInPacket, mDataByteSize; };
struct AudioBuffer { UInt32 mNumberChannels, mDataByteSize; void* mData; };
struct AudioBufferList { UInt32 mNumberBuffers; AudioBuffer mBuffers[1]; };
struct AudioConverterPrimeInfo { UInt32 leadingFrames, trailingFrames; };
typedef OSStatus (*AudioConverterComplexInputDataProc)(AudioConverterRef, UInt32*, AudioBufferList*, AudioStreamPacketDescription**, void*);
constexpr CFAllocatorRef kCFAllocatorDefault = nullptr;
constexpr OSStatus noErr = 0, kVTInvalidSessionErr = -12903, kCMBlockBufferNoErr = 0;
constexpr int32_t kCVReturnSuccess = 0;
enum { kCFNumberSInt32Type = 3, kCFNumberDoubleType = 13 };
enum : UInt32 { kCVPixelFormatType_420YpCbCr8BiPlanarVideoRange = '420v', kCVPixelFormatType_420YpCbCr8BiPlanarFullRange = '420f', kCVPixelFormatType_420YpCbCr10BiPlanarVideoRange = 'x420', kCVPixelFormatType_420YpCbCr10BiPlanarFullRange = 'xf20',
 kCMVideoCodecType_H264 = 'avc1', kAudioFormatMPEG4AAC = 'aac ', kAudioFormatLinearPCM = 'lpcm', kAudioFormatFlagIsFloat = 1, kAudioFormatFlagIsPacked = 8, kMPEG4Object_AAC_LC = 2, kAudioFormatProperty_FormatInfo = 'fmti',
 kAudioConverterDecompressionMagicCookie = 'dmgc', kAudioConverterEncodeBitRate = 'brat', kAudioConverterPrimeInfo = 'prim', kAudioConverterPropertyMaximumOutputPacketSize = 'xops',
 kCMBlockBufferAssureMemoryNowFlag = 1, kVTDecodeInfo_FrameDropped = 2, kVTEncodeInfo_FrameDropped = 2, kCVAttachmentMode_ShouldPropagate = 1 };
constexpr uint64_t kCVPixelBufferLock_ReadOnly = 1;
enum { kCMTimeRoundingMethod_RoundHalfAwayFromZero = 1 };
#define CMTIME_IS_VALID(t) (((t).flags & 1) != 0)
extern "C" {
extern const CMTime kCMTimeInvalid;
extern const int64_t kCFTypeDictionaryKeyCallBacks, kCFTypeDictionaryValueCallBacks;
extern const CFBooleanRef kCFBooleanTrue, kCFBooleanFalse;
extern const CFStringRef kCVPixelBufferPixelFormatTypeKey, kCVPixelBufferWidthKey, kCVPixelBufferHeightKey, kCVPixelBufferIOSurfacePropertiesKey, kCMSampleAttachmentKey_NotSync,
 kVTCompressionPropertyKey_RealTime, kVTCompressionPropertyKey_AllowFrameReordering, kVTCompressionPropertyKey_ProfileLevel, kVTProfileLevel_H264_High_AutoLevel, kVTCompressionPropertyKey_AverageBitRate,
 kVTCompressionPropertyKey_MaxKeyFrameInterval, kVTCompressionPropertyKey_MaxKeyFrameIntervalDuration, kVTCompressionPropertyKey_ExpectedFrameRate, kVTCompressionPropertyKey_ColorPrimaries,
 kVTCompressionPropertyKey_TransferFunction, kVTCompressionPropertyKey_YCbCrMatrix, kCVImageBufferColorPrimaries_ITU_R_709_2, kCVImageBufferTransferFunction_ITU_R_709_2, kCVImageBufferYCbCrMatrix_ITU_R_709_2,
 kCVImageBufferColorPrimariesKey, kCVImageBufferTransferFunctionKey, kCVImageBufferYCbCrMatrixKey;
CFTypeRef CFRetain(CFTypeRef); void CFRelease(CFTypeRef);
CFNumberRef CFNumberCreate(CFAllocatorRef, CFIndex, const void*);
CFDictionaryRef CFDictionaryCreate(CFAllocatorRef, const void**, const void**, CFIndex, const void*, const void*);
CFIndex CFArrayGetCount(CFArrayRef); const void* CFArrayGetValueAtIndex(CFArrayRef, CFIndex);
const void* CFDictionaryGetValue(CFDictionaryRef, const void*);
unsigned char CFDictionaryGetValueIfPresent(CFDictionaryRef, const void*, const void**); unsigned char CFBooleanGetValue(CFBooleanRef);
CMTime CMTimeMake(int64_t, int32_t); CMTime CMTimeConvertScale(CMTime, int32_t, uint32_t);
OSStatus CMVideoFormatDescriptionCreateFromHEVCParameterSets(CFAllocatorRef, size_t, const uint8_t* const*, const size_t*, int, CFDictionaryRef, CMFormatDescriptionRef*);
OSStatus CMVideoFormatDescriptionCreateFromH264ParameterSets(CFAllocatorRef, size_t, const uint8_t* const*, const size_t*, int, CMFormatDescriptionRef*);
OSStatus CMVideoFormatDescriptionGetH264ParameterSetAtIndex(CMFormatDescriptionRef, size_t, const uint8_t**, size_t*, size_t*, int*);
OSStatus CMBlockBufferCreateWithMemoryBlock(CFAllocatorRef, void*, size_t, CFAllocatorRef, const void*, size_t, size_t, uint32_t, CMBlockBufferRef*);
OSStatus CMBlockBufferReplaceDataBytes(const void*, CMBlockBufferRef, size_t, size_t); size_t CMBlockBufferGetDataLength(CMBlockBufferRef); OSStatus CMBlockBufferCopyDataBytes(CMBlockBufferRef, size_t, size_t, void*);
OSStatus CMBlockBufferGetDataPointer(CMBlockBufferRef, size_t, size_t*, size_t*, char**);
OSStatus CMSampleBufferCreateReady(CFAllocatorRef, CMBlockBufferRef, CMFormatDescriptionRef, CFIndex, CFIndex, const CMSampleTimingInfo*, CFIndex, const size_t*, CMSampleBufferRef*);
CFArrayRef CMSampleBufferGetSampleAttachmentsArray(CMSampleBufferRef, unsigned char); CMTime CMSampleBufferGetPresentationTimeStamp(CMSampleBufferRef); CMTime CMSampleBufferGetDecodeTimeStamp(CMSampleBufferRef); CMTime CMSampleBufferGetDuration(CMSampleBufferRef);
CMBlockBufferRef CMSampleBufferGetDataBuffer(CMSampleBufferRef); CMFormatDescriptionRef CMSampleBufferGetFormatDescription(CMSampleBufferRef);
int32_t CVPixelBufferLockBaseAddress(CVPixelBufferRef, uint64_t); int32_t CVPixelBufferUnlockBaseAddress(CVPixelBufferRef, uint64_t); OSType CVPixelBufferGetPixelFormatType(CVPixelBufferRef);
size_t CVPixelBufferGetWidth(CVPixelBufferRef); size_t CVPixelBufferGetHeight(CVPixelBufferRef); void* CVPixelBufferGetBaseAddressOfPlane(CVPixelBufferRef, size_t); size_t CVPixelBufferGetBytesPerRowOfPlane(CVPixelBufferRef, size_t);
int32_t CVPixelBufferPoolCreatePixelBuffer(CFAllocatorRef, CVPixelBufferPoolRef, CVPixelBufferRef*); void CVPixelBufferRelease(CVPixelBufferRef); void CVBufferSetAttachment(CVPixelBufferRef, CFStringRef, CFTypeRef, uint32_t);
OSStatus VTDecompressionSessionCreate(CFAllocatorRef, CMVideoFormatDescriptionRef, CFDictionaryRef, CFDictionaryRef, const VTDecompressionOutputCallbackRecord*, VTDecompressionSessionRef*);
OSStatus VTDecompressionSessionDecodeFrame(VTDecompressionSessionRef, CMSampleBufferRef, uint32_t, void*, VTDecodeInfoFlags*); OSStatus VTDecompressionSessionFinishDelayedFrames(VTDecompressionSessionRef);
OSStatus VTDecompressionSessionWaitForAsynchronousFrames(VTDecompressionSessionRef); void VTDecompressionSessionInvalidate(VTDecompressionSessionRef);
OSStatus VTSessionSetProperty(void*, CFStringRef, CFTypeRef);
OSStatus VTCompressionSessionCreate(CFAllocatorRef, int32_t, int32_t, uint32_t, CFDictionaryRef, CFDictionaryRef, CFAllocatorRef, void (*)(void*, void*, OSStatus, VTEncodeInfoFlags, CMSampleBufferRef), void*, VTCompressionSessionRef*);
OSStatus VTCompressionSessionPrepareToEncodeFrames(VTCompressionSessionRef); CVPixelBufferPoolRef VTCompressionSessionGetPixelBufferPool(VTCompressionSessionRef);
OSStatus VTCompressionSessionEncodeFrame(VTCompressionSessionRef, CVPixelBufferRef, CMTime, CMTime, CFDictionaryRef, void*, VTEncodeInfoFlags*); OSStatus VTCompressionSessionCompleteFrames(VTCompressionSessionRef, CMTime); void VTCompressionSessionInvalidate(VTCompressionSessionRef);
OSStatus AudioFormatGetProperty(uint32_t, UInt32, const void*, UInt32*, void*);
OSStatus AudioConverterNew(const AudioStreamBasicDescription*, const AudioStreamBasicDescription*, AudioConverterRef*); OSStatus AudioConverterDispose(AudioConverterRef); OSStatus AudioConverterReset(AudioConverterRef);
OSStatus AudioConverterSetProperty(AudioConverterRef, uint32_t, UInt32, const void*); OSStatus AudioConverterGetProperty(AudioConverterRef, uint32_t, UInt32*, void*);
OSStatus AudioConverterFillComplexBuffer(AudioConverterRef, AudioConverterComplexInputDataProc, void*, UInt32*, AudioBufferList*, AudioStreamPacketDescription*);
}
