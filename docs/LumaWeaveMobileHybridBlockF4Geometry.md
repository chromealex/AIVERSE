# Block F4 geometry

2cfe9575ae0663e2f59ae03b0a164dc43d5231a6 extracts GLSL/MSL geometry access, UV, record checks and front-face helpers. 668fac1991eadeb26ef9f65eebe0dd0494846290 and 42ca03d889506727cb0da12ec4eb05f9e79a4890 reuse fragments in existing reflection shaders. Existing shader behavior intended unchanged. MSL fragment retains RTR_SCENE macros; GLSL uses cb bounds. Generic batch kernel and bindings still pending. No builds/tests or main merge.
