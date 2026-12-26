# gRPC client + protobuf runtime/codegen (docs/grpc.md). No third-party code: protobuf wire format,
# HTTP/2 + HPACK, gRPC-Web and the GrpcWebSocketBridge protocol are implemented here; TLS uses the
# platform's own library (OpenSSL loaded at runtime on Linux, Secure Transport on Apple, SChannel on
# Windows, SSLEngine via JNI on Android, the browser on the web).
# Included from the top-level CMakeLists after nemi_net.
include(${CMAKE_CURRENT_LIST_DIR}/Protobuf.cmake)

add_library(nemi_protobuf INTERFACE)
target_include_directories(nemi_protobuf INTERFACE "${CMAKE_CURRENT_LIST_DIR}/../..")
target_compile_features(nemi_protobuf INTERFACE cxx_std_20)
add_library(NEMI::protobuf ALIAS nemi_protobuf)

set(NEMI_GRPC_SOURCES GrpcUtil.cpp Channel.cpp Hpack.cpp Http2.cpp Http1.cpp)
if(EMSCRIPTEN)
    list(APPEND NEMI_GRPC_SOURCES WebTransport.cpp)
else()
    list(APPEND NEMI_GRPC_SOURCES ByteStream.cpp Http2Transport.cpp GrpcWebTransport.cpp)
    # Apple archives must not contain empty objects from inactive TLS backends.
    # Keep the existing desktop-JNI override path on non-Apple hosts.
    if(APPLE)
        list(APPEND NEMI_GRPC_SOURCES TlsApple.cpp)
    else()
        list(APPEND NEMI_GRPC_SOURCES TlsOpenSsl.cpp TlsWindows.cpp TlsAndroid.cpp)
    endif()
endif()
add_library(nemi_grpc STATIC EXCLUDE_FROM_ALL ${NEMI_GRPC_SOURCES})
target_link_libraries(nemi_grpc PUBLIC nemi_protobuf nemi_net)
if(NOT MSVC)
    target_compile_options(nemi_grpc PRIVATE -Wall -Wextra)
endif()
if(APPLE)
    target_link_libraries(nemi_grpc PRIVATE "-framework Security" "-framework CoreFoundation")
elseif(WIN32)
    target_link_libraries(nemi_grpc PRIVATE secur32 crypt32 ws2_32)
elseif(ANDROID)
    target_link_libraries(nemi_grpc PRIVATE log)
elseif(EMSCRIPTEN)
    target_link_options(nemi_grpc PUBLIC -sFETCH=1)
else()
    target_link_libraries(nemi_grpc PRIVATE ${CMAKE_DL_LIBS})
endif()
add_library(NEMI::grpc ALIAS nemi_grpc)

if(NEMI_BUILD_TESTS AND NOT EMSCRIPTEN)
    enable_testing() # this directory is added before the top level enables testing
    find_package(Python3 COMPONENTS Interpreter QUIET)
    add_executable(nemi_grpc_tests ${CMAKE_CURRENT_LIST_DIR}/../../tests/grpc/grpc_tests.cpp
                   ${CMAKE_CURRENT_LIST_DIR}/../../tests/grpc/MockServer.cpp)
    nemi_protobuf_generate(TARGET nemi_grpc_tests GRPC IMPORT_ROOT "${CMAKE_CURRENT_LIST_DIR}/../../tests/grpc"
        PROTOS test.proto)
    target_link_libraries(nemi_grpc_tests PRIVATE nemi_grpc)
    if(NOT MSVC)
        target_compile_options(nemi_grpc_tests PRIVATE -Wall -Wextra)
    endif()
    add_test(NAME nemi_grpc_tests COMMAND nemi_grpc_tests)
    if(Python3_Interpreter_FOUND)
        add_test(NAME nemi_protoc COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_LIST_DIR}/../../tests/grpc/protoc_test.py)
    endif()
endif()
