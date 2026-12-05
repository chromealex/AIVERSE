// Dedicated ephemeral WebKitGTK view. Only native-approved preview RPC;
// never registered in the main shell asset scheme or broadcast registry.
#pragma once
#include "../StudioHost.h"
#include "../StudioPreviewPackagePage.h"
#include <webkit2/webkit2.h>
#include <gtk/gtk.h>
#include <cstring>
#include <memory>

namespace aiverse::studio {
class StudioPreviewPackageWindow final : public std::enable_shared_from_this<StudioPreviewPackageWindow> {
public:
    StudioPreviewPackageWindow(StudioHost& host,const StudioPreviewPackageScopes::Grant& grant,
                               const std::string& body):host_(&host){
        try{
            context_=webkit_web_context_new_ephemeral();
            if(!context_)throw std::runtime_error("Ephemeral package WebKit context unavailable");
            auto* page=new std::string(previewPackagePage(body));
            webkit_web_context_register_uri_scheme(context_,"aiverse-preview-package",
                servePage,page,[](gpointer data){delete static_cast<std::string*>(data);});
            g_signal_connect(context_,"download-started",G_CALLBACK(cancelDownload),nullptr);
            web_=WEBKIT_WEB_VIEW(webkit_web_view_new_with_context(context_));
            if(!web_)throw std::runtime_error("Package WebView unavailable");
            g_object_ref_sink(web_);
            auto* settings=webkit_web_view_get_settings(web_);
            webkit_settings_set_javascript_can_open_windows_automatically(settings,FALSE);
            webkit_settings_set_allow_file_access_from_file_urls(settings,FALSE);
            webkit_settings_set_allow_universal_access_from_file_urls(settings,FALSE);
            webkit_settings_set_enable_developer_extras(settings,FALSE);
            manager_=webkit_web_view_get_user_content_manager(web_);
            char* token=g_uuid_string_random();token_=token;g_free(token);
            // The token is held in the main-frame injected closure. It is
            // transport provenance, not package authority.
            const auto source=std::string("if(location.href==='")+previewPackageUri+"'){"+
                previewPackageGrantScript(grant)+
                "const channel=window.webkit.messageHandlers.aiversePackage;"
                "const send=channel.postMessage.bind(channel);"
                "Object.defineProperty(window,'__aiverseLinux',{value:Object.freeze({postMessage:"
                "(message)=>send({key:'"+token_+"',message})}),writable:false,configurable:false});}";
            auto* script=webkit_user_script_new(source.c_str(),WEBKIT_USER_CONTENT_INJECT_TOP_FRAME,
                WEBKIT_USER_SCRIPT_INJECT_AT_DOCUMENT_START,nullptr,nullptr);
            webkit_user_content_manager_add_script(manager_,script);
            webkit_user_script_unref(script);
            // Reserve/grant before enabling a message channel or loading HTML.
            host_->reservePreviewPackageView(identity());reserved_=true;
            host_->authorizePreviewPackageView(identity(),grant);
            if(!webkit_user_content_manager_register_script_message_handler(manager_,"aiversePackage"))
                throw std::runtime_error("Package preview bridge registration failed");
            registered_=true;
            g_signal_connect(manager_,"script-message-received::aiversePackage",G_CALLBACK(onMessage),this);
            g_signal_connect(web_,"decide-policy",G_CALLBACK(decidePolicy),this);
            g_signal_connect(web_,"web-process-terminated",G_CALLBACK(onTerminated),this);
            g_signal_connect(web_,"permission-request",G_CALLBACK(denyPermission),nullptr);
            g_signal_connect(web_,"create",G_CALLBACK(denyPopup),nullptr);
            window_=GTK_WINDOW(gtk_window_new(GTK_WINDOW_TOPLEVEL));
            if(!window_)throw std::runtime_error("Package preview window unavailable");
            g_object_ref_sink(window_);
            gtk_window_set_title(window_,grant.package.c_str());
            gtk_window_set_default_size(window_,640,520);
            gtk_container_add(GTK_CONTAINER(window_),GTK_WIDGET(web_));
            g_signal_connect(window_,"destroy",G_CALLBACK(onDestroy),this);
        }catch(...){close();throw;}
    }
    ~StudioPreviewPackageWindow(){close();}
    StudioPreviewPackageWindow(const StudioPreviewPackageWindow&)=delete;
    bool closed()const{return closed_;}
    void show(){
        if(closed_)return;
        gtk_widget_show_all(GTK_WIDGET(window_));
        webkit_web_view_load_uri(web_,previewPackageUri);
    }
    void close()noexcept{detach(false);}
private:
    StudioHost* host_=nullptr;
    WebKitWebContext* context_=nullptr;
    WebKitWebView* web_=nullptr;
    WebKitUserContentManager* manager_=nullptr;
    GtkWindow* window_=nullptr;
    std::string token_;
    bool reserved_=false,registered_=false,initialNavigation_=false,closed_=false;
    std::uintptr_t identity()const{return reinterpret_cast<std::uintptr_t>(web_);}
    void detach(bool destroying)noexcept{
        if(closed_)return;
        closed_=true;
        const auto id=identity();
        auto* host=host_;host_=nullptr;
        if(manager_){
            g_signal_handlers_disconnect_by_data(manager_,this);
            if(registered_)webkit_user_content_manager_unregister_script_message_handler(manager_,"aiversePackage");
            webkit_user_content_manager_remove_all_scripts(manager_);
            manager_=nullptr;
        }
        if(web_){g_signal_handlers_disconnect_by_data(web_,this);webkit_web_view_stop_loading(web_);}
        // Channel disconnected before native grant/owner is forgotten.
        if(reserved_&&host){
            reserved_=false;
            try{host->forgetDestroyedPreviewPackageView(id);}
            catch(const std::exception& e){g_warning("Package preview retirement: %s",e.what());}
            catch(...){g_warning("Package preview retirement failed");}
        }
        if(window_){
            g_signal_handlers_disconnect_by_data(window_,this);
            if(!destroying)gtk_widget_destroy(GTK_WIDGET(window_));
            g_object_unref(window_);window_=nullptr;
        }
        if(web_){g_object_unref(web_);web_=nullptr;}
        if(context_){g_object_unref(context_);context_=nullptr;}
    }
    static void servePage(WebKitURISchemeRequest* request,gpointer data){
        if(g_strcmp0(webkit_uri_scheme_request_get_uri(request),previewPackageUri)!=0){
            auto* error=g_error_new_literal(G_IO_ERROR,G_IO_ERROR_PERMISSION_DENIED,"Package resource denied");
            webkit_uri_scheme_request_finish_error(request,error);g_error_free(error);return;
        }
        const auto& page=*static_cast<const std::string*>(data);
        auto* bytes=g_bytes_new(page.data(),page.size());
        auto* stream=g_memory_input_stream_new_from_bytes(bytes);g_bytes_unref(bytes);
        webkit_uri_scheme_request_finish(request,stream,static_cast<gint64>(page.size()),"text/html; charset=utf-8");
        g_object_unref(stream);
    }
    static void cancelDownload(WebKitWebContext*,WebKitDownload* download,gpointer){webkit_download_cancel(download);}
    static gboolean denyPermission(WebKitWebView*,WebKitPermissionRequest* request,gpointer){
        webkit_permission_request_deny(request);return TRUE;
    }
    static GtkWidget* denyPopup(WebKitWebView*,WebKitNavigationAction*,gpointer){return nullptr;}
    static gboolean decidePolicy(WebKitWebView*,WebKitPolicyDecision* decision,WebKitPolicyDecisionType type,gpointer data){
        auto& self=*static_cast<StudioPreviewPackageWindow*>(data);
        if(!self.closed_&&type==WEBKIT_POLICY_DECISION_TYPE_RESPONSE)return FALSE;
        if(!self.closed_&&!self.initialNavigation_&&type==WEBKIT_POLICY_DECISION_TYPE_NAVIGATION_ACTION){
            auto* nav=webkit_navigation_policy_decision_get_navigation_action(WEBKIT_NAVIGATION_POLICY_DECISION(decision));
            if(g_strcmp0(webkit_uri_request_get_uri(webkit_navigation_action_get_request(nav)),previewPackageUri)==0){
                self.initialNavigation_=true;webkit_policy_decision_use(decision);return TRUE;
            }
        }
        webkit_policy_decision_ignore(decision);return TRUE;
    }
    static void onDestroy(GtkWidget*,gpointer data){
        auto self=static_cast<StudioPreviewPackageWindow*>(data)->shared_from_this();
        self->detach(true);
    }
    static void onTerminated(WebKitWebView*,WebKitWebProcessTerminationReason,gpointer data){
        auto self=static_cast<StudioPreviewPackageWindow*>(data)->shared_from_this();
        self->close();
    }
    static void onMessage(WebKitUserContentManager*,WebKitJavascriptResult* result,gpointer data){
        auto self=static_cast<StudioPreviewPackageWindow*>(data)->shared_from_this();
        if(self->closed_||!self->host_||g_strcmp0(webkit_web_view_get_uri(self->web_),previewPackageUri)!=0)return;
        auto* envelope=webkit_javascript_result_get_js_value(result);
        if(!jsc_value_is_object(envelope))return;
        auto* key=jsc_value_object_get_property(envelope,"key");
        char* value=jsc_value_is_string(key)?jsc_value_to_string(key):nullptr;
        g_object_unref(key);
        const bool valid=value&&self->token_==value;g_free(value);
        if(!valid)return;
        auto* message=jsc_value_object_get_property(envelope,"message");
        char* json=jsc_value_is_object(message)?jsc_value_to_json(message,0):nullptr;
        g_object_unref(message);
        try{
            if(json&&std::strlen(json)<=1024*1024)
                self->host_->handlePackagePreviewMessage(json,self->identity(),[self](const Json& reply){
                    if(self->closed_||!self->web_)return;
                    const auto code="window.__aiverseReceive && window.__aiverseReceive("+reply.dump(-1)+");";
                    webkit_web_view_evaluate_javascript(self->web_,code.c_str(),code.size(),nullptr,nullptr,nullptr,nullptr,nullptr);
                },self->window_&&gtk_window_is_active(self->window_)&&gtk_widget_has_focus(GTK_WIDGET(self->web_)));
        }catch(const std::exception& e){g_warning("Package preview dispatch: %s",e.what());}
        g_free(json);
    }
};
}
