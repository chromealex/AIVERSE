# Stage 3B.1

c55446e3bf52180c4c17e31277e418d8ad43af9d adds CPU encoder for 1024-byte GPU brick payload, two unsigned normalized 16-bit samples per uint32, downward quantization and reference decoder. UNORM16 chosen instead of FP16 for uniform absolute error and no native half dependency. Requires unsigned truncated field and matching positive truncation metadata. GPU arithmetic rounding and source generation error must be included in conservative tracing margin. No actual GPU allocation, page table, upload or shaders yet. No builds/tests or main merge. Next: page table and residency pool.
