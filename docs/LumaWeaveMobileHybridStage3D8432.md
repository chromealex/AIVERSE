# Stage 3D.8.4.32

Commits 54af7d2f1fc05bb523dabca1c2df1d987e378224 and 0ea550dacee8279a677ca27e117e506856258bdc add explicit signed CPU clipmap publication and exact resident flag checks in scrolling and streaming planning. Existing same-slot GPU copy preserves packed samples and page metadata for both formats. Destination must be empty. Host still certifies GPU publication, owns source/destination leases and orders copies; coordinator streaming integration and format-change invalidation policy pending. No builds/tests or main merge.
