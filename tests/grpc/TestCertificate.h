// The certificate of the test servers, for localhost and 127.0.0.1, signed by itself, and its key. Only for tests.
#pragma once

namespace nemi::grpc::test {

inline const char *const kCert = R"(-----BEGIN CERTIFICATE-----
MIIBmjCCAUGgAwIBAgIUUojJBwHiJQR1ZAniXGzEdUPY2jkwCgYIKoZIzj0EAwIw
FDESMBAGA1UEAwwJbG9jYWxob3N0MCAXDTI2MTExMjEyMzAzMFoYDzIxMjYxMDE5
MTIzMDMwWjAUMRIwEAYDVQQDDAlsb2NhbGhvc3QwWTATBgcqhkjOPQIBBggqhkjO
PQMBBwNCAAQJD25kpMtZ6QvuzCOMNSCvYstI3qdAG+C3iVCuYH7W3lO3t/ZEWssw
EfFqRwODL5N8kPzWMxmeow9pHAxTt8+Io28wbTAdBgNVHQ4EFgQUJMZZOcGhn+tf
peidHrvNLpmmsHEwHwYDVR0jBBgwFoAUJMZZOcGhn+tfpeidHrvNLpmmsHEwDwYD
VR0TAQH/BAUwAwEB/zAaBgNVHREEEzARgglsb2NhbGhvc3SHBH8AAAEwCgYIKoZI
zj0EAwIDRwAwRAIgXEeAq3vto1VW+P6OutHRBBQDz0L8fet+VOFRUO8+HCECIHNN
2gAeOZ/o8/x0Iwt4Z30XZ59N/6c6j+fZdVlvVqZj
-----END CERTIFICATE-----
)";
inline const char *const kKey = R"(-----BEGIN PRIVATE KEY-----
MIGHAgEAMBMGByqGSM49AgEGCCqGSM49AwEHBG0wawIBAQQglHK8mr4qJVp8L7pv
OMHJoScgLgmzrYvkPdf7ckIqQryhRANCAAQJD25kpMtZ6QvuzCOMNSCvYstI3qdA
G+C3iVCuYH7W3lO3t/ZEWsswEfFqRwODL5N8kPzWMxmeow9pHAxTt8+I
-----END PRIVATE KEY-----
)";

} // namespace nemi::grpc::test
