# Block G1

be02efbd15ccd2ba3ac0b6683cf285f71bcad040 adds explicit native scene request and frame-local RtFrameResources capture in LumaWeavePostProcess, reusing renderer RT scene request. Clears capture at scenePass. No automatic activation or trace invocation yet. Request path may also allocate reflection G-buffer; separate generic request desirable. No builds/tests or main merge.
