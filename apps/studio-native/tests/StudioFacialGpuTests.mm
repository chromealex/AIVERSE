// Real Metal lifecycle test: asynchronous Studio import, last-good failure,
// generation replacement and a reader spanning actual renderer submission.
#import <Foundation/Foundation.h>
#import <QuartzCore/CAMetalLayer.h>
#import <Metal/Metal.h>
#include "apps/studio-native/StudioFacialGpuPreview.h"
#include "tests/AlwaysCheck.h"
#include "engine/render/CameraPng.h"
#if NEMI_VIVID_CONTACT
#include "engine/character/vivid/FaceContact.h"
#endif
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <thread>
#include <unistd.h>
using namespace nemi;
namespace fs=std::filesystem;

int nemiMain(int,char**) {
    @autoreleasepool {
        {
            render::Model model;
            model.boundsMin={-1,2,-2};model.boundsMax={1,6,2};
            model.nodes.resize(2);
            render::Camera camera;
            camera.distance=3.f;camera.target={1,2,3};
            auto frame=[&]{return studio::StudioFacialGpuPreview::frameEyes(model,camera);};
            NEMI_TEST_CHECK(!frame());
            model.nodes[0].name="FACIAL_L_Eye";model.nodes[1].name="FACIAL_R_Eye";
            NEMI_TEST_CHECK(!frame());
            model.bindWorld={render::mat4::translate({.08f,5.7f,.2f}),render::mat4::translate({.08f,5.7f,.2f})};
            NEMI_TEST_CHECK(!frame() && camera.distance==3.f && camera.target.x==1.f);
            model.bindWorld[1]=render::mat4::translate({-.08f,5.7f,.2f});
            NEMI_TEST_CHECK(frame() && std::abs(camera.distance-.64f)<1e-5f);
            NEMI_TEST_CHECK(render::length(camera.target-render::float3{0,.834f,.1f})<1e-5f);
            model.skins.resize(1);model.skins[0].joints={0,1};
            vivid::HumanAppearance look;
            look.values["body.height"]=1.05f;
            NEMI_TEST_CHECK(studio::StudioFacialGpuPreview::frameEyes(model,camera,&look));
            NEMI_TEST_CHECK(std::abs(camera.target.y-(.834f+1.85f*.05f))<1e-4f);
            NEMI_TEST_CHECK(frame() && std::abs(camera.target.y-.834f)<1e-5f);
            model.nodes[0].name="VividEye_l";
            NEMI_TEST_CHECK(!frame());
            model.nodes[1].name="VividEye_r";
            NEMI_TEST_CHECK(frame() && camera.pitch==0.f);
            model.bindWorld[1]=render::mat4::translate({.08f,5.54f,.2f});
            NEMI_TEST_CHECK(!frame());
        }
        const auto root=fs::temp_directory_path()/
            ("studio-facial-gpu-"+std::to_string(getpid()));
        fs::create_directories(root/"content");
        try {
            const std::string gltf=R"({"asset":{"version":"2.0"},
              "buffers":[{"uri":"face.bin","byteLength":72}],
              "bufferViews":[{"buffer":0,"byteOffset":0,"byteLength":36},
                             {"buffer":0,"byteOffset":36,"byteLength":36}],
              "accessors":[{"bufferView":0,"componentType":5126,"count":3,"type":"VEC3"},
                           {"bufferView":1,"componentType":5126,"count":3,"type":"VEC3"}],
              "materials":[{"name":"Skin"}],
              "meshes":[{"name":"VividHead","primitives":[{"material":0,"attributes":{"POSITION":0},"targets":[{"POSITION":1}]}],
                         "extras":{"targetNames":["jawOpen"]}}],
              "nodes":[{"name":"Face","mesh":0}],"scenes":[{"nodes":[0]}],"scene":0})";
            {std::ofstream file(root/"content/face.gltf");file<<gltf;}
            const float data[18]={-1,-1,0,1,-1,0,0,1,.25f, 0,0,0,0,0,0,0,.2f,0};
            {std::ofstream file(root/"content/face.bin",std::ios::binary);
             file.write(reinterpret_cast<const char*>(data),sizeof(data));}
#if NEMI_VIVID_AGE
            // A metre-space jaw patch. Its bottom edge coincides with the
            // catalog release line. The lower quarter is empty before a drop.
            {
                const float patch[]={-.04f,0,0,.04f,0,0,0,.03f,0,
                                    .953f,.59f,.953f,.43f,.89f,.51f};
                std::ofstream bin(root/"content/jaw.bin",std::ios::binary);
                bin.write(reinterpret_cast<const char*>(patch),sizeof(patch));
                std::vector<uint8_t> pixels(4*4*4,220);
                NEMI_TEST_CHECK(render::cameraWritePngRgba8((root/"content/jaw.png").string(),4,4,pixels));
                std::ofstream file(root/"content/jaw.gltf");
                file<<R"({
                  "asset":{"version":"2.0"},"buffers":[{"uri":"jaw.bin","byteLength":60}],
                  "bufferViews":[{"buffer":0,"byteLength":36},{"buffer":0,"byteOffset":36,"byteLength":24}],
                  "accessors":[{"bufferView":0,"componentType":5126,"count":3,"type":"VEC3"},
                               {"bufferView":1,"componentType":5126,"count":3,"type":"VEC2"}],
                  "images":[{"uri":"jaw.png"}],"textures":[{"source":0}],
                  "materials":[{"name":"VIVID_TRANSFER_Skin","doubleSided":true,
                                "pbrMetallicRoughness":{"baseColorTexture":{"index":0}}}],
                  "meshes":[{"name":"VividHead","primitives":[{"material":0,"attributes":{"POSITION":0,"TEXCOORD_0":1}}]}],
                  "nodes":[{"name":"Face","mesh":0}],"scenes":[{"nodes":[0]}],"scene":0})";
            }
            // A single visible triangle. Only the 58-year blink moves its
            // tip. All age deltas and other blinks have zero accessors.
            {std::ofstream file(root/"content/lids.gltf");file<<R"({
              "asset":{"version":"2.0"},"buffers":[{"uri":"face.bin","byteLength":72}],
              "bufferViews":[{"buffer":0,"byteLength":36},{"buffer":0,"byteOffset":36,"byteLength":36}],
              "accessors":[{"bufferView":0,"componentType":5126,"count":3,"type":"VEC3"},
                           {"bufferView":1,"componentType":5126,"count":3,"type":"VEC3"},
                           {"componentType":5126,"count":3,"type":"VEC3"}],
              "materials":[{"name":"Skin","doubleSided":true}],
              "meshes":[{"name":"VividHead","primitives":[{"material":0,"attributes":{"POSITION":0},
                "targets":[{"POSITION":2},{"POSITION":2},{"POSITION":2},{"POSITION":2},
                           {"POSITION":2},{"POSITION":1},{"POSITION":2}]}],
                "extras":{"targetNames":["VIVID_AGE_8","VIVID_AGE_24","VIVID_AGE_90",
                  "VIVID_BLINK_8","VIVID_BLINK_24","VIVID_BLINK_58","VIVID_BLINK_90"]}}],
              "nodes":[{"name":"Face","mesh":0}],"scenes":[{"nodes":[0]}],"scene":0})";}
