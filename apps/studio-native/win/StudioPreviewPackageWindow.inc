// Included after Main.cpp's Com, makeCallback and UTF-8 helpers.
class WinPreviewPackageWindow final : public std::enable_shared_from_this<WinPreviewPackageWindow> {
public:
    using Grant=studio::StudioPreviewPackageScopes::Grant;
    WinPreviewPackageWindow(studio::StudioHost& host,Grant grant,const std::string& body)
        :host_(&host),grant_(std::move(grant)),page_(studio::previewPackagePage(body)),
         projectLifetime_(host.session().workspace().projectLifetime()){}
    ~WinPreviewPackageWindow(){close();}
    bool closed()const{return closed_;}
    void start(HWND owner){
        WNDCLASSEXW wc{sizeof(wc)};
        wc.lpfnWndProc=windowProc;wc.hInstance=GetModuleHandleW(nullptr);
        wc.hCursor=LoadCursor(nullptr,IDC_ARROW);wc.lpszClassName=L"AiversePreviewPackage";
        if(!RegisterClassExW(&wc)&&GetLastError()!=ERROR_CLASS_ALREADY_EXISTS)
            throw std::runtime_error("Package window class registration failed");
        hwnd_=CreateWindowExW(0,wc.lpszClassName,widen(grant_.package).c_str(),WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,
                             CW_USEDEFAULT,CW_USEDEFAULT,660,560,owner,nullptr,wc.hInstance,this);
        if(!hwnd_)throw std::runtime_error("Package preview window unavailable");
        ShowWindow(hwnd_,SW_SHOW);
        // Distinct profile directory: never share the shell's browser profile,
        // mappings, cookies, or service workers. WebView2 can retain files
        // until its browser exits; cleanup is not promised at window close.
        GUID guid{};
        if(FAILED(CoCreateGuid(&guid)))throw std::runtime_error("Package profile identity unavailable");
        wchar_t name[40]{};
        if(!StringFromGUID2(guid,name,40))throw std::runtime_error("Package profile identity unavailable");
        profile_=studioDataDir()/L"PreviewProfiles"/name;
        using CreateEnv=HRESULT(STDAPICALLTYPE*)(PCWSTR,PCWSTR,ICoreWebView2EnvironmentOptions*,ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler*);
        auto loader=GetModuleHandleW(L"WebView2Loader.dll");
        auto create=loader?reinterpret_cast<CreateEnv>(reinterpret_cast<void*>(GetProcAddress(loader,"CreateCoreWebView2EnvironmentWithOptions"))):nullptr;
        if(!create)throw std::runtime_error("WebView2 loader unavailable");
        const auto weak=weak_from_this();
        Com<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler> done;
        done.reset(makeCallback<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler,HRESULT,ICoreWebView2Environment*>(
            IID_ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler,[weak](HRESULT hr,ICoreWebView2Environment* env)->HRESULT{
                if(auto self=weak.lock();self&&!self->closed_){
                    try{
                        if(FAILED(hr)||!env)throw std::runtime_error("Package WebView2 environment failed");
                        self->createController(env);
                    }catch(const std::exception& e){self->fail(e.what());}
                }
                return S_OK;
            }));
        if(FAILED(create(nullptr,profile_.c_str(),nullptr,done.p)))throw std::runtime_error("Package environment initialization failed");
    }
    void close()noexcept{
        if(closed_)return;
        closed_=true;
        auto* host=host_;host_=nullptr;
        // Revoke native ownership only after disconnecting the message route.
        const auto id=identity();
        if(web_&&messageRegistered_){web_->remove_WebMessageReceived(messageToken_);messageRegistered_=false;}
        if(controller_)controller_->Close();
        if(reserved_&&host){
            reserved_=false;
            try{host->forgetDestroyedPreviewPackageView(id);}
            catch(const std::exception& e){logLine(std::string("Package preview retirement: ")+e.what());}
            catch(...){}
        }
        web_.reset();controller_.reset();env_.reset();
        if(hwnd_){auto h=hwnd_;hwnd_=nullptr;SetWindowLongPtrW(h,GWLP_USERDATA,0);if(IsWindow(h))DestroyWindow(h);}
        page_.clear();
    }
private:
    static constexpr wchar_t uri[]=L"https://preview-package.aiverse/index.html";
    studio::StudioHost* host_;
    Grant grant_;
    std::string page_;
    uint64_t projectLifetime_;
    fs::path profile_;
    HWND hwnd_=nullptr;
    Com<ICoreWebView2Environment> env_;
    Com<ICoreWebView2Controller> controller_;
    Com<ICoreWebView2> web_;
    EventRegistrationToken messageToken_{};
    bool messageRegistered_=false,reserved_=false,closed_=false,initialNavigation_=false;
    std::uintptr_t identity()const{return reinterpret_cast<std::uintptr_t>(web_.p);}
    bool currentProject()const{
        return host_&&!host_->projectLoading()&&host_->session().workspace().projectLifetime()==projectLifetime_&&
               host_->session().workspace().project.dir==grant_.project;
    }
    void fail(const std::string& why){logLine("Package preview: "+why);close();}
    void resize(){if(controller_&&hwnd_){RECT bounds{};GetClientRect(hwnd_,&bounds);controller_->put_Bounds(bounds);}}
    static LRESULT CALLBACK windowProc(HWND h,UINT msg,WPARAM wp,LPARAM lp){
        if(msg==WM_NCCREATE){
            auto* create=reinterpret_cast<CREATESTRUCTW*>(lp);
            SetWindowLongPtrW(h,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(create->lpCreateParams));
        }
        auto* self=reinterpret_cast<WinPreviewPackageWindow*>(GetWindowLongPtrW(h,GWLP_USERDATA));
        if(!self)return DefWindowProcW(h,msg,wp,lp);
        if(msg==WM_SIZE){self->resize();return 0;}
        if(msg==WM_CLOSE){self->close();return 0;}
        if(msg==WM_DESTROY){
            SetWindowLongPtrW(h,GWLP_USERDATA,0);self->hwnd_=nullptr;self->close();return 0;
        }
        return DefWindowProcW(h,msg,wp,lp);
    }
    void createController(ICoreWebView2Environment* env){
        if(!currentProject())throw std::runtime_error("Package project changed during initialization");
        env->AddRef();env_.reset(env);
        const auto weak=weak_from_this();
        Com<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler> done;
        done.reset(makeCallback<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler,HRESULT,ICoreWebView2Controller*>(
            IID_ICoreWebView2CreateCoreWebView2ControllerCompletedHandler,[weak](HRESULT hr,ICoreWebView2Controller* ctl)->HRESULT{
                auto self=weak.lock();
                if(!self||self->closed_){if(ctl)ctl->Close();return S_OK;}
                try{
                    if(FAILED(hr)||!ctl)throw std::runtime_error("Package WebView2 controller failed");
                    if(!self->currentProject()){ctl->Close();throw std::runtime_error("Package project changed");}
                    self->attach(ctl);
                }catch(const std::exception& e){self->fail(e.what());}
                return S_OK;
            }));
        if(FAILED(env_->CreateCoreWebView2Controller(hwnd_,done.p)))throw std::runtime_error("Package controller initialization failed");
    }
    // Fail closed on every mandatory WebView2 setup operation.
    static void check(HRESULT hr,const char* why){if(FAILED(hr))throw std::runtime_error(why);}
    void attach(ICoreWebView2Controller* ctl){
        ctl->AddRef();controller_.reset(ctl);
        check(controller_->get_CoreWebView2(web_.put()),"Package WebView2 missing");
        if(!web_)throw std::runtime_error("Package WebView2 missing");
        Com<ICoreWebView2Settings> settings;
        check(web_->get_Settings(settings.put()),"Package settings unavailable");
        check(settings->put_AreHostObjectsAllowed(FALSE),"Cannot disable package host objects");
        check(settings->put_AreDevToolsEnabled(FALSE),"Cannot disable package devtools");
        check(settings->put_AreDefaultContextMenusEnabled(FALSE),"Cannot disable package context menus");
        check(settings->put_AreDefaultScriptDialogsEnabled(FALSE),"Cannot disable package dialogs");
        check(settings->put_IsStatusBarEnabled(FALSE),"Cannot disable package status bar");
        Com<ICoreWebView2Controller4> c4;
        check(controller_->QueryInterface(IID_ICoreWebView2Controller4,reinterpret_cast<void**>(c4.put())),"Package runtime needs external-drop control");
        check(c4->put_AllowExternalDrop(FALSE),"Cannot disable package external drop");
        Com<ICoreWebView2_4> web4;
        check(web_->QueryInterface(IID_ICoreWebView2_4,reinterpret_cast<void**>(web4.put())),"Package runtime needs download control");
        host_->reservePreviewPackageView(identity());reserved_=true;
        host_->authorizePreviewPackageView(identity(),grant_);
        const auto weak=weak_from_this();
        EventRegistrationToken token{};
        // Only this in-memory page may be navigated to. The resource
        // interceptor returns a response for EVERY matched resource.
        check(web_->AddWebResourceRequestedFilter(L"*",COREWEBVIEW2_WEB_RESOURCE_CONTEXT_ALL),"Package resource filter failed");
        {Com<ICoreWebView2WebResourceRequestedEventHandler> cb;
        cb.reset(makeCallback<ICoreWebView2WebResourceRequestedEventHandler,ICoreWebView2*,ICoreWebView2WebResourceRequestedEventArgs*>(
            IID_ICoreWebView2WebResourceRequestedEventHandler,[weak](ICoreWebView2*,ICoreWebView2WebResourceRequestedEventArgs* args)->HRESULT{
                if(auto self=weak.lock();self&&!self->closed_){
                    const auto hr=self->resource(args);if(FAILED(hr))self->fail("Package resource interception failed");return hr;
                }
                return E_ABORT;
            }));
        check(web_->add_WebResourceRequested(cb.p,&token),"Package resource interception failed");}
        {Com<ICoreWebView2NavigationStartingEventHandler> cb;
        cb.reset(makeCallback<ICoreWebView2NavigationStartingEventHandler,ICoreWebView2*,ICoreWebView2NavigationStartingEventArgs*>(
            IID_ICoreWebView2NavigationStartingEventHandler,[weak](ICoreWebView2*,ICoreWebView2NavigationStartingEventArgs* args)->HRESULT{
                if(auto self=weak.lock();self&&!self->closed_&&!self->initialNavigation_){
                    LPWSTR raw=nullptr;
                    if(SUCCEEDED(args->get_Uri(&raw))&&takeString(raw)==narrow(uri)){
                        self->initialNavigation_=true;return S_OK;
                    }
                }
                return args->put_Cancel(TRUE);
            }));
        check(web_->add_NavigationStarting(cb.p,&token),"Package navigation guard failed");
        }
        {Com<ICoreWebView2NavigationStartingEventHandler> cb;
        cb.reset(makeCallback<ICoreWebView2NavigationStartingEventHandler,ICoreWebView2*,ICoreWebView2NavigationStartingEventArgs*>(
            IID_ICoreWebView2NavigationStartingEventHandler,[](ICoreWebView2*,ICoreWebView2NavigationStartingEventArgs* a)->HRESULT{return a->put_Cancel(TRUE);}));
        check(web_->add_FrameNavigationStarting(cb.p,&token),"Package frame navigation guard failed");}
        {Com<ICoreWebView2NewWindowRequestedEventHandler> cb;
        cb.reset(makeCallback<ICoreWebView2NewWindowRequestedEventHandler,ICoreWebView2*,ICoreWebView2NewWindowRequestedEventArgs*>(
            IID_ICoreWebView2NewWindowRequestedEventHandler,[](ICoreWebView2*,ICoreWebView2NewWindowRequestedEventArgs* a)->HRESULT{return a->put_Handled(TRUE);}));
        check(web_->add_NewWindowRequested(cb.p,&token),"Package popup guard failed");}
        {Com<ICoreWebView2PermissionRequestedEventHandler> cb;
        cb.reset(makeCallback<ICoreWebView2PermissionRequestedEventHandler,ICoreWebView2*,ICoreWebView2PermissionRequestedEventArgs*>(
            IID_ICoreWebView2PermissionRequestedEventHandler,[](ICoreWebView2*,ICoreWebView2PermissionRequestedEventArgs* a)->HRESULT{return a->put_State(COREWEBVIEW2_PERMISSION_STATE_DENY);}));
        check(web_->add_PermissionRequested(cb.p,&token),"Package permission guard failed");}
        {Com<ICoreWebView2DownloadStartingEventHandler> cb;
        cb.reset(makeCallback<ICoreWebView2DownloadStartingEventHandler,ICoreWebView2*,ICoreWebView2DownloadStartingEventArgs*>(
            IID_ICoreWebView2DownloadStartingEventHandler,[](ICoreWebView2*,ICoreWebView2DownloadStartingEventArgs* a)->HRESULT{a->put_Handled(TRUE);return a->put_Cancel(TRUE);}));
        check(web4->add_DownloadStarting(cb.p,&token),"Package download guard failed");}
        {Com<ICoreWebView2ProcessFailedEventHandler> cb;
        cb.reset(makeCallback<ICoreWebView2ProcessFailedEventHandler,ICoreWebView2*,ICoreWebView2ProcessFailedEventArgs*>(
            IID_ICoreWebView2ProcessFailedEventHandler,[weak](ICoreWebView2*,ICoreWebView2ProcessFailedEventArgs*)->HRESULT{
                if(auto self=weak.lock();self&&!self->closed_)self->fail("WebView2 process failed");return S_OK;
            }));
        check(web_->add_ProcessFailed(cb.p,&token),"Package process retirement hook failed");}
        {Com<ICoreWebView2WebMessageReceivedEventHandler> cb;
        cb.reset(makeCallback<ICoreWebView2WebMessageReceivedEventHandler,ICoreWebView2*,ICoreWebView2WebMessageReceivedEventArgs*>(
            IID_ICoreWebView2WebMessageReceivedEventHandler,[weak](ICoreWebView2* sender,ICoreWebView2WebMessageReceivedEventArgs* args)->HRESULT{
                if(auto self=weak.lock();self&&!self->closed_)self->message(sender,args);return S_OK;
            }));
        check(web_->add_WebMessageReceived(cb.p,&messageToken_),"Package message channel failed");messageRegistered_=true;}
        const auto js=widen("if(window===window.top&&location.href==='"+narrow(uri)+"'){"+
            studio::previewPackageGrantScript(grant_)+
            "Object.defineProperty(window,'__aiverseLinux',{value:Object.freeze({postMessage:m=>window.chrome.webview.postMessage(m)}),writable:false,configurable:false});}");
        // Wait until document-start script is installed before navigation.
        Com<ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandler> done;
        done.reset(makeCallback<ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandler,HRESULT,LPCWSTR>(
            IID_ICoreWebView2AddScriptToExecuteOnDocumentCreatedCompletedHandler,[weak](HRESULT hr,LPCWSTR)->HRESULT{
                if(auto self=weak.lock();self&&!self->closed_){
                    if(FAILED(hr)||!self->currentProject()||FAILED(self->web_->Navigate(uri)))self->fail("Package document initialization failed");
                }return S_OK;
            }));
        check(web_->AddScriptToExecuteOnDocumentCreated(js.c_str(),done.p),"Package bootstrap registration failed");
        resize();controller_->put_IsVisible(TRUE);
    }
    HRESULT resource(ICoreWebView2WebResourceRequestedEventArgs* args){
        Com<ICoreWebView2WebResourceRequest> request;
        if(FAILED(args->get_Request(request.put())))return E_FAIL;
        LPWSTR raw=nullptr,method=nullptr;
        if(FAILED(request->get_Uri(&raw)))return E_FAIL;
        const auto url=takeString(raw);
        if(FAILED(request->get_Method(&method)))return E_FAIL;
        const auto verb=takeString(method);
        const bool allowed=url==narrow(uri)&&verb=="GET";
        Com<IStream> stream;
        if(FAILED(CreateStreamOnHGlobal(nullptr,TRUE,stream.put())))return E_FAIL;
        if(allowed){
            ULONG count=0;if(FAILED(stream->Write(page_.data(),static_cast<ULONG>(page_.size()),&count))||count!=page_.size())return E_FAIL;
            LARGE_INTEGER zero{};if(FAILED(stream->Seek(zero,STREAM_SEEK_SET,nullptr)))return E_FAIL;
        }
        Com<ICoreWebView2WebResourceResponse> response;
        const auto headers=L"Content-Type: text/html; charset=utf-8\r\nCache-Control: no-store\r\n"
            L"Content-Security-Policy: default-src 'none'; script-src 'unsafe-inline'; style-src 'unsafe-inline'; img-src data:; connect-src 'none'; frame-src 'none'; object-src 'none'; base-uri 'none'; form-action 'none'; font-src data:\r\n";
        if(FAILED(env_->CreateWebResourceResponse(stream.p,allowed?200:403,allowed?L"OK":L"Forbidden",headers,response.put())))return E_FAIL;
        return args->put_Response(response.p);
    }
    void message(ICoreWebView2* sender,ICoreWebView2WebMessageReceivedEventArgs* args){
        if(sender!=web_.p||!currentProject())return;
        LPWSTR raw=nullptr;if(FAILED(args->get_Source(&raw))||takeString(raw)!=narrow(uri))return;
        LPWSTR json=nullptr;if(FAILED(args->get_WebMessageAsJson(&json)))return;
        const auto body=takeString(json);if(body.size()>1024*1024)return;
        try{
            host_->handlePackagePreviewMessage(body,identity(),[this](const Json& reply){
                if(!closed_&&web_){
                    const auto code=widen("window.__aiverseReceive && window.__aiverseReceive("+reply.dump(-1)+");");
                    web_->ExecuteScript(code.c_str(),nullptr);
                }
            },hwnd_&&GetForegroundWindow()==hwnd_);
        }catch(const std::exception& e){logLine(std::string("Package preview dispatch: ")+e.what());}
    }
};
