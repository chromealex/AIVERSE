#pragma once
#include <ole2.h>
#include <atomic>
#include <functional>
#include <string>
#include <utility>

namespace aiverse::studio {
// Scene-only OLE receiver. Asset identifiers are still resolved by StudioHost
// against the current project. An Explorer path is never a placement request.
class SceneDropTarget final : public IDropTarget {
public:
    using Place = std::function<bool(bool, const std::wstring&, POINT, SIZE)>;
    SceneDropTarget(HWND child, Place place) : child_(child), place_(std::move(place)) {}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (!out) return E_POINTER;
        *out = nullptr;
        if (!IsEqualIID(iid,IID_IUnknown) && !IsEqualIID(iid,IID_IDropTarget)) return E_NOINTERFACE;
        *out = static_cast<IDropTarget*>(this);
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs_; }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG n = --refs_;
        if (!n) delete this;
        return n;
    }
    HRESULT STDMETHODCALLTYPE DragEnter(IDataObject* data,DWORD,POINTL,DWORD* effect) override {
        if (!effect) return E_POINTER;
        accepted_ = read(data);
        *effect = accepted_ ? (*effect & DROPEFFECT_COPY) : DROPEFFECT_NONE;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE DragOver(DWORD,POINTL,DWORD* effect) override {
        if (!effect) return E_POINTER;
        *effect = accepted_ ? (*effect & DROPEFFECT_COPY) : DROPEFFECT_NONE;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE DragLeave() override { accepted_=false; return S_OK; }
    HRESULT STDMETHODCALLTYPE Drop(IDataObject* data,DWORD,POINTL where,DWORD* effect) override {
        if (!effect) return E_POINTER;
        const bool allowed = accepted_ && (*effect & DROPEFFECT_COPY);
        *effect = DROPEFFECT_NONE;
        accepted_ = false;
        POINT point{where.x,where.y};
        RECT rect{};
        if (!allowed || !read(data) || !IsWindowVisible(child_) ||
            !ScreenToClient(child_,&point) || !GetClientRect(child_,&rect) || !PtInRect(&rect,point))
            return S_OK;
        try {
            if (place_(type_,id_,point,SIZE{rect.right,rect.bottom})) *effect=DROPEFFECT_COPY;
        } catch (...) { return E_FAIL; }
        return S_OK;
    }
private:
    bool read(IDataObject* data) noexcept {
        FORMATETC fmt{CF_UNICODETEXT,nullptr,DVASPECT_CONTENT,-1,TYMED_HGLOBAL};
        STGMEDIUM medium{};
        if (!data || FAILED(data->GetData(&fmt,&medium))) return false;
        struct ReleaseMedium { STGMEDIUM& m; ~ReleaseMedium(){ReleaseStgMedium(&m);} } release{medium};
        if (medium.tymed!=TYMED_HGLOBAL || !medium.hGlobal) return false;
        const auto n=GlobalSize(medium.hGlobal)/sizeof(wchar_t);
        if (!n || n>2048) return false;
        auto* text=static_cast<const wchar_t*>(GlobalLock(medium.hGlobal));
        if (!text) return false;
        struct Unlock { HGLOBAL h; ~Unlock(){GlobalUnlock(h);} } unlock{medium.hGlobal};
        size_t len=0;
        while (len<n && text[len]) ++len;
        if (len==n) return false;
        try {
            const std::wstring value(text,len);
            type_=value.starts_with(L"aiverse-type:");
            if (!type_ && !value.starts_with(L"aiverse-asset:")) return false;
            id_=value.substr(value.find(L':')+1);
            return !id_.empty() && id_.size()<=1024 && id_.find_first_of(L"\r\n")==std::wstring::npos;
        } catch (...) { return false; }
    }
    std::atomic<ULONG> refs_{1};
    HWND child_;
    Place place_;
    bool accepted_=false, type_=false;
    std::wstring id_;
};
} // namespace aiverse::studio