#endif
            studio::StudioAssetCatalog catalog(root);
            catalog.rebuild();
            const auto asset=catalog.byPath("face.gltf");
            NEMI_TEST_CHECK(asset.has_value());
            studio::StudioFacialPreviewBinding binding;
            const auto rig=Json::parse(R"({"version":1,"morphs":[
                {"parameter":"jawOpen","node":"Face","target":"jawOpen"}],"rig":[]})");
            binding.bind(catalog,asset->guid,rig);
            auto layer=[CAMetalLayer layer];
            layer.device=MTLCreateSystemDefaultDevice();
            layer.pixelFormat=MTLPixelFormatBGRA8Unorm;
            layer.drawableSize=CGSizeMake(64,64);
            auto device=gfx::createMetalDevice((__bridge void*)layer);
            NEMI_TEST_CHECK(bool(device));
#if NEMI_VIVID_CONTACT
            {
                std::array<float,48> press{};
                std::fill_n(press.begin(),16,.75f);
                const auto ref=vivid::sampleCheek(press,{},true);
                const auto gpu=vivid::sampleCheek(press,{},true,device.get());
                NEMI_TEST_CHECK(gpu.size()==ref.size());
                for(size_t i=0;i<ref.size();++i){
                    NEMI_TEST_CHECK(length(ref[i].offset-gpu[i].offset)<.0001f);
                    NEMI_TEST_CHECK(std::abs(ref[i].blanch-gpu[i].blanch)<.01f);
                    NEMI_TEST_CHECK(gpu[i].minVolumeRatio>0);
                }
                std::array<vivid::CheekTouch,72> gesture{};
                for(int i=0;i<24;++i)gesture[i]={.85f,-i/23.f,i/46.f,true};
                const auto drag=vivid::sampleCheekGesture(gesture,{},false);
                vivid::CheekMotion playback;
                auto groupedInput=gesture;
                for(size_t i=0;i<gesture.size();i+=8){
                    std::fill_n(groupedInput.begin()+i,8,gesture[i]);
                }
                const auto grouped=vivid::sampleCheekGesture(groupedInput,{},false);
                for(size_t i=0;i<gesture.size();i+=8){
                    vivid::advanceCheek(playback,gesture[i],{},false,8./120,device.get());
                    NEMI_TEST_CHECK(length(playback.sample.offset-grouped[i+7].offset)<.0001f);
                    NEMI_TEST_CHECK(std::abs(playback.sample.blanch-grouped[i+7].blanch)<.01f);
                }
                const auto metal=vivid::sampleCheekGesture(gesture,{},false,device.get());
                NEMI_TEST_CHECK(metal.size()==drag.size() && metal[23].offset.x<-.003f);
                for(size_t i=0;i<drag.size();++i){
                    NEMI_TEST_CHECK(length(drag[i].offset-metal[i].offset)<.0001f);
                    NEMI_TEST_CHECK(metal[i].minVolumeRatio>0);
                }
            }
