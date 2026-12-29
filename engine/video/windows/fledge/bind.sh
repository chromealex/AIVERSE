#!/bin/bash
# Writes media_foundation/windows.fdg and windows.c, the bindings of Media Foundation, from Microsoft's metadata.
# FLEDGE: the compiler; WINMD: the path that tools/winmd.sh of github.com/chromealex/fledge prints (it downloads the metadata once).
set -e
cd "$(dirname "$0")"
"${FLEDGE:-fledge}" bind media_foundation/windows.fdg --winmd "${WINMD:?see the comment above}" \
	MFStartup MFShutdown MFTEnumEx MFCreateMediaType MFCreateSample MFCreateMemoryBuffer CoInitializeEx CoUninitialize CoTaskMemFree \
	IMFTransform IMFActivate IMFMediaType IMFSample IMFMediaBuffer IMFAttributes \
	MF_VERSION MFSTARTUP_LITE MFT_CATEGORY_VIDEO_DECODER MFT_CATEGORY_AUDIO_DECODER MFT_CATEGORY_VIDEO_ENCODER MFT_CATEGORY_AUDIO_ENCODER \
	MFMediaType_Video MFMediaType_Audio MFVideoFormat_H264 MFVideoFormat_HEVC MFVideoFormat_NV12 MFAudioFormat_AAC MFAudioFormat_Float MFAudioFormat_PCM \
	MF_MT_MAJOR_TYPE MF_MT_SUBTYPE MF_MT_FRAME_SIZE MF_MT_FRAME_RATE MF_MT_PIXEL_ASPECT_RATIO MF_MT_INTERLACE_MODE MF_MT_DEFAULT_STRIDE \
	MF_MT_MINIMUM_DISPLAY_APERTURE MF_MT_VIDEO_NOMINAL_RANGE MF_MT_YUV_MATRIX MF_MT_AVG_BITRATE MF_MT_MPEG2_PROFILE MF_MT_MAX_KEYFRAME_SPACING \
	MF_MT_MPEG_SEQUENCE_HEADER MF_MT_AUDIO_SAMPLES_PER_SECOND MF_MT_AUDIO_NUM_CHANNELS MF_MT_AUDIO_BITS_PER_SAMPLE MF_MT_AUDIO_AVG_BYTES_PER_SECOND \
	MF_MT_AUDIO_BLOCK_ALIGNMENT MF_MT_AAC_PAYLOAD_TYPE MF_MT_USER_DATA MF_LOW_LATENCY MFSampleExtension_CleanPoint MFSampleExtension_DecodeTimestamp \
	MF_E_TRANSFORM_NEED_MORE_INPUT MF_E_TRANSFORM_STREAM_CHANGE MF_E_NOTACCEPTING \
	MFVideoInterlaceMode MFNominalRange MFVideoTransferMatrix MFT_ENUM_FLAG MFT_MESSAGE_TYPE
