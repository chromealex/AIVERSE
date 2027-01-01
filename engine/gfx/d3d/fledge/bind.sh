#!/bin/bash
# Writes direct3d/windows.fdg and windows.c, the bindings of Direct3D 11 and 9, from Microsoft's metadata.
# FLEDGE: the compiler; WINMD: the path that tools/winmd.sh of github.com/chromealex/fledge prints (it downloads the metadata once).
set -e
cd "$(dirname "$0")"
"${FLEDGE:-fledge}" bind direct3d/windows.fdg --winmd "${WINMD:?see the comment above}" \
	D3D11CreateDevice CreateDXGIFactory1 Direct3DCreate9 D3DCompile CreateWindowExW DestroyWindow GetModuleHandleW \
	ID3D11Device ID3D11DeviceContext ID3D11Texture2D ID3DBlob IDXGISwapChain IDXGIDevice IDXGIAdapter IDXGIAdapter1 IDXGIFactory IDXGIFactory6 \
	IDirect3D9 IDirect3DDevice9 IDirect3DSurface9 IDirect3DTexture9 IDirect3DVertexBuffer9 IDirect3DIndexBuffer9 IDirect3DSwapChain9 \
	D3D11_SDK_VERSION D3D_SDK_VERSION D3DCOMPILE_ENABLE_STRICTNESS D3D11_BIND_FLAG D3D11_CLEAR_FLAG D3D11_CPU_ACCESS_FLAG
