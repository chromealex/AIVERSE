using System;
using System.Runtime.InteropServices;
using Microsoft.Win32.SafeHandles;

namespace Nemi.Render
{
    public sealed class RenderModel : SafeHandleZeroOrMinusOneIsInvalid
    {
        private const string Library = "nemi_render";
        private RenderModel() : base(true) { }
        [DllImport(Library, CallingConvention=CallingConvention.Cdecl)]
        private static extern uint nemi_render_abi_version();
        [DllImport(Library, CallingConvention=CallingConvention.Cdecl)]
        private static extern RenderModel nemi_render_open([MarshalAs(UnmanagedType.LPUTF8Str)] string path);
        [DllImport(Library, CallingConvention=CallingConvention.Cdecl)]
        private static extern void nemi_render_close(IntPtr model);
        [DllImport(Library, CallingConvention=CallingConvention.Cdecl)]
        private static extern IntPtr nemi_render_last_error();
        [DllImport(Library, CallingConvention=CallingConvention.Cdecl)]
        private static extern int nemi_render_rgba8(RenderModel model,
            [MarshalAs(UnmanagedType.LPUTF8Str)] string backend, int width, int height,
            float yaw, float pitch, [Out] byte[] pixels, UIntPtr capacity);

        public static RenderModel Open(string path)
        {
            if (path == null || path.IndexOf('\0') >= 0) throw new ArgumentException("Invalid model path");
            if (nemi_render_abi_version() != 1) throw new InvalidOperationException("Unsupported Nemi renderer ABI");
            var model = nemi_render_open(path);
            if (model.IsInvalid) {
                model.Dispose();
                throw new InvalidOperationException(Marshal.PtrToStringUTF8(nemi_render_last_error()));
            }
            return model;
        }

        public byte[] Render(int width=512, int height=512, float yaw=.55f, float pitch=.3f, string backend="cpu")
        {
            if (width<1 || width>4096 || height<1 || height>4096) throw new ArgumentOutOfRangeException("Frame dimensions");
            if (backend == null || backend.IndexOf('\0') >= 0) throw new ArgumentException("Invalid backend");
            var pixels = new byte[width*height*4];
            if (nemi_render_rgba8(this,backend,width,height,yaw,pitch,pixels,(UIntPtr)pixels.Length)!=0)
                throw new InvalidOperationException(Marshal.PtrToStringUTF8(nemi_render_last_error()));
            return pixels;
        }
        protected override bool ReleaseHandle() { nemi_render_close(handle); return true; }
    }
}
