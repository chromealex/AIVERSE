# Stage 3D.8.4.33

1482975dbc024695281d0ec00e45c83fd72ce65c adds format-aware retention and unsigned compatibility overload. 337af96f0efb32c3ecfa30512e9685f2d592ef47 adds host-driven streaming transaction with paired leases, clear/copy/generate/order callbacks, verified descriptor callback and shared submission fence. Requires existing active snapshot; bootstrap and asynchronous GPU confirmation remain host responsibilities. No native renderer hook or tests/builds/main merge.