#endif
            render::RenderDeviceLifetime epoch(*device);
            render::Renderer3D renderer;
            renderer.setGpuDeviceLease(epoch.lease());
            NEMI_TEST_CHECK(renderer.init(*device));
            renderer.setShadowQuality(render::ShadowQuality::Off);
            studio::StudioFacialGpuPreview preview;
            preview.setDeviceLease(epoch.lease());
            std::string error;
            auto waitReady=[&] {
                const auto deadline=std::chrono::steady_clock::now()+std::chrono::seconds(10);
                while(std::chrono::steady_clock::now()<deadline) {
                    if(preview.sync(*device,renderer,root.string(),binding,error))return true;
                    if(error!="Loading facial model")return false;
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
                }
                return false;
            };
            NEMI_TEST_CHECK(waitReady());
            const auto* first=preview.model();
            const auto firstRevision=preview.sourceRevision();
            {
                auto read=preview.acquireRead();
                NEMI_TEST_CHECK(bool(read));
                device->beginFrame(64,64);
                render::Camera camera;
                camera.distance=4.f;
                renderer.beginScene(camera,64,64);
                NEMI_TEST_CHECK(preview.submit(renderer,binding,1.f/60.f,error));
                renderer.render(gfx::PassDesc{});
                device->endPass();device->endFrame();
            }
            // A bad reimport must neither publish nor destroy last-good.
            {std::ofstream file(root/"content/face.gltf");file<<"broken glTF";}
            binding.bind(catalog,asset->guid,rig);
            NEMI_TEST_CHECK(!waitReady());
            NEMI_TEST_CHECK(preview.model()==first && preview.sourceRevision()==firstRevision);
            {std::ofstream file(root/"content/face.gltf");file<<gltf;}
            binding.bind(catalog,asset->guid,rig);
            // Supersede an in-flight request for the SAME source. A stale
            // completion must not occupy the bounded ready queue forever.
            (void)preview.sync(*device,renderer,root.string(),binding,error);
            binding.bind(catalog,asset->guid,rig);
            NEMI_TEST_CHECK(waitReady());
            NEMI_TEST_CHECK(preview.model()!=first && preview.sourceRevision()!=firstRevision);
            binding.reset();
            vivid::HumanAppearance look;
            const auto materialName=preview.model()->materials.front().name;
            look.materials[materialName]="cloth";
            binding.bindAppearance(catalog,asset->guid,binding.revision(),look.toJson());
            NEMI_TEST_CHECK(waitReady());
            NEMI_TEST_CHECK(preview.ready() && binding.appearanceOnly());
            NEMI_TEST_CHECK(preview.model()->materials.front().roughness>.8f);
            {
                auto read=preview.acquireRead();
                device->beginFrame(64,64);render::Camera camera;camera.distance=4.f;
                renderer.beginScene(camera,64,64);
                NEMI_TEST_CHECK(preview.submit(renderer,binding,1.f/60.f,error));
                renderer.render(gfx::PassDesc{});device->endPass();device->endFrame();
            }
