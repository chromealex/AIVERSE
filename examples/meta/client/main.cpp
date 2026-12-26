#include "engine/meta/Client.h"
int main() {
    using namespace nemi::meta;
    // Replace this transport with HTTPS. This executable has no server policy code.
    RemoteBackend backend([](const ServiceRequest& r,Backend::Callback reply) {
        if(r.service=="economy"&&r.action=="buy"&&r.arguments.getStr("id")=="sword")
            reply({{},nemi::Json::object()});
        else reply({{Code::Unsupported,"demo transport"},nemi::Json::object()});
    });
    nemi::Json outbox=nemi::Json::object();
    Client client(backend,[&](const auto& value){outbox=value;return true;});
    if(!client.begin(requests::buy("sword","demo-operation")))return 1;
    client.pump();
    return client.pending()||!client.reply().result||outbox.size()?2:0;
}
