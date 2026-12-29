// The part of ARKit and UIKit that augmented reality uses, for a Mac, which has neither. apple_ar.mm plays the classes. With a folder where
// ARKit/ARKit.h and UIKit/UIKit.h include this file, the ArKitBackend.mm of before 6.0.0 builds on a Mac too, for a comparison.
#pragma once
#import <CoreGraphics/CoreGraphics.h>
#import <CoreVideo/CoreVideo.h>
#import <Foundation/Foundation.h>
#include <simd/simd.h>

typedef NS_ENUM(NSInteger, UIInterfaceOrientation) {
    UIInterfaceOrientationPortrait = 1, UIInterfaceOrientationPortraitUpsideDown = 2, UIInterfaceOrientationLandscapeRight = 3, UIInterfaceOrientationLandscapeLeft = 4 };
@interface UIScene : NSObject
@end
@interface UIWindowScene : UIScene
@property(nonatomic) UIInterfaceOrientation interfaceOrientation;
@end
@interface UIApplication : NSObject
@property(class, nonatomic, readonly) UIApplication* sharedApplication;
@property(nonatomic, strong) NSSet<UIScene*>* connectedScenes;
@end
@interface UIScreen : NSObject
@property(class, nonatomic, readonly) UIScreen* mainScreen;
@property(nonatomic, readonly) CGRect bounds;
@end

typedef NS_OPTIONS(NSUInteger, ARPlaneDetection) { ARPlaneDetectionNone = 0, ARPlaneDetectionHorizontal = 1, ARPlaneDetectionVertical = 2 };
typedef NS_OPTIONS(NSUInteger, ARFrameSemantics) { ARFrameSemanticNone = 0, ARFrameSemanticSceneDepth = 8, ARFrameSemanticSmoothedSceneDepth = 16 };
typedef NS_OPTIONS(NSUInteger, ARSessionRunOptions) { ARSessionRunOptionResetTracking = 1, ARSessionRunOptionRemoveExistingAnchors = 2 };
typedef NS_ENUM(NSInteger, ARTrackingState) { ARTrackingStateNotAvailable, ARTrackingStateLimited, ARTrackingStateNormal };
typedef NS_ENUM(NSInteger, ARPlaneAnchorAlignment) { ARPlaneAnchorAlignmentHorizontal, ARPlaneAnchorAlignmentVertical };
typedef NS_ENUM(NSInteger, ARPlaneClassification) {
    ARPlaneClassificationNone, ARPlaneClassificationWall, ARPlaneClassificationFloor, ARPlaneClassificationCeiling, ARPlaneClassificationTable };

@interface ARWorldTrackingConfiguration : NSObject
@property(class, nonatomic, readonly) BOOL isSupported;
+ (BOOL)supportsFrameSemantics:(ARFrameSemantics)semantics;
@property(nonatomic) ARPlaneDetection planeDetection;
@property(nonatomic, getter=isLightEstimationEnabled) BOOL lightEstimationEnabled;
@property(nonatomic) ARFrameSemantics frameSemantics;
@end
@interface ARAnchor : NSObject
- (instancetype)initWithTransform:(simd_float4x4)transform;
@property(nonatomic, readonly) NSUUID* identifier;
@property(nonatomic) simd_float4x4 transform;
@end
@protocol ARTrackable <NSObject>
@property(nonatomic, readonly) BOOL isTracked;
@end
@interface ARPlaneExtent : NSObject
@property(nonatomic) float width;
@property(nonatomic) float height;
@end
@interface ARPlaneGeometry : NSObject
@property(nonatomic, readonly) NSUInteger boundaryVertexCount;
@property(nonatomic, readonly) const simd_float3* boundaryVertices;
@end
@interface ARPlaneAnchor : ARAnchor
@property(nonatomic) ARPlaneAnchorAlignment alignment;
@property(nonatomic) ARPlaneClassification classification;
@property(nonatomic) simd_float3 center;
@property(nonatomic) simd_float3 extent;
@property(nonatomic, strong) ARPlaneExtent* planeExtent;
@property(nonatomic, strong) ARPlaneGeometry* geometry;
@end
@interface ARCamera : NSObject
@property(nonatomic) simd_float4x4 transform;
@property(nonatomic) ARTrackingState trackingState;
- (simd_float4x4)projectionMatrixForOrientation:(UIInterfaceOrientation)orientation viewportSize:(CGSize)size zNear:(CGFloat)near zFar:(CGFloat)far;
@end
@interface ARLightEstimate : NSObject
@property(nonatomic) CGFloat ambientIntensity;
@property(nonatomic) CGFloat ambientColorTemperature;
@end
@interface ARDepthData : NSObject
@property(nonatomic) CVPixelBufferRef depthMap;
@property(nonatomic) CVPixelBufferRef confidenceMap;
@end
@interface ARFrame : NSObject
@property(nonatomic) NSTimeInterval timestamp;
@property(nonatomic, strong) ARCamera* camera;
@property(nonatomic, copy) NSArray<ARAnchor*>* anchors;
@property(nonatomic, strong) ARLightEstimate* lightEstimate;
@property(nonatomic) CVPixelBufferRef capturedImage;
@property(nonatomic, strong) ARDepthData* sceneDepth;
@property(nonatomic, strong) ARDepthData* smoothedSceneDepth;
- (CGAffineTransform)displayTransformForOrientation:(UIInterfaceOrientation)orientation viewportSize:(CGSize)size;
@end
@interface ARSession : NSObject
@property(nonatomic, strong) ARFrame* currentFrame;
- (void)runWithConfiguration:(ARWorldTrackingConfiguration*)configuration options:(ARSessionRunOptions)options;
- (void)pause;
- (void)addAnchor:(ARAnchor*)anchor;
- (void)removeAnchor:(ARAnchor*)anchor;
@end