#if NEMI_VIVID_AGE
            binding.reset();
            look.materials[materialName]="skin";
            look.values["skin.wetness"]=.9f;
            look.values["portrait.wind"]=-4;
            binding.bindAppearance(catalog,asset->guid,binding.revision(),look.toJson());
            NEMI_TEST_CHECK(waitReady());
            const float neutral=preview.model()->boundsMax.y;
            look.values["portrait.age"]=8;
            binding.bindAppearance(catalog,asset->guid,binding.revision(),look.toJson());
            NEMI_TEST_CHECK(waitReady() && !binding.face());
            NEMI_TEST_CHECK(preview.model()->boundsMax.y<neutral-.01f);
            look.values["portrait.age"]=34;
            binding.bindAppearance(catalog,asset->guid,binding.revision(),look.toJson());
            NEMI_TEST_CHECK(waitReady() && std::abs(preview.model()->boundsMax.y-neutral)<1e-5f);
            const auto shader=preview.model()->materials.front().shaderGraph;
            NEMI_TEST_CHECK(shader && shader->msl.find("m.light.xyz")!=std::string::npos);
            for(int i=0;i<3;++i) {
                auto read=preview.acquireRead();
                NEMI_TEST_CHECK(bool(read));
                device->beginFrame(64,64);render::Camera camera;camera.distance=4.f;
                renderer.beginScene(camera,64,64);
                NEMI_TEST_CHECK(preview.submit(renderer,binding,1.f/60.f,error));
                renderer.render(gfx::PassDesc{});device->endPass();device->endFrame();
                NEMI_TEST_CHECK(preview.model()->materials.front().shaderGraph==shader);
            }
            binding.reset();
            const auto lids=catalog.byPath("lids.gltf");
            NEMI_TEST_CHECK(lids.has_value());
            look={};
            look.values["portrait.age"]=58;
            binding.bindAppearance(catalog,lids->guid,binding.revision(),look.toJson());
            NEMI_TEST_CHECK(waitReady());
            gfx::TextureDesc td{};
            td.width=td.height=64;td.renderTarget=true;td.format=gfx::PixelFormat::RGBA8;
            auto color=device->createTexture(td);
            td.format=gfx::PixelFormat::Depth;
            auto depth=device->createTexture(td);
            NEMI_TEST_CHECK(color.valid() && depth.valid());
            auto sample=[&](float dt){
                auto read=preview.acquireRead();
                device->beginFrame(64,64);
                render::Camera camera;camera.distance=4;camera.pitch=camera.yaw=0;
                renderer.beginScene(camera,64,64);
                NEMI_TEST_CHECK(preview.submit(renderer,binding,dt,error));
                gfx::PassDesc pass;pass.colorTarget=color;pass.depthTarget=depth;
                renderer.render(pass);device->endPass();device->endFrame();
                std::vector<uint8_t> pixels;
                NEMI_TEST_CHECK(device->readColorRGBA8(color,pixels));
                return pixels;
            };
            const auto open=sample(0);
            for(int i=0;i<16;++i)sample(.1f);
            const auto closed=sample(.1f);
            NEMI_TEST_CHECK(open!=closed);
            binding.previewAnimation.playing=false;
            NEMI_TEST_CHECK(sample(.1f)==closed);
            look.values["portrait.age"]=8;
            binding.bindAppearance(catalog,lids->guid,binding.revision(),look.toJson());
            NEMI_TEST_CHECK(waitReady() && sample(0)==open);
            device->waitIdle();device->destroyTexture(color);device->destroyTexture(depth);
            std::cout<<"Metal measured blink, pause and age rebind PASS\n";
            binding.reset();
            const auto jaw=catalog.byPath("jaw.gltf");
            NEMI_TEST_CHECK(jaw.has_value());
            look={};
            look.materials["VIVID_TRANSFER_Skin"]="skin";
            look.values["skin.wetness"]=1;
            look.values["portrait.age"]=34;
            binding.bindAppearance(catalog,jaw->guid,binding.revision(),look.toJson());
            binding.previewAnimation.faceIdle=false;
            binding.previewAnimation.playing=true;
            NEMI_TEST_CHECK(waitReady());
            constexpr int side=384;
            td.width=td.height=side;td.format=gfx::PixelFormat::RGBA8;
            color=device->createTexture(td);
            td.format=gfx::PixelFormat::Depth;
            depth=device->createTexture(td);
            NEMI_TEST_CHECK(color.valid() && depth.valid());
            auto frame=[&](float dt){
                auto read=preview.acquireRead();
                device->beginFrame(side,side);
                render::Camera camera;camera.distance=4;camera.pitch=camera.yaw=0;
                renderer.beginScene(camera,side,side);
                NEMI_TEST_CHECK(preview.submit(renderer,binding,dt,error));
                gfx::PassDesc pass;pass.colorTarget=color;pass.depthTarget=depth;
                renderer.render(pass);device->endPass();device->endFrame();
                std::vector<uint8_t> pixels;
                NEMI_TEST_CHECK(device->readColorRGBA8(color,pixels));
                return pixels;
            };
            const auto still=frame(0);
            auto lower=[&](const auto& pixels){
                int last=-1;
                for(int y=side*3/4;y<side;++y)
                    for(int x=0;x<side;++x){
                        const auto i=(y*side+x)*4;
                        if(std::abs(int(pixels[i])-still[i])>4)last=y;
                    }
                return last;
            };
            bool caught=false;
            for(int i=0;i<180 && !caught;++i){
                const auto falling=frame(1.f/60.f);
                const int y=lower(falling);
                if(y<0)continue;
                binding.previewAnimation.playing=false;
                NEMI_TEST_CHECK(frame(.1f)==falling);
                binding.previewAnimation.playing=true;
                NEMI_TEST_CHECK(lower(frame(1.f/60.f))>y);
                caught=true;
            }
            NEMI_TEST_CHECK(caught);
            look.values["skin.wetness"]=0;
            binding.bindAppearance(catalog,jaw->guid,binding.revision(),look.toJson());
            NEMI_TEST_CHECK(waitReady() && lower(frame(0))==-1);
            device->waitIdle();device->destroyTexture(color);device->destroyTexture(depth);
            std::cout<<"Metal jaw drop, pause, resume and dry reset PASS\n";
#endif
            NEMI_TEST_CHECK(preview.clear(*device,renderer));
            NEMI_TEST_CHECK(!preview.ready());
            renderer.shutdown();epoch.retire();
            fs::remove_all(root);
            std::cout<<"Studio facial async import / last-good / Metal frame lease PASS\n";
        }catch(const std::exception& ex) {
            fs::remove_all(root);
            std::cerr<<ex.what()<<'\n';return 1;
        }
    }
    return 0;
}
